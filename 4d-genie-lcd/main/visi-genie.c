#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_log.h"
#include "esp_err.h"

#include "uart_config.h"
#include "widgets.h"
#include "commands.h"

static const char *TAG = "GENIE_TEST";

SemaphoreHandle_t uart_mutex = NULL;

static void check_ack(const char *test_name)
{
    genie_command resp;
    esp_err_t err = genie_read(&resp);

    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "[%s] Error leyendo respuesta: %s", test_name, esp_err_to_name(err));
        return;
    }

    if (resp.cmd_code == ACK)
    {
        ESP_LOGI(TAG, "[%s] OK -> Pantalla respondio ACK (0x06)", test_name);
    }
    else if (resp.cmd_code == NAK)
    {
        ESP_LOGW(TAG, "[%s] Pantalla respondio NAK (0x15) -> revisa ID/indice/checksum", test_name);
    }
    else
    {
        ESP_LOGI(TAG, "[%s] Trama inesperada: cmd=0x%02X obj1=0x%02X obj2=0x%02X val=%u",
                 test_name, resp.cmd_code, resp.obj_1, resp.obj_2,
                 (unsigned)((resp.obj_3 << 8) | resp.obj_4));
    }
}

void app_main(void)
{
    uart_mutex = xSemaphoreCreateMutex();
    if (uart_mutex == NULL)
    {
        ESP_LOGE(TAG, "No se pudo crear uart_mutex");
        return;
    }

    configure_uart();

    struct widget widgets[WIDGET_COUNT];
    init_widgets(widgets);

    ESP_LOGI(TAG, "Esperando arranque de la pantalla (3 s)...");
    vTaskDelay(pdMS_TO_TICKS(3000));

    /* --- PRUEBA 1: Termometro (WRITE_OBJ) --- */
    genie_command cmd;
    esp_err_t err = genie_set_temp(&cmd, widgets, 0, 25);
    if (err == ESP_OK)
    {
        err = genie_write(&cmd);
        if (err == ESP_OK)
        {
            check_ack("WRITE_OBJ Termometro=25");
        }
        else
        {
            ESP_LOGE(TAG, "Fallo enviando temperatura: %s", esp_err_to_name(err));
        }
    }
    else
    {
        ESP_LOGE(TAG, "Parametros invalidos en genie_set_temp: %s", esp_err_to_name(err));
    }

    vTaskDelay(pdMS_TO_TICKS(500));

    /* --- PRUEBA 2: Cadena de texto (WRITE_STR) --- */
    err = genie_set_str(&cmd, widgets, 0, "Prueba OK");
    if (err == ESP_OK)
    {
        err = genie_write(&cmd);
        if (err == ESP_OK)
        {
            check_ack("WRITE_STR 'Prueba OK'");
        }
        else
        {
            ESP_LOGE(TAG, "Fallo enviando string: %s", esp_err_to_name(err));
        }
    }
    else
    {
        ESP_LOGE(TAG, "Parametros invalidos en genie_set_str: %s", esp_err_to_name(err));
    }

    /* --- PRUEBA 3: Escucha continua de eventos (botones / reportes) --- */
    ESP_LOGI(TAG, "Escuchando eventos de la pantalla...");
    while (1)
    {
        genie_command evt;
        if (genie_read(&evt) == ESP_OK)
        {
            uint16_t value = (uint16_t)((evt.obj_3 << 8) | evt.obj_4);
            ESP_LOGI(TAG, "RX -> cmd=0x%02X obj_id=0x%02X idx=%u val=%u chk=0x%02X",
                     evt.cmd_code, evt.obj_1, evt.obj_2, value, evt.chksum);
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

