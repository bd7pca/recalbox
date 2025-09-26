/*
 * volumed - volume daemon for PiBoy DMG volume wheel input
 *
 * Copyright (C) 2021 - David Barbion <davidb@230ruedubac.fr>
 *
 * based on evtest.c,  Copyright (c) 1999-2000 Vojtech Pavlik
 *          amixer.c,  Copyright (c) 1999-2000 by Jaroslav Kysela
 *          volumed.c, Copyright (c) 2005 by Jochen Eisinger
 *          pavolume.c,  Copyright (c) 2017-2021 Biniam Bekele (Andornaut)
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 *
 */

#include <linux/input.h>

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <math.h>
#include <signal.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syslog.h>
#include <time.h>
#include <unistd.h>
#include <sys/select.h>

#include <pulse/pulseaudio.h>

#include "audio.h"
#include "backlight.h"
#include "io.h"
#include "parse.h"
#include "volumed.h"

#define TEST_BIT(array, bit) ((array)[(bit) / (8 * sizeof(unsigned long))] & (1UL << ((bit) % (8 * sizeof(unsigned long)))))

#define MAX_DEVICES 32
#define MAX_READ_EVENTS 256

int retval = EXIT_SUCCESS;

long gVolume = DEFAULT_VOLUME;
long gBrightness = DEFAULT_BRIGHTNESS;
int gHKfd = -1;
volatile sig_atomic_t reload_devices = 0;

void sighup_handler(int signum) {
    (void)signum;
    reload_devices = 1;
}

static int quit(int new_retval) {
    // Only set `retval` if it hasn't been changed elsewhere (such as by PulseAudio in `pa_mainloop_iterate()`).
    if (retval == EXIT_SUCCESS) {
        retval = new_retval;
    }
    if (context) {
        pa_context_unref(context);
    }
    if (mainloop_api) {
        mainloop_api->quit(mainloop_api, retval);
    }
    if (mainloop) {
        pa_signal_done();
        pa_mainloop_free(mainloop);
    }
    return retval;
}

// read an input device FD and if it contains
// ABS_VOLUME, get its value
// this will be the initial volume value
void set_initial_volume(int fd) {
  unsigned long bit[EV_MAX][NBITS(KEY_MAX)];
  int abs[5];

  memset(bit, 0, sizeof(bit));
  ioctl(fd, EVIOCGBIT(0, EV_MAX), bit[0]);
  // query device for initial value
  if (test_bit(EV_ABS, bit[0])) {
    ioctl(fd, EVIOCGBIT(EV_ABS, KEY_MAX), bit[EV_ABS]);
    if (test_bit(ABS_VOLUME, bit[EV_ABS])) {
      ioctl(fd, EVIOCGABS(ABS_VOLUME), abs);
      gVolume = abs[0];
      syslog(LOG_INFO, "got ABS_VOLUME %ld", gVolume);
    }
  }
}

// check if it has required capabilities
bool has_required_capabilities(int fd) {
    unsigned long keybits[(KEY_MAX + 1) / (8 * sizeof(unsigned long))] = {0};
    unsigned long absbits[(ABS_MAX + 1) / (8 * sizeof(unsigned long))] = {0};

    // keys bitmap
    if (ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(keybits)), keybits) < 0) return 0;
    // axes bitmap
    if (ioctl(fd, EVIOCGBIT(EV_ABS, sizeof(absbits)), absbits) < 0) return 0;

    if (TEST_BIT(keybits, KEY_VOLUMEUP) ||
        TEST_BIT(keybits, KEY_VOLUMEDOWN) ||
        TEST_BIT(keybits, KEY_BRIGHTNESSUP) ||
        TEST_BIT(keybits, KEY_BRIGHTNESSDOWN) ||
        TEST_BIT(absbits, ABS_VOLUME)) {
        return true;
    }

    return false;
}

// compare an opened input_device and a name
bool device_name_matches(int fd, const char *wanted) {
  char name[256] = "unknown";
  if (!wanted)
    return false;

  if (ioctl(fd, EVIOCGNAME(sizeof(name)), name) < 0)
    return false ;

  if (strcmp(name, wanted) == 0)
    return true;

  return false;
}

// open all interesting input_device
// it is filtered on device that offers KEY_VOLUMEUP, KEY_VOLUMEDOWN,
// ABS_VOLUME, KEY_BRIGHTNESSDOWN and KEY_BRIGHTNESSUP
// Also opens a named input device that comes with the hotkey
int open_input_devices(int fds[MAX_DEVICES], const char * hk_input_device) {
  int nfds = 0;
  DIR *dir = opendir("/dev/input");

  if (!dir) {
    perror("opendir");
    return 0;
  }

  const struct dirent *entry;
  while ((entry = readdir(dir)) && nfds < MAX_DEVICES) {
    if (strncmp(entry->d_name, "event", 5) == 0) {
      char path[256];
      snprintf(path, sizeof(path), "/dev/input/%s", entry->d_name);
      int fd = open(path, O_RDONLY | O_NONBLOCK);
      if (fd >= 0) {
        if (has_required_capabilities(fd) || device_name_matches(fd, hk_input_device)) {
          fds[nfds++] = fd;
          set_initial_volume(fd);
          if (device_name_matches(fd, hk_input_device)) {
            syslog(LOG_INFO, "listening on %s (fd %d, hk)", path, fd);
            gHKfd = nfds-1;
          }else {
            syslog(LOG_INFO, "listening on %s (fd %d)\n", path, fd);
          }
        }else {
          close(fd);
        }
      }
    }
  }
  closedir(dir);

  return nfds;
}

void close_input_devices(int fds[MAX_DEVICES], int nfds) {
  for(int i = 0; i < nfds; i++)
    close(fds[i]);
}

int main(int argc, char *argv[argc])
{
  int fds[MAX_DEVICES], rd;
  int nfds = 0;
  struct input_event ev[MAX_READ_EVENTS];
  char *default_sink_name[256];
  bool hk_pressed = false;
  struct sigaction sa_alarm = {0};
  struct sigaction sa_sighup = {0};

  openlog("volumed", 0, LOG_DAEMON);

  if (!parse_options(argc, argv))
    return 1;

  syslog(LOG_INFO, "hotkey device name: %s", arguments.hotkey_inputdevice_name);
  syslog(LOG_INFO, "hotkey code: %d", arguments.hotkey_code);

  read_recalbox_values();

  // daemon control
  if (!arguments.debug) {
    if (fork())
      return 0;

    close(0);
    close(1);
    close(2);
  }

  // open all input devices
  nfds = open_input_devices(fds, arguments.hotkey_inputdevice_name);

  // initialize backlight
  backlight_init();
  backlight_set_level(gBrightness);

  /* handle signaling
   */
  sa_alarm.sa_handler = write_recalbox_conf_callback;
  sigaction(SIGALRM, &sa_alarm, NULL);
  sa_sighup.sa_handler = sighup_handler;
  sigaction(SIGHUP, &sa_sighup, NULL);

  // initialize pulseaudio
  if (!initialize_audio()) {
      return quit(EXIT_FAILURE);
  }

  syslog(LOG_INFO, "volumed initialized\n");
  while (1) {
    /* external signaling when device added or removed
     */
    if (reload_devices) {
      syslog(LOG_INFO, "reload input devices");
      reload_devices = 0;
      gHKfd = -1;
      close_input_devices(fds, nfds);
      nfds = open_input_devices(fds, arguments.hotkey_inputdevice_name);
    }

    /* prepare fds for select
     */
    fd_set readfds;
    FD_ZERO(&readfds);
    int maxfd=0;
    for (int i =0; i < nfds; i++) {
      FD_SET(fds[i], &readfds);
      if (fds[i] > maxfd)
        maxfd = fds[i];
    }

    wait_loop(pa_context_get_server_info(context, get_server_info, &default_sink_name));
    wait_loop(pa_context_get_sink_info_by_name(context, (char *) default_sink_name, set_volume, &gVolume));

    int ret = select(maxfd + 1, &readfds, NULL, NULL, NULL);
    if (ret < 0) {
      if (errno == EINTR)
        continue;
      syslog(LOG_ERR, "select: %s", strerror(errno));
      break;
    }

    for (int i = 0; i < nfds; i++) {
      if (FD_ISSET(fds[i], &readfds)) {
        rd = read(fds[i], ev, sizeof(struct input_event) * MAX_READ_EVENTS);
        if (rd > 0) {
          for (int j = 0; j < rd / sizeof(struct input_event); j++) {
            if ((ev[j].type == EV_ABS) && (ev[j].code == ABS_VOLUME)) {
              if (ev[j].value > 100) {
                syslog(LOG_WARNING, "event value over 100 ignored\n");
              }else {
                gVolume = ev[j].value;
              }
            }

            if (ev[j].type == EV_KEY) {
              if (i == gHKfd && ev[j].code == arguments.hotkey_code && ev[j].value == 1)
                hk_pressed = true;
              if (i == gHKfd && ev[j].code == arguments.hotkey_code && ev[j].value == 0)
                hk_pressed = false;
              if (hk_pressed || ev[j].code == KEY_BRIGHTNESSUP || ev[j].code == KEY_BRIGHTNESSDOWN) {
                if ((ev[j].code == KEY_VOLUMEUP || ev[j].code == KEY_BRIGHTNESSUP)
                    && (ev[j].value >= 1) && (gBrightness <= MAX_BRIGHTNESS - BRIGHTNESS_STEP)) {
                  gBrightness += BRIGHTNESS_STEP;
                  backlight_set_level(gBrightness);
                }
                if ((ev[j].code == KEY_VOLUMEDOWN || ev[j].code == KEY_BRIGHTNESSDOWN)
                    && (ev[j].value >= 1) && (gBrightness >= MIN_BRIGHTNESS + BRIGHTNESS_STEP)) {
                  gBrightness -= BRIGHTNESS_STEP;
                  backlight_set_level(gBrightness);
                }
              }else {
                if ((ev[j].code == KEY_VOLUMEUP) && (ev[j].value >= 1) && (gVolume <= MAX_VOLUME - VOLUME_STEP))
                  gVolume += VOLUME_STEP;
                if ((ev[j].code == KEY_VOLUMEDOWN) && (ev[j].value >= 1) && (gVolume >= MIN_VOLUME + VOLUME_STEP))
                  gVolume -= VOLUME_STEP;
              }
            }
            // when an interesting key code has triggered
            // save our volume and brightness values
            if (((ev[j].type == EV_ABS) && (ev[j].code == ABS_VOLUME)) ||
               ((ev[j].type == EV_KEY) &&
                  (ev[j].code == KEY_VOLUMEUP || ev[j].code == KEY_VOLUMEDOWN ||
                   ev[j].code == KEY_BRIGHTNESSUP || ev[j].code == KEY_BRIGHTNESSDOWN))) {
              alarm(1);
            }
          }
        }else {
          /* handle error on fd
           * not closing anything here
           * the sighup handler will tell us to do so
           * in next loop
           */
          if (rd == 0) {
            syslog(LOG_WARNING, "fd %d end of file", fds[i]);
          }else {
            syslog(LOG_ERR, "fd %d error: %s", fds[i], strerror(errno));
          }
        }
      }
    }
  }
  syslog(LOG_INFO, "volumed exited");
  // close all input devices
  for (int i = 0; i < nfds; i++)
    close(fds[i]);
  return 0;
}
