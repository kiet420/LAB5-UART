#include "command_parser.h"
#include <string.h>

#define MAX_CMD_LEN 10

typedef enum {
    PARSER_IDLE,      /* cho ky tu '!' */
    PARSER_READING    /* dang doc noi dung lenh den khi gap '#' */
} ParserState;

static ParserState parser_state = PARSER_IDLE;
static char cmd_data[MAX_CMD_LEN];
static uint8_t cmd_idx = 0;
static uint8_t last_read = 0;           /* chi so doc cua parser */

uint8_t command_flag = CMD_NONE;

/* Xu ly 1 ky tu */
static void parser_step(uint8_t ch)
{
    switch (parser_state) {
    case PARSER_IDLE:
        if (ch == '!') {
            cmd_idx = 0;
            parser_state = PARSER_READING;
        }
        break;

    case PARSER_READING:
        if (ch == '!') {                         /* gap '!' moi -> bat dau lai */
            cmd_idx = 0;
        } else if (ch == '#') {                  /* ket thuc lenh */
            cmd_data[cmd_idx] = '\0';
            if (strcmp(cmd_data, "RST") == 0) {
                command_flag = CMD_RST;
            } else if (strcmp(cmd_data, "OK") == 0) {
                command_flag = CMD_OK;
            }
            parser_state = PARSER_IDLE;
        } else {
            if (cmd_idx < MAX_CMD_LEN - 1) {
                cmd_data[cmd_idx++] = (char)ch;
            } else {
                parser_state = PARSER_IDLE;      /* lenh qua dai -> bo */
            }
        }
        break;
    }
}

/* Doc het cac ky tu moi trong buffer vong */
void command_parser_fsm(void)
{
    while (last_read != index_buffer) {
        uint8_t ch = buffer[last_read];
        last_read++;
        if (last_read >= MAX_BUFFER_SIZE) last_read = 0;
        parser_step(ch);
    }
}
