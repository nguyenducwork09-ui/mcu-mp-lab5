#include "command_parser.h"
extern UART_HandleTypeDef huart2;
extern char temp;

// Biến dùng chung (khai báo extern trong global.h / command_parser.h)
uint8_t   command_flag = 0;
uint8_t   buffer_flag  = 0;
Command_t command_data = CMD_NONE;

char    raw_buf[MAX_BUFFER_SIZE];
uint8_t idx_of_buff_raw = 0;

// Biến nội bộ của parser
static uint8_t read_idx     = 0;
static state_t parser_state = WAIT_START;
static uint8_t cmd_len      = 0;
static char    cmd_buf[MAX_COMMAND_SIZE];


void command_parser_init(){
    HAL_UART_Receive_IT(&huart2, (uint8_t *)&temp, 1); 
}

void command_parser_fsm(){
    while (read_idx != idx_of_buff_raw) {
        char c = raw_buf[read_idx++];
        if (read_idx >= MAX_BUFFER_SIZE) read_idx = 0;

        switch (parser_state) {
        case WAIT_START:
            if (c == '!') {                 // gặp đầu lệnh
                cmd_len = 0;
                parser_state = RECEIVING;
            }
            break;                          // ký tự khác: bỏ qua

        case RECEIVING:
            if (c == '#') {                 // gặp cuối lệnh
                cmd_buf[cmd_len] = '\0';    // thành chuỗi C
                if (strcmp(cmd_buf, "RST") == 0) {
                    command_data = CMD_RST;
                    command_flag = 1;
                } else if (strcmp(cmd_buf, "OK") == 0) {
                    command_data = CMD_OK;
                    command_flag = 1;
                }
                parser_state = WAIT_START;
            } else if (c == '!') {          // gõ '!' giữa chừng: bắt đầu lại
                cmd_len = 0;
            } else if (cmd_len < MAX_COMMAND_SIZE - 1) {
                cmd_buf[cmd_len++] = c;     // ghép ký tự
            } else {                        // quá dài: bỏ lệnh
                parser_state = WAIT_START;
            }
            break;
        }
    }
}