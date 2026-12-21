#include "spi_driver_esp32_c6.hpp"
//TODO: This is currently hard coded for the GC9A01A and ESP32-C6, but should be made more generic to support other displays as well.
void spi2_init(){
    //enable the SPI pins
    volatile uint32_t* gpio_enable_w1ts_reg = reinterpret_cast<volatile uint32_t*> (GPIO_BASE_ADDRESS+GPIO_ENABLE_W1TS_REG);
    volatile uint32_t* gpio_enable_w1tc_reg = reinterpret_cast<volatile uint32_t*> (GPIO_BASE_ADDRESS+GPIO_ENABLE_W1TC_REG);
    *gpio_enable_w1ts_reg = 1 << D1;
    *gpio_enable_w1ts_reg = 1 << D8;
    *gpio_enable_w1tc_reg = 1 << D9;
    *gpio_enable_w1ts_reg = 1 << D10;
    //Set gpio in d1 to route to fspics0
    volatile uint32_t* gpio_funcd1_out_sel_cfg_reg = reinterpret_cast<volatile uint32_t*> (GPIO_BASE_ADDRESS+GPIO_FUNCx_OUT_SEL_CFG_REG(D1));
    *gpio_funcd1_out_sel_cfg_reg = ((*gpio_funcd1_out_sel_cfg_reg & ~(0b11111111U)) | FSPICS0 | GPIO_FUNCx_OEN_SEL) & (~(GPIO_FUNCx_OEN_INV_SEL | GPIO_FUNCx_OUT_INV_SEL));
    volatile uint32_t* io_mux_gpiod1_reg = reinterpret_cast<volatile uint32_t*> (IO_MUX_BASE_ADDRESS+IO_MUX_GPIOn_REG(D1));
    *io_mux_gpiod1_reg = (*io_mux_gpiod1_reg & ~(0b111U << 12)) | IO_MUX_MCU_SEL;
    

    //Set gpio d8 to route the clock
    volatile uint32_t* gpio_funcd8_out_sel_cfg_reg = reinterpret_cast<volatile uint32_t*> (GPIO_BASE_ADDRESS+GPIO_FUNCx_OUT_SEL_CFG_REG(D8));
    *gpio_funcd8_out_sel_cfg_reg = ((*gpio_funcd8_out_sel_cfg_reg & ~(0b11111111U)) | FSPICLK | GPIO_FUNCx_OEN_SEL) & (~(GPIO_FUNCx_OEN_INV_SEL | GPIO_FUNCx_OUT_INV_SEL));
    volatile uint32_t* io_mux_gpiod8_reg = reinterpret_cast<volatile uint32_t*> (IO_MUX_BASE_ADDRESS+IO_MUX_GPIOn_REG(D8));
    *io_mux_gpiod8_reg = (*io_mux_gpiod8_reg & ~(0b111U << 12)) | IO_MUX_MCU_SEL;

    //pin d9 is data input, so it is the other way around
    volatile uint32_t* gpio_funcfspiq_in_sel_cfg_reg = reinterpret_cast<volatile uint32_t*> (GPIO_BASE_ADDRESS+GPIO_FUNCy_IN_SEL_CFG_REG(FSPIQ));
    *gpio_funcfspiq_in_sel_cfg_reg = (*gpio_funcfspiq_in_sel_cfg_reg & ~(0b11111111U)) | D9;
    *gpio_funcfspiq_in_sel_cfg_reg |= GPIO_SIGy_IN_SEL;
    volatile uint32_t* io_mux_gpiod9_reg = reinterpret_cast<volatile uint32_t*> (IO_MUX_BASE_ADDRESS+IO_MUX_GPIOn_REG(D9));
    *io_mux_gpiod9_reg = (*io_mux_gpiod9_reg & ~(0b111U << 12)) | IO_MUX_MCU_SEL;
    *io_mux_gpiod9_reg |= IO_MUX_MCU_IE;

    //set gpio d10 to route to data output
    volatile uint32_t* gpio_funcd10_out_sel_cfg_reg = reinterpret_cast<volatile uint32_t*> (GPIO_BASE_ADDRESS+GPIO_FUNCx_OUT_SEL_CFG_REG(D10));
    *gpio_funcd10_out_sel_cfg_reg = ((*gpio_funcd10_out_sel_cfg_reg & ~(0b11111111U)) | FSPID | GPIO_FUNCx_OEN_SEL) & (~(GPIO_FUNCx_OEN_INV_SEL | GPIO_FUNCx_OUT_INV_SEL));
    volatile uint32_t* io_mux_gpiod10_reg = reinterpret_cast<volatile uint32_t*> (IO_MUX_BASE_ADDRESS+IO_MUX_GPIOn_REG(D10));
    *io_mux_gpiod10_reg = (*io_mux_gpiod10_reg & ~(0b111U << 12)) | IO_MUX_MCU_SEL;


    //setup SPI2 clock to use PLL_F80M_CLK
    //volatile uint32_t* system_perip_clk_en0_reg = reinterpret_cast<volatile uint32_t*> (SYSTEM_REGISTERS_BASE_ADDRESS+SYSTEM_PERIP_CLK_EN0_REG);
    //*system_perip_clk_en0_reg |= SYSTEM_SPI2_CLK_EN;
    //volatile uint32_t* system_perip_rst_en0_reg = reinterpret_cast<volatile uint32_t*> (SYSTEM_REGISTERS_BASE_ADDRESS+SYSTEM_PERIP_RST_EN0_REG);
    //*system_perip_rst_en0_reg |= SYSTEM_SPI2_CLK_RST;
    //*system_perip_rst_en0_reg &= ~SYSTEM_SPI2_CLK_RST;
    volatile uint32_t* pcr_spi2_conf_reg = reinterpret_cast<volatile uint32_t*> (PCR_BASE_ADDRESS+PCR_SPI2_CONF_REG);
    *pcr_spi2_conf_reg |= PCR_SPI2_CLK_EN;
    volatile uint32_t* pcr_spi2_clkm_conf_reg = reinterpret_cast<volatile uint32_t*> (PCR_BASE_ADDRESS+PCR_SPI2_CLKM_CONF_REG);
    *pcr_spi2_clkm_conf_reg = (*pcr_spi2_clkm_conf_reg & ~(0b11 << PCR_SPI2_CLKM_SEL)) | (1U << PCR_SPI2_CLKM_SEL);
    *pcr_spi2_clkm_conf_reg |= PCR_SPI2_CLKM_EN;
    *pcr_spi2_conf_reg |= PCR_SPI2_RST_EN;
    *pcr_spi2_conf_reg &= ~PCR_SPI2_RST_EN;

    volatile uint32_t* spi_clk_gate_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_CLK_GATE_REG);
    *spi_clk_gate_reg |= SPI_CLK_EN;// | SPI_MST_CLK_ACTIVATE | SPI_MST_CLK_SEL; Reserved bits in C6



    //Set clock frequency
    volatile uint32_t* spi_din_mode_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_DIN_MODE_REG);
    *spi_din_mode_reg &= ~SPI_TIMING_HCLK_ACTIVE; //Do not use high frequency clock
    // f_SPI_CLK = f_clk_spi_mst / ((SPI_CLKCNT + 1)(SPI_CLKDIV_PRE + 1))
    volatile uint32_t* spi_clock_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_CLOCK_REG);
    *spi_clock_reg = (*spi_clock_reg & ~(0b111111U << SPI_CLKCNT_L)) | 39U << SPI_CLKCNT_L; // this field must be equal to SPI_CLKCNT_N
    *spi_clock_reg = (*spi_clock_reg & ~(0b111111U << SPI_CLKCNT_H)) | (uint8_t)((39+1)/2-1) << SPI_CLKCNT_H; // This field must be floor((SPI_CLKCNT_N+1)/2-1)
    *spi_clock_reg = (*spi_clock_reg & ~(0b111111U << SPI_CLKCNT_N)) | 39U << SPI_CLKCNT_N; // This is the actual divider value
    *spi_clock_reg = (*spi_clock_reg & ~(0b1111U   << SPI_CLKDIV_PRE)) | 1U << SPI_CLKDIV_PRE; //The predivider
    *spi_clock_reg &= ~SPI_CLK_EQU_SYSCLK; // set SPI_CLK to be divided.
    

    //Set full duplex and to master
    volatile uint32_t* spi_user_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_USER_REG);
    *spi_user_reg |= SPI_DOUTDIN;
    volatile uint32_t* spi_slave_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_SLAVE_REG);
    *spi_slave_reg &= ~SPI_SLAVE_MODE;

    //GC9A01A reads data on rising edge, and reads D/C on the first rising edge, so mode should be 0
    volatile uint32_t* spi_misc_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_MISC_REG);
    *spi_misc_reg &= ~SPI_CK_IDLE_EDGE;
    *spi_user_reg &= ~SPI_CK_OUT_EDGE;
    //Enable cs0 and disable others for now
    *spi_misc_reg &= ~SPI_CS0_DIS;
    *spi_misc_reg |= SPI_CS1_DIS;
    *spi_misc_reg |= SPI_CS2_DIS;
    *spi_misc_reg |= SPI_CS3_DIS;
    *spi_misc_reg |= SPI_CS4_DIS;
    *spi_misc_reg |= SPI_CS5_DIS;



    //Set to MSB first
    volatile uint32_t* spi_ctrl_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_CTRL_REG);
    *spi_ctrl_reg = (*spi_ctrl_reg & ~(0b11U << SPI_RD_BIT_ORDER)); //clear bit order bits, such that it is msb first
    *spi_ctrl_reg = (*spi_ctrl_reg & ~(0b11U << SPI_WR_BIT_ORDER));

    //Enable Dout and disable other modes
    *spi_user_reg |= SPI_USR_MOSI;
    *spi_user_reg &= ~SPI_USR_MISO;
    *spi_user_reg &= ~SPI_USR_DUMMY;
    *spi_user_reg &= ~SPI_USR_ADDR;
    *spi_user_reg &= ~SPI_USR_COMMAND;

    //Setup CS Setup and CS Hold time to off, as with 1 MHz, 1 period is 500ns, which is well above any requirement of GC9A01A
    *spi_user_reg &= ~SPI_CS_SETUP;
    *spi_user_reg &= ~SPI_CS_HOLD;

}

void spi2_write_byte(uint8_t data){
    spi2_wait_for_ready();

    volatile uint32_t* spi_w0_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_W0_REG);
    *spi_w0_reg = data;

    volatile uint32_t* spi_ms_dlen_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_MS_DLEN_REG);
    *spi_ms_dlen_reg = (*spi_ms_dlen_reg & ~(0b111111111111111111U)) | 7U; //GC9A01A recieves 8 bit data.

    //I am not sure if this should rather be done after data preperation, and then every time data is transferred
    volatile uint32_t* spi_dma_conf_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_DMA_CONF_REG);
    *spi_dma_conf_reg |= SPI_RX_AFIFO_RST;
    *spi_dma_conf_reg &= ~SPI_RX_AFIFO_RST;
    *spi_dma_conf_reg |= SPI_BUF_AFIFO_RST;
    *spi_dma_conf_reg &= ~SPI_BUF_AFIFO_RST;
    *spi_dma_conf_reg |= SPI_DMA_AFIFO_RST;
    *spi_dma_conf_reg &= ~SPI_DMA_AFIFO_RST;

    volatile uint32_t* spi_cmd_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_CMD_REG);
    *spi_cmd_reg |= SPI_UPDATE;

    while (*spi_cmd_reg & SPI_UPDATE);

    *spi_cmd_reg |= SPI_USR;
}
void spi2_write_x_bytes(uint8_t* data, uint32_t length){
    if (length == 0 || length > 64) {
        return;
    }
    spi2_wait_for_ready();

    volatile uint32_t* spi_ms_dlen_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_MS_DLEN_REG);
    *spi_ms_dlen_reg = (*spi_ms_dlen_reg & ~(0b111111111111111111U)) | (length*8U-1U); //GC9A01A recieves length in bytes bit data.

    volatile uint32_t* spi_w0_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_W0_REG);
    for(uint32_t i = 0; i < (length+3)/4; i++){
        spi_w0_reg[i] = 0;
        for(uint32_t j = 0; j < 4; j++){
            if(i*4+j < length){
                spi_w0_reg[i] |= (uint32_t)data[i*4+j] << (8*j);
            }
        }
    }

    //I am not sure if this should rather be done after data preperation, and then every time data is transferred
    volatile uint32_t* spi_dma_conf_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_DMA_CONF_REG);
    *spi_dma_conf_reg |= SPI_RX_AFIFO_RST;
    *spi_dma_conf_reg &= ~SPI_RX_AFIFO_RST;
    *spi_dma_conf_reg |= SPI_BUF_AFIFO_RST;
    *spi_dma_conf_reg &= ~SPI_BUF_AFIFO_RST;
    *spi_dma_conf_reg |= SPI_DMA_AFIFO_RST;
    *spi_dma_conf_reg &= ~SPI_DMA_AFIFO_RST;
    
    volatile uint32_t* spi_cmd_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_CMD_REG);
    *spi_cmd_reg |= SPI_UPDATE;

    while (*spi_cmd_reg & SPI_UPDATE);

    *spi_cmd_reg |= SPI_USR;
}


void spi2_wait_for_ready(){
    volatile uint32_t* spi_cmd_reg = reinterpret_cast<volatile uint32_t*> (SPI_2_BASE_ADDRESS+SPI_CMD_REG);
    while(*spi_cmd_reg & SPI_USR);
}

void setup_spi(uint32_t cmd, uint32_t addr, uint32_t dummy, uint32_t din){

}