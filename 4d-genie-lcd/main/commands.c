#include <string.h>
#include <sys/types.h>

#include "commands.h"
#include "widgets.h"

u_int8_t validate_checksum(struct command c)
{
    u_int8_t result = 0;
    int i;

    result ^= c.cmd_code;
    
    for (i = 0; i < c.param_bytes; i++) {
        
        for(int j = 0; j < strlen(c.params[i]) ; j++)
        {
            result ^= c.params[i][j];
        }
    }

    return result;
}

esp_err_t write_str_command(struct command *c, struct widget *w)
{
    
    c->chksum = validate_checksum(*c);
}

esp_err_t write_obj_command(struct command *c, struct widget *w)
{
    c->chksum = validate_checksum(*c);
}

esp_err_t write(struct command *c, struct widget *w)
{
    if(c->cmd_code == WRITE_STR)
    {
        return write_str_command(c, w);
    }
    else 
    {
        return write_obj_command(c, w);
    }

    return ESP_OK; 
}



