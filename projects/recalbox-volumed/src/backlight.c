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

#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <syslog.h>
#include <unistd.h>

#include "backlight.h"

#define BACKLIGHT_PATH "/sys/class/backlight/"

static Backlight g_backlight = {0};

// initilize our backlight
// TODO: only the first is used
int backlight_init() {
  struct dirent *entry;
  DIR *dir;

  if (!(dir = opendir(BACKLIGHT_PATH))) {
    perror("opendir");
    return -1;
  }

  // grab first found backlight
  while ((entry = readdir(dir)) != NULL) {
    if ((entry->d_type == DT_LNK || entry->d_type == DT_DIR) && strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {

      snprintf(g_backlight.device_path, sizeof(g_backlight.device_path),
          "%s%s", BACKLIGHT_PATH, entry->d_name);
      break;
    }
  }
  closedir(dir);

  if (g_backlight.device_path[0] == 0) {
    syslog(LOG_ERR, "no backlight found\n");
    return -1;
  }

  // get max_brightness
  char max_path[512];
  snprintf(max_path, sizeof(max_path), "%s/max_brightness", g_backlight.device_path);
  FILE *fmax = fopen(max_path, "r");
  if (!fmax) {
    perror("fopen max_brightness");
    return -1;
  }

  if (fscanf(fmax, "%d", &g_backlight.max_brightness) != 1) {
    syslog(LOG_ERR, "failed to read max_brightness\n");
    fclose(fmax);
    return -1;
  }
  fclose(fmax);

  return 0;
}

// adjust brightness level
// level is an integer between 0 and 7
int backlight_set_level(int level) {
  if (level < 0 || level > 8) {
    syslog(LOG_ERR, "Level must be between 0 and 8\n");
    return -1;
  }

  // silently do nothing if no backlight
  if (g_backlight.device_path[0] == 0) {
    return -1;
  }

  // map 0-7 values to 0-max_brightness
  int value = (level * g_backlight.max_brightness) / 8;

  char brightness_path[512];
  snprintf(brightness_path, sizeof(brightness_path), "%s/brightness", g_backlight.device_path);

  FILE *fbright = fopen(brightness_path, "w");
  if (!fbright) {
    syslog(LOG_ERR, "cant fopen brightness %s", brightness_path);
    return -1;
  }

  fprintf(fbright, "%d\n", value);
  fclose(fbright);

  return 0;
}
