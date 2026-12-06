#include "widgets.h"

void init_widgets(struct widget *w)
{
    w[0].dir = BUTTON_WIDGET_DIR;
    w[0].num = BUTTON_WIDGET_MAX;

    w[1].dir = LED_WIDGET_DIR;
    w[1].num = LED_WIDGET_MAX;

    w[2].dir = THERMOMETER_DIR;
    w[2].num = THERMOMETER_MAX;

    w[3].dir = LED_DIGITS_DIR;
    w[3].num = LED_DIGITS_MAX;

    w[4].dir = STR_WIDGET_DIR;
    w[4].num = STR_WIDGET_MAX;
}