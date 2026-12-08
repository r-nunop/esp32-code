#pragma once 

#include <esp_err.h>
#include <sys/types.h>

#include "widgets.h"

/* Command identifiers */
#define READ_OBJ 0x00
#define WRITE_OBJ 0x01
#define WRITE_STR 0x02
#define REPORT_OBJ 0x05
#define ACK 0x06
#define NAK 0x15

/* Other utils */
#define GENIE_LONG_FRAME_LEN 6

typedef struct {
    u_int8_t cmd_code;  // Code of command   
    u_int8_t obj_1;     // Object ID or String Index
    u_int8_t obj_2;     // Object Index or String Length
    u_int8_t obj_3;     // Most Significant Bytes for WRITE_OBJ command (on the other will be 0)
    u_int8_t obj_4;     // Least Significant Bytes for WRITE_OBJ command or String or 0

    char * s;           // String to write (in case of WRITE_STR)

    u_int8_t chksum;    // Checksum byte            
} genie_command;

esp_err_t genie_write(genie_command *c); // Writes and send the command to the screen

esp_err_t genie_read(genie_command *c); // Reads the screen and gets the data on the command 

esp_err_t genie_set_temp(genie_command *c, struct widget *w, int n, u_int16_t temp); // Sets the temperature of the widget thermometer 

esp_err_t genie_set_str(genie_command *c, struct widget *w, int n, char *str); // Sets the string of the widget string 
