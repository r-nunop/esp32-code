#include <esp_err.h>
#include <sys/types.h>
#include <wchar.h>

/* Maximun of commands implemented */
#define MAX_COMMANDS 6

/* Command identifiers */
#define READ_OBJ 0x00
#define WRITE_OBJ 0x01
#define WRITE_STR 0x02
#define REPORT_OBJ 0x05
#define ACK 0x06
#define NAK 0x15

struct command {
    u_int8_t cmd_code;          // Code of command 
    int param_bytes;            // Number of parametres of the command       
    char *params[4];             // Parametres  
    u_int8_t chksum;            //Checksum byte            
};

esp_err_t write(struct command *c); 