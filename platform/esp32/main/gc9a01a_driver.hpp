#include "spi_driver_esp32_c6.hpp"

void init_gc9a01a();
void set_dc_pin(bool state);
void set_drawing_window(uint8_t x, uint8_t y, uint8_t width, uint8_t height);
void draw_buffer(uint8_t* buffer, uint32_t size);