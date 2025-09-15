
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

#include <getopt.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "parse.h"

volumed_arguments arguments;

void usage(char * exec){
  fprintf(stderr, "Usage: %s [-d] [-H CODE] /dev/input/eventX\n", exec);
  fprintf(stderr, "Where X = input device number\n");
  fprintf(stderr, "\n");
  fprintf(stderr, "  -d, --debug                enable debug\n");
  fprintf(stderr, "  -H, --hotkey-code CODE     set KEY_CODE for the hotkey\n");
}

bool parse_options(int argc, char *argv[]) {
  int opt;

  static struct option long_options[] = {
      {"debug", no_argument,       0, 'd'},
      {"hotkey-code",  required_argument, 0, 'H'},
      {0, 0, 0, 0}
  };

  if (argc < 2) {
    printf("Usage: volumed [-d] [--hotkey-code CODE] /dev/input/eventX\n");
    return false;
  }

  while ((opt = getopt_long(argc, argv, "dH:", long_options, NULL)) != -1) {
    switch (opt) {
      case 'd':
        arguments.debug = true;
        break;
      case 'H':
        arguments.hotkey_code = atoi(optarg);
        break;
      default:
        usage(argv[0]);
        exit(EXIT_FAILURE);
    }
  }

  // check for legacy option
  if (optind < argc) {
    fprintf(stderr, "legacy option detected, skipped\n");
  }

  return true;
}
