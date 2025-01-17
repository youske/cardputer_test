#pragma once

struct CW_SEND
{
    int room_id;
    char message[1024];
};

int sendrequest(String msg, int roomid);

void init_chatwork(void);
