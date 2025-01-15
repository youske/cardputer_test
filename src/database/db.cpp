/*
    This creates two empty databases, populates values, and retrieves them back
    from the LITTLEFS file system
*/
#include <Arduino.h>
#include <M5Unified.h>

#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <SPI.h>
#include <FS.h>
#include "LittleFS.h"

#include "database/db.h"

/* You only need to format LITTLEFS the first time you run a
   test or else use the LITTLEFS plugin to create a partition
   https://github.com/lorol/arduino-esp32fs-plugin/releases */
#define FORMAT_LITTLEFS_IF_FAILED true

static QueueHandle_t sqlQueue;
static TaskHandle_t sqlTaskHandle;

const char *data = "Callback function called";
static int callback(void *data, int argc, char **argv, char **azColName)
{
    int i;
    M5.Log.printf("%s: ", (const char *)data);
    for (i = 0; i < argc; i++)
    {
        M5.Log.printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    M5.Log.printf("\n");
    return 0;
}

int db_open(const char *filename, sqlite3 **db)
{
    int rc = sqlite3_open(filename, db);
    if (rc)
    {
        Serial.printf("Can't open database: %s\n", sqlite3_errmsg(*db));
        return rc;
    }
    else
    {
        Serial.printf("Opened database successfully\n");
    }
    return rc;
}

char *zErrMsg = 0;
int db_exec(sqlite3 *db, const char *sql)
{
    M5.Log.println(sql);
    long start = micros();
    int rc = sqlite3_exec(db, sql, callback, (void *)data, &zErrMsg);
    if (rc != SQLITE_OK)
    {
        M5.Log.printf("SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }
    else
    {
        M5.Log.printf("Operation done successfully\n");
    }
    // M5.Log.printf(F("Time taken: %d\n"), micros() - start);
    return rc;
}

void database_setup()
{

    Serial.begin(115200);
    sqlite3 *db1;
    sqlite3 *db2;
    int rc;

    if (!LittleFS.begin(FORMAT_LITTLEFS_IF_FAILED, "/littlefs"))
    {
        Serial.println("Failed to mount file system");
        return;
    }

    // list LITTLEFS contents
    File root = LittleFS.open("/");
    if (!root)
    {
        Serial.println("- failed to open directory");
        return;
    }
    if (!root.isDirectory())
    {
        Serial.println(" - not a directory");
        return;
    }
    File file = root.openNextFile();
    while (file)
    {
        if (file.isDirectory())
        {
            Serial.print("  DIR : ");
            Serial.println(file.name());
        }
        else
        {
            Serial.print("  FILE: ");
            Serial.print(file.name());
            Serial.print("\tSIZE: ");
            Serial.println(file.size());
        }
        file = root.openNextFile();
    }

    // remove existing file
    LittleFS.remove("/test1.db");
    LittleFS.remove("/test2.db");

    sqlite3_initialize();

    if (db_open("/littlefs/test1.db", &db1))
        return;
    if (db_open("/littlefs/test2.db", &db2))
        return;

    rc = db_exec(db1, "CREATE TABLE test1 (id INTEGER, content);");
    if (rc != SQLITE_OK)
    {
        sqlite3_close(db1);
        sqlite3_close(db2);
        return;
    }
    rc = db_exec(db2, "CREATE TABLE test2 (id INTEGER, content);");
    if (rc != SQLITE_OK)
    {
        sqlite3_close(db1);
        sqlite3_close(db2);
        return;
    }

    rc = db_exec(db1, "INSERT INTO test1 VALUES (1, 'Hello, World from test1');");
    if (rc != SQLITE_OK)
    {
        sqlite3_close(db1);
        sqlite3_close(db2);
        return;
    }
    rc = db_exec(db2, "INSERT INTO test2 VALUES (1, 'Hello, World from test2');");
    if (rc != SQLITE_OK)
    {
        sqlite3_close(db1);
        sqlite3_close(db2);
        return;
    }

    rc = db_exec(db1, "SELECT * FROM test1");
    if (rc != SQLITE_OK)
    {
        sqlite3_close(db1);
        sqlite3_close(db2);
        return;
    }
    rc = db_exec(db2, "SELECT * FROM test2");
    if (rc != SQLITE_OK)
    {
        sqlite3_close(db1);
        sqlite3_close(db2);
        return;
    }

    sqlite3_close(db1);
    sqlite3_close(db2);
}

static sqlite3 *db1;
static sqlite3 *db2;
static sqlite3 *db3;
static sqlite3 *db4;
static sqlite3 **dbhandle[4] = {&db1, &db2, &db3, &db4};

uint8_t open_database(const char *dbpath)
{
    sqlite3 *tdb = NULL;
    // sqlite3* = malloc(sqlite3 )
    for (int i = 0; i < 4; i++)
    {
        if (dbhandle[i] == NULL)
        {
            tdb = *dbhandle[i];
            break;
        }
    }
    if (tdb == NULL)
    {
        Serial.println("max dbconnection");
        return 255;
    }
    String dbstring = String("/littlefs") + String(dbpath);
    int ret = sqlite3_open(dbstring.c_str(), &db1);
    if (ret)
    {
        dbhandle[0] = &db1;
    }
    return 0; // handle
}

uint8_t close_database(uint8_t handle)
{
    sqlite3 *tdb = *dbhandle[handle];
    int rc = sqlite3_close(tdb);
    if (rc != SQLITE_OK)
    {
        Serial.println("db close error");
    }
    return rc;
}

uint8_t exec_database(uint8_t handle, const char *qstring)
{
    sqlite3 *ptrdb = NULL;
    uint8_t rc = 0;
    //&dbhandle[handle];
    /*
    int rc = do_exec(ptrdb, qstring);
    if (rc != SQLITE_OK)
    {
        Serial.println("db error\n");
        sqlite3_close(ptrdb);
        return rc;
    }*/
    return rc;
}

void query_request(const char *sql)
{
    SqlData data;
    sprintf_P(data.sql, PSTR("%s\n"), sql);
    // sprintf_P(buf, PSTR("Uptime: %d sec"), data.value);
    // data.sql =
    M5.Log.printf("SQL Statement: %s\n", data.sql);
    int ret = xQueueSend(sqlQueue, &data, 0);
    // return ret;
}

void sqlTask(void *pvParameters)
{
    while (1)
    {
        // キューを受信
        SqlData data;
        xQueueReceive(sqlQueue, &data, portMAX_DELAY);
        M5.Log.printf("[sqlTask]sql = %s\n", data.sql);
        int rc = db_exec(db1, data.sql);

        delay(5);
    }
}

void init_database(void)
{

    sqlite3_initialize();

    if (db_open("/littlefs/test1.db", &db1))
        return;

    sqlQueue = xQueueCreate(16, sizeof(SqlData));
    xTaskCreateUniversal(
        sqlTask,        // タスク関数
        "sqlTask",      // タスク名(あまり意味はない)
        8192,           // スタックサイズ
        NULL,           // 引数
        5,              // 優先度(大きい方が高い)
        &sqlTaskHandle, // タスクハンドル
        APP_CPU_NUM     // 実行するCPU(PRO_CPU_NUM or APP_CPU_NUM)
    );
}
