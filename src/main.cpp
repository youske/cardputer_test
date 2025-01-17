#include <Arduino.h>
#include <WiFi.h>
#include <WiFiMulti.h>
WiFiMulti wifiMulti;

#include <HTTPClient.h>
#include <M5Unified.h>

// #define LV_CONF_INCLUDE_SIMPLE
// #include <lvgl.h>
#include <esp_timer.h>
#include <Ticker.h>

/* You only need to format LITTLEFS the first time you run a
   test or else use the LITTLEFS plugin to create a partition
   https://github.com/lorol/arduino-esp32fs-plugin/releases */
// #define FORMAT_LITTLEFS_IF_FAILED true

#include "device/fsutils.h"
#include "device/device.h"
#include "database/db.h"
#include "remote/chatwork.h"

#include "ui/ui.h"

// キューの大きさ
#define QUEUE1_LENGTH 8
#define QUEUE2_LENGTH 1

// キュー
QueueHandle_t xSqlQueue;
QueueHandle_t xButtonQueue;

// タスク管理
TaskHandle_t task1Handle;
TaskHandle_t task2Handle;

// 受け渡しデータ

struct HttpRequestData
{
  const char url[256];
};

#define JST (3600 * 9)                                                   // グリニッジ標準時と日本標準時の差
const char *week[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"}; // 曜日を定義
struct tm timeinfo;

const char *ssid = "ASRock";
const char *password = "y24ccdmf";

void printLocalTime()
{
  struct tm timeinfo;

  // 時刻を取得できなかった場合
  if (!getLocalTime(&timeinfo))
  {
    M5.Lcd.printf("Failed to obtain time. ");
    return;
  }
  // M5.Lcd.printf("%04d\/%02d\/%02d(%s)\n", timeinfo.tm_year + 1900, timeinfo.tm_mon + 1, timeinfo.tm_mday, week[timeinfo.tm_wday]);
  M5.Log.printf("%02d:%02d:%02d\n", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
}

static int t_offtimer = 30000;
void offtimer()
{
  M5.Display.setBrightness(0);
}

Ticker ticker_offtimer(offtimer, t_offtimer);

void t_datetime()
{
  printLocalTime();
}
Ticker ticker_datetime(t_datetime, 60000);

String getGlobalIP()
{
  HTTPClient http;
  String payload = "Error";
  http.begin("https://ifconfig.me/ip");
  if (http.GET() == HTTP_CODE_OK)
  {
    payload = http.getString();
  }
  http.end();
  return payload;
}

// continue setup code
void setup()
{
  auto cfg = M5.config();
  cfg.serial_baudrate = 115200;
  M5.begin(cfg);

  fsutils_setup();

  // WiFi.begin(ssid, password);
  // while (WiFi.status() != WL_CONNECTED)
  //{
  //   delay(500);
  //   M5.Log.print('.');
  // }
  wifiMulti.addAP("Guest_wln", "PMC-1995");
  wifiMulti.addAP("ASRock", "y24ccdmf");
  // wifiMulti.addAP("SSID-2", "PASSWORD-2");
  M5.Log.println("### Start CONNECTING TO WIFI");
  if (wifiMulti.run() != WL_CONNECTED)
  {
    M5.Log.println("### WIFI CONNECT Retry");
    delay(500);
  }
  M5.Log.println("### Success CONNECTING TO WIFI");

  configTime(JST, 0, "ntp.nict.jp", "ntp.jst.mfeed.ad.jp");
  while (!getLocalTime(&timeinfo))
  {
    delay(1000);
  }

  M5.Log.println("\nWiFi connected.\n");
  M5.Log.printf("Local IP: %s\n", WiFi.localIP());
  M5.Log.printf("Global IP: %s\n", String(getGlobalIP()));
  printLocalTime();

  // randomSeed(analogRead(A0));

#if 0
  //init_device();
  //ui_init();
#endif

  // ticker_offtimer.start();
  // ticker_datetime.start();
  init_device();
  init_database();
  init_chatwork();
}

void loop()
{
  //
  M5.update();

  // ticker_offtimer.update();
  // ticker_datetime.update();
  //   fsutils_loop();
  //   update_device();
  //   ui_update();
  if (M5.BtnA.wasPressed())
  {
    // ButtonData data;
    int ret = pushButtonQueue();
    // int ret = xQueueSend(buttonQueue, &data, 0);
    if (ret)
    {
      M5.Log.println("push buttonQueue");
      // M5.Lcd.println("Button A was pressed");
    }
    else
    {
      M5.Log.println("Error: queuemax langth");
    }
  }
  else if (M5.BtnB.wasPressed())
  {
    // query_request("CREATE TABLE user (id INTEGER, content);");
    // query_request("CREATE TABLE item (id INTEGER, content);");
    // query_request("CREATE TABLE xlog (id INTEGER PRIMARY KEY AUTOINCREMENT, content TEXT);");
    // query_request("select count(*) from xlog;");
    query_request("select count(*) from xlog;");

    M5.Log.println("chatwork msg reqeust");
    sendrequest("たけやきTest messageしょう", 12664276);
  }
  else if (M5.BtnC.wasPressed())
  {
    String test = String(rand() % 100);
    char buf[256];
    sprintf(buf, "INSERT INTO xlog (content) values ('data: %d');", rand() % 100);
    query_request(buf);
    // query_request("insert into log select * from user_table limit 10;");
    // rc = db_exec(db1, "CREATE TABLE test1 (id INTEGER, content);");
  }

  delay(1);
}

#if 0
void httpremote_task()
{
  // Core0の優先度3でタスク2起動
  xTaskCreateUniversal(
      task2,        // タスク関数
      "task2",      // タスク名(あまり意味はない)
      8192,         // スタックサイズ
      NULL,         // 引数
      3,            // 優先度(大きい方が高い)
      &task2Handle, // タスクハンドル
      PRO_CPU_NUM   // 実行するCPU(PRO_CPU_NUM or APP_CPU_NUM)
  );
}

#endif

#if 0
void displayTask(void *pvParameters)
{
  while (1)
  {
    // キューを受信
    Queue1Data data1;
    if (xQueueReceive(xQueue1, &data1, 0) == pdTRUE)
    {
      Serial.printf("[task1]type = %d, value = %d\n", data1.type, data1.value);
      // 画面の色を変える
      M5.Lcd.fillScreen((data1.value << 2) & 0xffff);
      // 秒間1件程度しか処理しないためのWait
      delay(1000);
    }
    // Wait(1ミリ秒以上を推奨)
    delay(10);
  }
}
#endif
