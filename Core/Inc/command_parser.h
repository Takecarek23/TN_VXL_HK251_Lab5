/*
 * command_parser.h
 *
 *  Created on: Nov 13, 2025
 *      Author: TRONG
 */

#ifndef INC_COMMAND_PARSER_H_
#define INC_COMMAND_PARSER_H_

#include "main.h"

// Định nghĩa các command flags
#define CMD_NONE 0
#define CMD_RST  1
#define CMD_OK   2

// Kích thước buffer
#define MAX_BUFFER_SIZE 30

// Biến extern để các module khác truy cập
extern uint8_t temp;
extern uint8_t buffer[MAX_BUFFER_SIZE];
extern uint8_t index_buffer;
extern uint8_t buffer_flag;
extern uint8_t command_flag;

// Hàm khởi tạo command parser
void command_parser_init(void);

// FSM xử lý command
void command_parser_fsm(void);

// Hàm reset buffer
void command_parser_reset(void);

#endif /* INC_COMMAND_PARSER_H_ */
