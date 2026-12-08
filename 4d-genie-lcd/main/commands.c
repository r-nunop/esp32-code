#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <esp_err.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

#include "commands.h"
#include "freertos/projdefs.h"
#include "widgets.h"
#include "uart_config.h"

extern SemaphoreHandle_t uart_mutex;

u_int8_t validate_checksum(genie_command c)
{
    u_int8_t result = 0;

    result ^= c.cmd_code;
    result ^= c.obj_1;
    result ^= c.obj_2;
    result ^= c.obj_3;
    
    if(c.cmd_code == WRITE_STR)
    {
        for(int i = 0 ; i < strlen(c.s) ; i++)
        {
            result ^= (u_int8_t)c.s[i]; 
        }
    }
    else 
    {
        result ^= c.obj_4;
    }

    return result;
}

esp_err_t write_str_command(genie_command *c)
{
    esp_err_t err;
    
    if ( c == NULL || c->s == NULL ) 
    {
        return ESP_ERR_INVALID_ARG;
    }

    if(uart_mutex == NULL)
    {
        return ESP_ERR_INVALID_STATE;
    }   

    size_t len = strlen(c->s);
    if(len > 255)
    {
        return ESP_ERR_INVALID_ARG;
    }

    c->chksum = validate_checksum(*c);
    
    u_int8_t first_frame[3] = {
        c->cmd_code, 
        c->obj_1,       // String Index
        c->obj_2        // String Length
    };
    
    if(xSemaphoreTake(uart_mutex, (TickType_t)(100 / portTICK_PERIOD_MS)) != pdTRUE)
    {
        return ESP_ERR_TIMEOUT;
    }    

    err = write_frame(first_frame, sizeof(first_frame)); 

    if(err == ESP_OK && len > 0)
    {
        err = write_frame((const uint8_t *)c->s, len);
    }

    if(err == ESP_OK)
    {
        err = write_frame(&c->chksum, sizeof(c->chksum));
    }

    xSemaphoreGive(uart_mutex);
    return err;
}

esp_err_t write_obj_command(genie_command *c)
{
    if(c == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    if(uart_mutex == NULL)
    {
        return ESP_ERR_INVALID_STATE;
    }

    c->chksum = validate_checksum(*c);

    if(xSemaphoreTake(uart_mutex, pdMS_TO_TICKS(100)) != pdTRUE)
    {
        return ESP_ERR_TIMEOUT; 
    }

    esp_err_t err;

    if(c->cmd_code == READ_OBJ)
    {
        uint8_t frame[4] = {
            c->cmd_code, 
            c->obj_1, 
            c->obj_2, 
            c->chksum
        };
        err = write_frame(frame, sizeof(frame)); 
    }
    else 
    {
        u_int8_t frame[6] = {
        c->cmd_code,
        c->obj_1,
        c->obj_2, 
        c->obj_3, 
        c->obj_4, 
        c->chksum
        };
        err = write_frame(frame, sizeof(frame)); 
    }

    xSemaphoreGive(uart_mutex);
    return err;
}

esp_err_t genie_write(genie_command *c)
{
    if(c->cmd_code == WRITE_STR)
    {
        return write_str_command(c);
    }
    else 
    {
        return write_obj_command(c);
    }

    return ESP_OK; 
}

esp_err_t genie_read(genie_command *c)
{
    if( c == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    memset(c, 0, sizeof(*c));

    u_int8_t data[GENIE_LONG_FRAME_LEN];  
    int length = 0;

    if(read_data(data, 1, &length) != ESP_OK || length < 1)
    {
        return ESP_ERR_INVALID_RESPONSE;
    }

    c->cmd_code = data[0];

    if(c->cmd_code == ACK || c->cmd_code == NAK)
    {
        return ESP_OK; 
    }

    while (length < GENIE_LONG_FRAME_LEN) 
    {
        int bytes_read = 0;

        esp_err_t err = read_data(&data[length], GENIE_LONG_FRAME_LEN - length, &bytes_read); 

        if(err != ESP_OK || bytes_read <= 0)
        {
            return ESP_ERR_INVALID_RESPONSE; 
        }

        length += bytes_read;
    }

    u_int8_t exp_chksum = 0; 

    for (int i = 0; i < GENIE_LONG_FRAME_LEN - 1; i++) {
        exp_chksum ^= data[i];
    }

    if(exp_chksum != data[5])
    {
        return ESP_ERR_INVALID_RESPONSE;
    }

    c->obj_1 = data[1];
    c->obj_2 = data[2];
    c->obj_3 = data[3];
    c->obj_4 = data[4];
    c->chksum = data[5];

    return ESP_OK;
}

esp_err_t genie_set_temp(genie_command *c, struct widget *w, int n, u_int16_t temp)
{
    if(temp < 0 || c == NULL || w == NULL || temp > 65535 || n < 0 || n <= w[IDX_THERMO].num)
    {
        return ESP_ERR_INVALID_ARG;
    }

    memset(c, 0, sizeof(*c));

    c->cmd_code = WRITE_OBJ; 
    c->obj_1    = w[IDX_THERMO].dir; 
    c->obj_2    = (u_int8_t)n;
    c->obj_3    = (uint8_t)((temp >> 8) & 0xFF);
    c->obj_4    = (uint8_t)((temp << 8) & 0xFF);  
    c->chksum   = validate_checksum(*c); 
}

esp_err_t genie_set_str(genie_command *c, struct widget *w, int n, char *str)
{
    if(str == NULL || c == NULL || w == NULL || n >= w[IDX_STR].num || n < 0)
    {
        return ESP_ERR_INVALID_ARG; 
    } 

    if(strlen(str) > 255)
    {
       return ESP_ERR_INVALID_ARG;  
    }

    memset(c, 0, sizeof(*c)); 

    c->cmd_code = WRITE_STR; 
    c->obj_1    = n;
    c->obj_2    = strlen(str);
    c->s        = str; 
    c->chksum   = validate_checksum(*c);
}