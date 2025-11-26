/*
 * uart_communication.h
 *
 *  Created on: Nov 13, 2025
 *      Author: TRONG
 */

#ifndef INC_UART_COMMUNICATION_H_
#define INC_UART_COMMUNICATION_H_

#include "main.h"

// Định nghĩa timeout (ms)
#define TIMEOUT_MS 3000

// Định nghĩa các trạng thái
#define STATE_INIT    0
#define STATE_WAIT_OK 1

// Hàm khởi tạo UART communication FSM
void uart_communication_init(void);

// FSM xử lý UART communication
void uart_communication_fsm(void);

// Hàm lấy trạng thái hiện tại (để debug)
uint8_t uart_get_current_state(void);

#endif /* INC_UART_COMMUNICATION_H_ */
