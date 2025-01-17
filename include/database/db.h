#pragma once

struct SqlData
{
    char sql[1024];
};

void query_request(const char *sql);

void init_database(void);
uint8_t open_database(const char *dbpath);
uint8_t close_database(uint8_t handle);
uint8_t exec_database(uint8_t handle, const char *qstring);
