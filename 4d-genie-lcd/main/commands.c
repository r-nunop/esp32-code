#include "commands.h"
#include <sys/types.h>

u_int8_t validate_checksum(struct command c)
{
    u_int8_t result = 0;
    int i;

    for(i = 0; i < sizeof(c.cmd_code); i++)
    {
        result ^= c.cmd_code << 8;
        result ^= c.cmd_code >> 8;
    }
    
    for (i = 0; i < c.param_bytes; i++) {
        if(i == 3)
        {
            /* Consult on the dir. Table and takes the string or array */
        }

        result ^= c.params[i];
    }


    return result;
}