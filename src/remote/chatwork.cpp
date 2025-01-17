
#include <Arduino.h>
#include <M5Unified.h>
#include <HTTPClient.h>

#include "remote/chatwork.h"

static QueueHandle_t xRequestQueue;
static TaskHandle_t requestTaskHandle;
static CW_SEND g_data;

String cw_send(CW_SEND &data)
{
    HTTPClient http;
    String payload = "Error";

    char url_buf[256];
    sprintf(url_buf, "https://api.chatwork.com/v2/rooms/%d/messages", data.room_id);

    char buffer[1024];
    sprintf(buffer, "body=%s&self_unread=0", "data.message");
    String formatbuf = String(buffer);

    String cc = String("body=xxx&self_unread=0");

    http.begin(String(url_buf));
    http.addHeader("X-ChatWorkToken", "b90b885f1b54f9810c99f1b9324fc699");
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");
    http.addHeader("Content-Length", String(cc.length()));
    // int httpCode = http.POST(formatbuf);
    int httpCode = http.POST(cc.c_str());
    if (httpCode == HTTP_CODE_OK)
    {
        payload = http.getString();
    }
    M5.Log.printf("status:%d, payload: %s\n", httpCode, payload);
    http.end();
    return payload;
}

void cwtask(void *pvParameters)
{
    while (1)
    {
        xQueueReceive(xRequestQueue, &g_data, portMAX_DELAY);
        M5.Log.println("receive chatwork request");
        {
            String ret = cw_send(g_data);

            M5.Log.printf("test cw : %s\n", g_data.message);
            M5.Display.startWrite();
            M5.Display.clear();
            // M5.Display.drawCircle(data.x, data.y, 10, WHITE);
            // M5.Display.setFont(&fonts::Font0);

            // sprintf_P(buf, PSTR("Uptime: %d sec"), data.message);
            //  M5.Display.printf("sample: %s", buf);

            // M5.Display.drawString(buf, 10, 20);
            M5.Display.endWrite();
            delay(1000);
        }
        delay(5);
    }
}

void copyStringToCharArray(const String &src, char *dest, size_t destSize)
{
    strncpy(dest, src.c_str(), destSize - 1);
    dest[destSize - 1] = '\0'; // Null-terminate to avoid buffer overflow
}

int sendrequest(String msg, int roomid)
{
    g_data.room_id = 12664276;
    sprintf(g_data.message, "%s", msg.c_str());
    // copyStringToCharArray(msg, data.message, sizeof(data.message));
    int ret = xQueueSend(xRequestQueue, &g_data, 0);

    return ret;
}

void init_chatwork(void)
{
    xRequestQueue = xQueueCreate(2, sizeof(CW_SEND));
    xTaskCreateUniversal(
        cwtask,             // タスク関数
        "cwTask",           // タスク名(あまり意味はない)
        16384,              // スタックサイズ
        NULL,               // 引数
        3,                  // 優先度(大きい方が高い)
        &requestTaskHandle, // タスクハンドル
        APP_CPU_NUM         // 実行するCPU(PRO_CPU_NUM or APP_CPU_NUM)
    );
}
