#include "gc9a01a_driver.hpp"

void init_gc9a01a(){
    spi2_init();

    volatile uint32_t* gpio_enable_w1ts_reg = reinterpret_cast<volatile uint32_t*> (GPIO_BASE_ADDRESS+GPIO_ENABLE_W1TS_REG);
    *gpio_enable_w1ts_reg = (1U << D3);

    //Set gpio d3 to a regular old GPIO pin
    volatile uint32_t* gpio_funcd3_out_sel_cfg_reg = reinterpret_cast<volatile uint32_t*> (GPIO_BASE_ADDRESS+GPIO_FUNCx_OUT_SEL_CFG_REG(D3));
    *gpio_funcd3_out_sel_cfg_reg = ((*gpio_funcd3_out_sel_cfg_reg & ~(0b11111111U)) | 128U | GPIO_FUNCx_OEN_SEL) & (~(GPIO_FUNCx_OEN_INV_SEL | GPIO_FUNCx_OUT_INV_SEL));
    volatile uint32_t* io_mux_gpiod3_reg = reinterpret_cast<volatile uint32_t*> (IO_MUX_BASE_ADDRESS+IO_MUX_GPIOn_REG(D3));
    *io_mux_gpiod3_reg = (*io_mux_gpiod3_reg & ~(0b111U << 12)) | IO_MUX_MCU_SEL;
    spi2_wait_for_ready();
    set_dc_pin(false);
    spi2_write_byte(0x3A);
    spi2_wait_for_ready();
    set_dc_pin(true);
    spi2_write_byte(0b00000101);
    spi2_wait_for_ready();

    set_dc_pin(false);
    spi2_write_byte(0x01);
}

void set_dc_pin(bool state){
    spi2_wait_for_ready(); // Have to wait, because SPI might be busy and then it will not have the intended effect.
    if(state){
        volatile uint32_t* gpio_out_w1ts_reg = reinterpret_cast<volatile uint32_t*> (GPIO_BASE_ADDRESS+GPIO_OUT_W1TS_REG);
        *gpio_out_w1ts_reg = (1U << D3);
    } else {
        volatile uint32_t* gpio_out_w1tc_reg = reinterpret_cast<volatile uint32_t*> (GPIO_BASE_ADDRESS+GPIO_OUT_W1TC_REG);
        *gpio_out_w1tc_reg = (1U << D3);

    }
}

void set_drawing_window(uint8_t x, uint8_t y, uint8_t width, uint8_t height){
    spi2_wait_for_ready();
    set_dc_pin(false);
    spi2_write_byte(0x2A);
    spi2_wait_for_ready();
    set_dc_pin(true);
    uint8_t data[4];
    data[0] = 0;
    data[1] = x;
    data[2] = 0;
    data[3] = x+width-1;
    spi2_write_x_bytes(data, 4);

    spi2_wait_for_ready();
    set_dc_pin(false);
    spi2_write_byte(0x2B);
    spi2_wait_for_ready();
    set_dc_pin(true);
    data[0] = 0;
    data[1] = y;
    data[2] = 0;
    data[3] = y+height-1;
    spi2_write_x_bytes(data, 4);

    spi2_wait_for_ready();
    set_dc_pin(false);
    spi2_write_byte(0x2C);
    spi2_wait_for_ready();

}

void draw_buffer(uint8_t* buffer, uint32_t size){
    spi2_wait_for_ready();
    set_dc_pin(false);
    spi2_write_byte(0x3C);
    spi2_wait_for_ready();
    set_dc_pin(true);
    for(uint32_t i = 0; i < size; i+=64){
        uint32_t chunk_size = (size-i > 64) ? 64 : size-i;
        spi2_write_x_bytes(buffer+i, chunk_size);
    }
    //spi2_write_x_bytes(buffer, size);
}