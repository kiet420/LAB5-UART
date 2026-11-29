#include "uart_communication.h"
#include "command_parser.h"
#include <stdio.h>

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

#define TIMEOUT_MS 3000

typedef enum {
    UART_IDLE,       /* cho lenh !RST# */
    UART_WAIT_OK     /* da gui goi, cho !OK# trong 3 giay */
} UartState;

static UartState uart_state = UART_IDLE;
static uint32_t ADC_value = 0;
static uint32_t tick_start = 0;
static char str[40];

static void send_packet(void)
{
    int len = sprintf(str, "!ADC=%lu#\r\n", (unsigned long)ADC_value);
    HAL_UART_Transmit(&huart2, (uint8_t *)str, (uint16_t)len, 1000);
}

void uart_communiation_fsm(void)
{
    switch (uart_state) {
    case UART_IDLE:
        if (command_flag == CMD_RST) {
            command_flag = CMD_NONE;
            ADC_value = HAL_ADC_GetValue(&hadc1);   /* doc gia tri moi 1 lan */
            send_packet();
            tick_start = HAL_GetTick();
            uart_state = UART_WAIT_OK;
        } else {
            command_flag = CMD_NONE;                /* bo lenh khong hop le */
        }
        break;

    case UART_WAIT_OK:
        if (command_flag == CMD_OK) {
            command_flag = CMD_NONE;
            uart_state = UART_IDLE;
        } else if (HAL_GetTick() - tick_start >= TIMEOUT_MS) {
            send_packet();                          /* gui lai, GIU NGUYEN ADC_value cu */
            tick_start = HAL_GetTick();
        } else {
            command_flag = CMD_NONE;                /* bo lenh RST thua khi dang cho */
        }
        break;
    }
}
