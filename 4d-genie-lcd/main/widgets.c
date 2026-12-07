#include "widgets.h"

void init_widgets(struct widget *w)
{
    w[IDX_BUTTON].dir = BUTTON_WIDGET_DIR;
    w[IDX_BUTTON].num = BUTTON_WIDGET_MAX;

    w[IDX_LED].dir = LED_WIDGET_DIR;
    w[IDX_LED].num = LED_WIDGET_MAX;

    w[IDX_THERMO].dir = THERMOMETER_DIR;
    w[IDX_THERMO].num = THERMOMETER_MAX;

    w[IDX_DIGIT].dir = LED_DIGITS_DIR;
    w[IDX_DIGIT].num = LED_DIGITS_MAX;

    w[IDX_STR].dir = STR_WIDGET_DIR;
    w[IDX_STR].num = STR_WIDGET_MAX;
}