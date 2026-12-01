#pragma once
#include "main.h"
#include "global.h"     // lấy command_flag, command_data, CMD_RST, CMD_OK
#include <stdio.h>

#define ACK_TIMEOUT_MS  3000    // chờ !OK# tối đa 3 giây
extern UART_HandleTypeDef huart2;
extern ADC_HandleTypeDef  hadc1;



void uart_communication_fsm(void);