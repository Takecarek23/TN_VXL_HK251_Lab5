/*
 * uart_communication.c
 *
 *  Created on: Nov 13, 2025
 *      Author: TRONG
 */

#include "uart_communication.h"
#include "command_parser.h"
#include <stdio.h>
#include <string.h>

// Biến extern từ main.c
extern UART_HandleTypeDef huart2;
extern ADC_HandleTypeDef hadc1;

// Biến trạng thái FSM
static uint8_t uart_state = STATE_INIT;

// Biến lưu thời điểm bắt đầu timeout
static uint32_t timer_timeout = 0;

// Biến lưu giá trị ADC để gửi lại khi timeout
static uint32_t adc_value_to_send = 0;

// Buffer để tạo chuỗi gửi
static char tx_buffer[50];

// Khởi tạo UART communication FSM
void uart_communication_init(void) {
    uart_state = STATE_INIT;
    timer_timeout = 0;
    adc_value_to_send = 0;
}

// Đọc giá trị ADC
static uint32_t read_adc_value(void) {
    return HAL_ADC_GetValue(&hadc1);
}

// Gửi packet ADC qua UART
static void send_adc_packet(uint32_t adc_val) {
    // Tạo chuỗi theo format !ADC=xxxx#
    int len = sprintf(tx_buffer, "!ADC=%lu#\r\n", adc_val);

    // Gửi qua UART
    HAL_UART_Transmit(&huart2, (uint8_t*)tx_buffer, len, 1000);
}

// Xử lý trạng thái INIT
static void handle_INIT_state(void) {
    // Kiểm tra lệnh RST
    if(command_flag == CMD_RST) {
        // Đọc giá trị ADC
        adc_value_to_send = read_adc_value();

        // Gửi packet
        send_adc_packet(adc_value_to_send);

        // Bắt đầu đếm timeout
        timer_timeout = HAL_GetTick();

        // Chuyển sang trạng thái WAIT_OK
        uart_state = STATE_WAIT_OK;

        // Xóa command flag
        command_flag = CMD_NONE;
    }
    // Nếu nhận OK khi đang INIT thì bỏ qua
    else if(command_flag == CMD_OK) {
        command_flag = CMD_NONE;
    }
}

// Xử lý trạng thái WAIT_OK
static void handle_wait_ok_state(void) {
    // Kiểm tra đã nhận !OK# chưa
    if(command_flag == CMD_OK) {
        // Nhận được OK, quay về INIT
        uart_state = STATE_INIT;
        command_flag = CMD_NONE;
        return;
    }

    // Kiểm tra nếu nhận !RST# mới khi đang chờ !OK#
    if(command_flag == CMD_RST) {
        // Đọc ADC mới
        adc_value_to_send = read_adc_value();

        // Gửi packet mới
        send_adc_packet(adc_value_to_send);

        // Reset timeout
        timer_timeout = HAL_GetTick();

        // Xóa command flag
        command_flag = CMD_NONE;

        // Vẫn ở trạng thái WAIT_OK
        return;
    }

    // Kiểm tra timeout (3 giây)
    if((HAL_GetTick() - timer_timeout) >= TIMEOUT_MS) {
        // Gửi lại packet với giá trị ADC cũ
        send_adc_packet(adc_value_to_send);

        // Reset timer để đếm lại 3 giây
        timer_timeout = HAL_GetTick();
    }
}

// FSM xử lý UART communication
void uart_communication_fsm(void) {
    switch(uart_state) {
        case STATE_INIT:
            handle_INIT_state();
            break;

        case STATE_WAIT_OK:
            handle_wait_ok_state();
            break;

        default:
            // State không hợp lệ, reset về INIT
            uart_state = STATE_INIT;
            break;
    }
}
