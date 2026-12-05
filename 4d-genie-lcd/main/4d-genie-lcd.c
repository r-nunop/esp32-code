#include <stdint.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <driver/uart.h>
#include <driver/gpio.h>
#include <esp_err.h>
#include <esp_log.h>

#define UART_PORT_NUM UART_NUM_1
#define UART_TX_PIN GPIO_NUM_44
#define UART_RX_PIN GPIO_NUM_1
#define UART_BAUD_RATE 9600

#define BUTTON_WIDGET_DIR 0x06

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

esp_err_t read_data(uint8_t *data, size_t size)
{
    int result = uart_read_bytes(UART_PORT_NUM, data, size, pdMS_TO_TICKS(100));
    return result >= 0 ? ESP_OK : ESP_FAIL;
}

esp_err_t write_data(uint8_t data)
{
    int result = uart_write_bytes(UART_PORT_NUM, &data, 1);
    return result >= 0 ? ESP_OK : ESP_FAIL;
}



void app_main(void)
{
    uint8_t data[128] = {0};
    configure_uart();

    while (1) {
      int placeholder = 1;
      int length = uart_read_bytes(
          UART_PORT_NUM, data, sizeof(data) - placeholder, pdMS_TO_TICKS(100));
      if (length > 0) {
        data[length] = '\0';
        ESP_LOGI(TAG, "Received %d bytes: %s", length, data);
      }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
