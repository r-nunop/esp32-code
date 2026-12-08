#pragma once 

#include <sys/types.h>

/* Widget identifiers */
#define BUTTON_WIDGET_DIR 0x06
#define LED_WIDGET_DIR 0x0E
#define THERMOMETER_DIR 0x12
#define LED_DIGITS_DIR 0x0F
#define STR_WIDGET_DIR 0x11

/* Number of Widgets that you want to reference */
#define BUTTON_WIDGET_MAX 3
#define LED_WIDGET_MAX 4
#define THERMOMETER_MAX 1
#define LED_DIGITS_MAX 1
#define STR_WIDGET_MAX 1

struct widget {
    u_int8_t dir;   //direction of the widget to reference
    int num;        //number of widgets referenced 
};

/* Widget Type enumeration to make an array of widgets */
enum widget_idx {IDX_BUTTON, IDX_LED, IDX_THERMO, IDX_DIGIT, IDX_STR, WIDGET_COUNT};

void init_widgets(struct widget *w); 



