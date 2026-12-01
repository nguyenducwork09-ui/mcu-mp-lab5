#include "uart_communication.h"

static CommState_t comm_state = COMM_IDLE;
static uint32_t    ADC_value  = 0;
static uint32_t    send_tick  = 0;    // thời điểm gửi gói gần nhất
static char        str[30];


static uint32_t read_adc(void)
{
    uint32_t value = 0;
    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) {
        value = HAL_ADC_GetValue(&hadc1);
    }
    HAL_ADC_Stop(&hadc1);
    return value;
}

static void send_packet(void)
{
    int len = sprintf(str, "!ADC=%lu#\r\n", (unsigned long)ADC_value);
    HAL_UART_Transmit(&huart2, (uint8_t *)str, (uint16_t)len, 1000);
}

void uart_communication_fsm(void)
{
    switch (comm_state) {

    case COMM_IDLE:                          // chờ !RST#
        if (command_flag) {
            command_flag = 0;
            if (command_data == CMD_RST) {
                ADC_value  = read_adc();     // chỉ đọc ADC khi có yêu cầu mới
                comm_state = COMM_SEND_PACKET;
            }
            // nhận OK lúc đang IDLE thì bỏ qua
        }
        break;

    case COMM_SEND_PACKET:                   // gửi gói, bắt đầu đếm giờ
        send_packet();
        send_tick  = HAL_GetTick();
        comm_state = COMM_WAIT_ACK;
        break;

    case COMM_WAIT_ACK:                      // chờ !OK#
        if (command_flag) {
            command_flag = 0;
            if (command_data == CMD_OK) {
                comm_state = COMM_IDLE;      // xong phiên
                break;
            }
            if (command_data == CMD_RST) {
                ADC_value  = read_adc();     // yêu cầu mới, lấy giá trị mới
                comm_state = COMM_SEND_PACKET;
                break;
            }
        }
        if (HAL_GetTick() - send_tick >= ACK_TIMEOUT_MS) {
            comm_state = COMM_SEND_PACKET;   // hết 3s: gửi lại ADC_value cũ
        }
        break;

    default:
        comm_state = COMM_IDLE;
        break;
    }
}