#pragma once

struct ButtonData
{
    int x;
    int y;
    int value;
};

int pushButtonQueue(void);

void init_device(void);
void update_device(void);
