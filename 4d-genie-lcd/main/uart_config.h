#pragma once

#include <esp_err.h>

#define UART_PORT_NUM UART_NUM_1
#define UART_TX_PIN GPIO_NUM_26
#define UART_RX_PIN GPIO_NUM_27
#define UART_BAUD_RATE 9600

void configure_uart(void);
esp_err_t read_data(uint8_t *data, size_t size, int *out_size);
esp_err_t write_frame(const uint8_t *frame, size_t len);
