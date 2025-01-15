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
#include "ui/ui.h"

#define JST (3600 * 9)                                                     // グリニッジ標準時と日本標準時の差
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
  USBSerial.printf("%02d:%02d:%02d\n", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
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
  USBSerial.begin(cfg.serial_baudrate);
  USBSerial.println("monitoring on");

  fsutils_setup();
#if 0
  if (!LittleFS.begin(FORMAT_LITTLEFS_IF_FAILED, "/littlefs"))
  {
    USBSerial.println("Failed to mount file system");
    return;
  }
#endif

  //WiFi.begin(ssid, password);
  //while (WiFi.status() != WL_CONNECTED)
  //{
  //  delay(500);
  //  USBSerial.print('.');
  //}
  wifiMulti.addAP("ASRock", "y24ccdmf"); // モバイルWi-Fiルータ1
  //wifiMulti.addAP("SSID-2", "PASSWORD-2"); // モバイルWi-Fiルータ2
  USBSerial.println("### CONNECTING TO WIFI");
  if(wifiMulti.run() != WL_CONNECTED) {
    Serial.println("### WIFI CONNECT ERROR");
    //esp_deep_sleep_start();
    delay(500);
  }

  configTime(JST, 0, "ntp.nict.jp", "ntp.jst.mfeed.ad.jp");
  while (!getLocalTime(&timeinfo))
  {
    delay(1000);
  }

  USBSerial.println("\nWiFi connected.\n");
  USBSerial.print("Local IP: ");
  USBSerial.println(WiFi.localIP());

  USBSerial.print("Global IP: ");
  USBSerial.println(getGlobalIP());

  printLocalTime();

  // randomSeed(analogRead(A0));

#if 0
  //init_device();
  //ui_init();
#endif

  ticker_offtimer.start();
  ticker_datetime.start();
}

void loop()
{
  //
  M5.update();

  ticker_offtimer.update();
  ticker_datetime.update();
  //  fsutils_loop();
  //  update_device();
  //  ui_update();
  delay(1);
}
