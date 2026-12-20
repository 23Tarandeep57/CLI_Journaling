#pragma once
#define _GNU_SOURCE

#include "encr.h"
#include "huff.h"

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <dirent.h>
#include <regex.h>

#define PATH_DIR "/home/taran/project/journal/"
#define PATH_FILE "/home/taran/project/journal/1.txt"

int new_entry();
int list_all_entries();
int read_entry(const char *);
