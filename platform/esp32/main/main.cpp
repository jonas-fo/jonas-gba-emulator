#include <cstdio>
#include "spi_driver_esp32_c6.hpp"
#include "gc9a01a_driver.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


extern "C" void app_main(void)
{
    init_gc9a01a();
    //set_dc_pin(false);
    //vTaskDelay(pdMS_TO_TICKS(150));
    //spi2_write_byte(0x01);
    //vTaskDelay(pdMS_TO_TICKS(150));
    //spi2_write_byte(0x11);
    //vTaskDelay(pdMS_TO_TICKS(150));
    //spi2_write_byte(0x29);
    //vTaskDelay(pdMS_TO_TICKS(150));
    //spi2_write_byte(0x28);
    //vTaskDelay(pdMS_TO_TICKS(1000));
    set_drawing_window(120,120,5,5);
    uint8_t buffer[5*5*2];
    for(uint32_t i = 0; i < 5*5*2; i+=2){
        buffer[i] = 0xFF;
        buffer[i+1] = 0x00;
    }
    spi2_wait_for_ready();
    //set_dc_pin(true);
    //spi2_write_x_bytes(buffer, 64);
    draw_buffer(buffer, 5*5*2);
    while(true){
        set_dc_pin(false);
        //spi2_write_byte(0x20);
        //vTaskDelay(pdMS_TO_TICKS(1000));
        //spi2_write_byte(0x21);
        //vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
