#pragma once

#include <FS.h>
#include "LittleFS.h"

void listDir(fs::FS &fs, const char *dirname, uint8_t levels);
void createDir(fs::FS &fs, const char *path);

void deleteFile2(fs::FS &fs, const char *path);
void renameFile(fs::FS &fs, const char *path1, const char *path2);
void writeFile(fs::FS &fs, const char *path, const char *message);

void readFile(fs::FS &fs, const char *path);

void fsutils_setup();
void fsutils_loop();
