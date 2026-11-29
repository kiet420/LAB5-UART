#ifndef INC_COMMAND_PARSER_H_
#define INC_COMMAND_PARSER_H_

#include "main.h"

#define MAX_BUFFER_SIZE 30

/* Gia tri cua command_flag */
#define CMD_NONE 0
#define CMD_RST  1
#define CMD_OK   2

/* Cac bien nay duoc dinh nghia trong main.c */
extern uint8_t buffer[MAX_BUFFER_SIZE];
extern volatile uint8_t index_buffer;   /* chi so ghi (ISR) */
extern volatile uint8_t buffer_flag;    /* co bao co du lieu moi */

/* Dinh nghia trong command_parser.c */
extern uint8_t command_flag;

void command_parser_fsm(void);

#endif /* INC_COMMAND_PARSER_H_ */
