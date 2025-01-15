#pragma once

void init_database(void);
uint8_t open_database(const char *dbpath);
uint8_t close_database(uint8_t handle);
uint8_t exec_database(uint8_t handle, const char *qstring);
