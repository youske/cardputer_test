#include <Arduino.h>
#include <M5Unified.h>
#include "device/device.h"

static QueueHandle_t buttonQueue;
static TaskHandle_t buttonTaskHandle;

int pushButtonQueue(void)
{
    ButtonData data;
    data.value = random() % 100;
    data.x = random() % 30;
    data.y = random() % 30;
    int ret = xQueueSend(buttonQueue, &data, 0);
    return ret;
}

void buttonTask(void *pvParameters)
{
    while (1)
    {
        ButtonData data;
        if (xQueueReceive(buttonQueue, &data, 0) == pdTRUE)
        {
            char buf[128];
            USBSerial.printf("test put : %d\n", data.value);
            M5.Display.startWrite();
            M5.Display.clear();
            M5.Display.drawCircle(data.x, data.y, 10, WHITE);
            M5.Display.setFont(&fonts::Font0);

            sprintf_P(buf, PSTR("Uptime: %d sec"), data.value);
            // M5.Display.printf("sample: %s", buf);

            M5.Display.drawString(buf, 10, 20);
            M5.Display.endWrite();
            delay(1000);
        }
        delay(5);
    }
}

void init_device(void)
{
    buttonQueue = xQueueCreate(8, sizeof(ButtonData));
    xTaskCreateUniversal(
        buttonTask,        // タスク関数
        "buttonTask",      // タスク名(あまり意味はない)
        4096,              // スタックサイズ
        NULL,              // 引数
        3,                 // 優先度(大きい方が高い)
        &buttonTaskHandle, // タスクハンドル
        PRO_CPU_NUM        // 実行するCPU(PRO_CPU_NUM or APP_CPU_NUM)
    );
}
