#include "freertos/projdefs.h"
#include <stddef.h>
#include <stdint.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <driver/uart.h>
#include <driver/gpio.h>
#include <esp_err.h>
#include <esp_log.h>

#include "uart_config.h"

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

esp_err_t read_data(uint8_t *data, size_t size, int *out_size)
{
    // if (!data || !out_size || size == 0)
    // {
    //    return ESP_ERR_INVALID_SIZE;
    // }

    int result = uart_read_bytes(UART_PORT_NUM, data, size, pdMS_TO_TICKS(100));
    
    if(result < 0)
    {
        *out_size = 0;
        return ESP_FAIL;
    }
    
    return ESP_OK;
}

esp_err_t write_frame(const uint8_t *frame, size_t len)
{
    if(!frame || len == 0)
    {
        return ESP_ERR_INVALID_ARG;
    }

    int result = uart_write_bytes(UART_PORT_NUM, (const char *)frame, len);
    
    return (result == (int)len) ? ESP_OK : ESP_FAIL;
}



void app_main(void)
{
    uint8_t data[128] = {0};

    uint8_t sample_frame[6] = {0x01, 0x00, 0x00, 0x00, 0x01, 0x00};
    sample_frame[5] = sample_frame[0] ^ sample_frame[1] ^ sample_frame[2] ^ sample_frame[3] ^ sample_frame[4];
    
    int tick = 0;

    configure_uart();

    while (1) {
        if((tick % 30) == 0)
        {
            if(write_frame(sample_frame, sizeof(sample_frame)) == ESP_OK)
            {
                ESP_LOG_BUFFER_HEX("LCD_TX", sample_frame, sizeof(sample_frame));
            }
        }

        int length = 0;

        if(read_data(data, sizeof(data), &length) == ESP_OK) //&& length > 0)
        {
            ESP_LOG_BUFFER_HEX(TAG, data, (size_t)length);
        }

        tick++;
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
