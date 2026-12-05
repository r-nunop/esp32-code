#include <stdint.h>
#include <stdio.h>

#include <freertos/FreeRTOS.h>
#include <driver/uart.h>
#include <driver/gpio.h>
#include <sys/types.h>

#define UART_PORT_NUM UART_NUM_1
#define UART_TX_PIN GPIO_NUM_44
#define UART_RX_PIN GPIO_NUM_1
#define UART_BAUD_RATE 9600

static const char *TAG = "4D-GENIE-LCD";

void configure_uart(void)
{
   uart_config_t uart_config = {
        .baud_rate = UART_BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };

   ESP_ERROR_CHECK(uart_driver_install(UART_PORT_NUM, 1024, 0, 0, NULL, 0));
   ESP_ERROR_CHECK(uart_param_config(UART_PORT_NUM, &uart_config));
   ESP_ERROR_CHECK(uart_set_pin(UART_PORT_NUM, UART_TX_PIN, UART_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
}

esp_err_t read_data(void)
{

    return ESP_OK;
}

esp_err_t write_data(u_int8_t data)
{
    
    return ESP_OK;
}



void app_main(void)
{
    configure_uart();
}
