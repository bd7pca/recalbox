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
#include "io.h"
#include "parse.h"
#include "volumed.h"

#define TEST_BIT(array, bit) ((array)[(bit) / (8 * sizeof(unsigned long))] & (1UL << ((bit) % (8 * sizeof(unsigned long)))))

#define MAX_DEVICES 32

int retval = EXIT_SUCCESS;

long gVolume=DEFAULT_VOLUME;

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

bool has_volume_caps(int fd) {
    unsigned long keybits[(KEY_MAX + 1) / (8 * sizeof(unsigned long))] = {0};
    unsigned long absbits[(ABS_MAX + 1) / (8 * sizeof(unsigned long))] = {0};

    // keys bitmap
    if (ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(keybits)), keybits) < 0) return 0;
    // axes bitmap
    if (ioctl(fd, EVIOCGBIT(EV_ABS, sizeof(absbits)), absbits) < 0) return 0;

    if (TEST_BIT(keybits, KEY_VOLUMEUP) ||
        TEST_BIT(keybits, KEY_VOLUMEDOWN) ||
        TEST_BIT(absbits, ABS_VOLUME)) {
        return true;
    }

    return false;
}

int open_all_input_devices(int fds[MAX_DEVICES]) {
  int nfds = 0;
  DIR *dir = opendir("/dev/input");

  if (!dir) { 
    perror("opendir");
    return 0;
  }

  struct dirent *entry;
  while ((entry = readdir(dir)) && nfds < MAX_DEVICES) {
    if (strncmp(entry->d_name, "event", 5) == 0) {
      char path[256];
      snprintf(path, sizeof(path), "/dev/input/%s", entry->d_name);
      int fd = open(path, O_RDONLY | O_NONBLOCK);
      if (fd >= 0) {
        if (has_volume_caps(fd)) {
          fds[nfds++] = fd;
          set_initial_volume(fd);
          syslog(LOG_INFO, "listening on %s\n", path);
        }else {
          close(fd);
        }
      }
    }
  }
  closedir(dir);
   
  return nfds;
}

int main (int argc, char **argv)
{
  int fds[MAX_DEVICES], rd, i, ret;
  int nfds = 0;
  struct input_event ev;
  char *default_sink_name[256];

  if (!parse_options(argc, argv))
    return 1;

//  if ((fd = open(arguments.input_name, O_RDONLY)) < 0) {
//    perror("volumed");
//    return 1;
//  }

  read_recalbox_volume();

  // daemon control
  if (!arguments.debug) {
    if (fork())
      return 0;
  
    close(0);
    close(1);
    close(2);
  }

  // open all input devices
  if (!(nfds = open_all_input_devices(fds)))
      return 1;

  signal(SIGALRM, write_recalbox_conf_callback);

  openlog("volumed", 0, LOG_DAEMON);

  // initialize pulseaudio
  if (!initialize_audio()) {
      return quit(EXIT_FAILURE);
  }

  syslog(LOG_INFO, "volumed initialized\n");
  while (1) {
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

    ret = select(maxfd + 1, &readfds, NULL, NULL, NULL);
    if (ret < 0) {
      if (errno == EINTR)
        continue;
      perror("select");
      break;
    }

    for (int i = 0; i < nfds; i++) {
      if (FD_ISSET(fds[i], &readfds)) {
        rd = read(fds[i], &ev, sizeof(struct input_event));
        if ((ev.type == EV_ABS) && (ev.code == ABS_VOLUME)) {
            if (ev.value > 100) {
              syslog(LOG_WARNING, "event value over 100 ignored\n");
            }else {
              gVolume = ev.value;
            }
        }
        if ((ev.type == EV_KEY) && (ev.code == KEY_VOLUMEUP) && (ev.value >= 1) && (gVolume <= MAX_VOLUME - VOLUME_STEP))
          gVolume += VOLUME_STEP;
        if ((ev.type == EV_KEY) && (ev.code == KEY_VOLUMEDOWN) && (ev.value >= 1) && (gVolume >= MIN_VOLUME + VOLUME_STEP))
          gVolume -= VOLUME_STEP;

        // when an interesting key code has triggered
        // save our volume value
        if (((ev.type == EV_ABS) && (ev.code == ABS_VOLUME)) ||
           ((ev.type == EV_KEY) && (ev.code == KEY_VOLUMEUP || ev.code == KEY_VOLUMEDOWN))) {
          alarm(1);
        }
      }
    }
  }
  syslog(LOG_INFO, "volumed exited");
  // close all input devices
  for (int i = 0; i < nfds; i++)
    close(fds[i]);
}
