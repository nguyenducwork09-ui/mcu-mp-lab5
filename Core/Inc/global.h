#pragma once
#include <stdint.h>

//
typedef enum{
    WAIT_START,
    RECEIVING
} state_t;


typedef enum {
    CMD_NONE = 0,   // chưa có lệnh
    CMD_RST,        // người dùng gõ !RST#
    CMD_OK          // người dùng gõ !OK#
} Command_t;


typedef enum {
    COMM_IDLE = 0,
    COMM_SEND_PACKET,
    COMM_WAIT_ACK
} CommState_t;
// 
extern uint8_t   command_flag;
extern uint8_t   buffer_flag;
extern Command_t command_data;


