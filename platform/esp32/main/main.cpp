#include <cstdio>
#include "spi_driver_esp32_c6.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


extern "C" void app_main(void)
{
    spi2_init();
    set_dc_pin(false);
    vTaskDelay(pdMS_TO_TICKS(150));
    spi2_write_byte(0x01);
    vTaskDelay(pdMS_TO_TICKS(150));
    spi2_write_byte(0x11);
    vTaskDelay(pdMS_TO_TICKS(150));
    spi2_write_byte(0x29);
    vTaskDelay(pdMS_TO_TICKS(150));
    //spi2_write_byte(0x28);
    //vTaskDelay(pdMS_TO_TICKS(1000));
    while(true){
        spi2_write_byte(0x20);
        vTaskDelay(pdMS_TO_TICKS(1000));
        spi2_write_byte(0x21);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
