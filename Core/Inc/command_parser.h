#pragma once
#include <stdint.h>
#include <string.h>
#include "global.h"
#include "main.h"

#define MAX_BUFFER_SIZE 30
#define MAX_COMMAND_SIZE 10

// Dùng chung với ngắt UART trong main.c (định nghĩa trong command_parser.c)
extern char    raw_buf[MAX_BUFFER_SIZE];
extern uint8_t idx_of_buff_raw;

void command_parser_fsm();
void command_parser_init();