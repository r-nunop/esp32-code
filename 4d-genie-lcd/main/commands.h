#include <esp_err.h>
#include <sys/types.h>

/* Command identifiers */
#define READ_OBJ "0x00"
#define WRITE_OBJ "0x01"
#define WRITE_STR "0x02"
#define REPORT_OBJ "0x05"

struct widget {
    u_int16_t dir;  //direction of the widget to reference
    int num;        //number of widgets present on the screen 
};

struct command {
    u_int16_t cmd_code;         // Code of command 
    int param_bytes;            // Number of parametres of the command       
    char params[4];
    u_int8_t chksum;  
};

