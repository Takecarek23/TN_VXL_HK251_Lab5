/*
 * command_parser.c
 *
 *  Created on: Nov 13, 2025
 *      Author: TRONG
 */

#include "command_parser.h"

// Biến toàn cục
uint8_t temp = 0;
uint8_t buffer[MAX_BUFFER_SIZE];
uint8_t index_buffer = 0;
uint8_t buffer_flag = 0;
uint8_t command_flag = CMD_NONE;

// Khởi tạo command parser
void command_parser_init(void) {
    index_buffer = 0;
    buffer_flag = 0;
    command_flag = CMD_NONE;

    // Clear buffer
    for(int i = 0; i < MAX_BUFFER_SIZE; i++) {
        buffer[i] = 0;
    }
}

// Reset buffer về trạng thái ban đầu
void command_parser_reset(void) {
    index_buffer = 0;
    buffer_flag = 0;
}

// Kiểm tra lệnh !RST# trong buffer
static uint8_t check_rst_command(void) {
    // Cần ít nhất 5 ký tự: !RST#
    if(index_buffer >= 5) {
        if(buffer[index_buffer - 5] == '!' &&
           buffer[index_buffer - 4] == 'R' &&
           buffer[index_buffer - 3] == 'S' &&
           buffer[index_buffer - 2] == 'T' &&
           buffer[index_buffer - 1] == '#') {
            return 1;
        }
    }
    return 0;
}

// Kiểm tra lệnh !OK# trong buffer
static uint8_t check_ok_command(void) {
    // Cần ít nhất 4 ký tự: !OK#
    if(index_buffer >= 4) {
        if(buffer[index_buffer - 4] == '!' &&
           buffer[index_buffer - 3] == 'O' &&
           buffer[index_buffer - 2] == 'K' &&
           buffer[index_buffer - 1] == '#') {
            return 1;
        }
    }
    return 0;
}

// FSM xử lý command parsing
void command_parser_fsm(void) {
    // Chỉ xử lý khi có ký tự mới
    if(buffer_flag == 0) {
        return;
    }

    // Kiểm tra ký tự kết thúc '#'
    if(buffer[index_buffer - 1] == '#') {

        // Kiểm tra lệnh !RST#
        if(check_rst_command()) {
            command_flag = CMD_RST;
            command_parser_reset();
            return;
        }

        // Kiểm tra lệnh !OK#
        if(check_ok_command()) {
            command_flag = CMD_OK;
            command_parser_reset();
            return;
        }

        // Lệnh không hợp lệ, reset buffer
        command_parser_reset();
    }

    // Kiểm tra buffer overflow
    if(index_buffer >= MAX_BUFFER_SIZE - 1) {
        command_parser_reset();
    }
}
