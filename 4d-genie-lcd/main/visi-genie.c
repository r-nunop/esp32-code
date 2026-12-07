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
