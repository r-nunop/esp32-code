#include <stdio.h>

#include <driver/gpio.h>
#include <ds18b20.h>
#include <onewire_bus.h>

#define ONEWIRE_BUS_GPIO GPIO_NUM_19
#define MAX_ONEWIRE_DS18B20 1

void configure_onewire()
{
    onewire_bus_handle_t bus = NULL;
    onewire_bus_config_t bus_config = {
        .bus_gpio_num = ONEWIRE_BUS_GPIO,
        .flags = {
            .en_pull_up = true,
        }
    }
}

void read_sensor()
{

}

void app_main(void)
{

}
