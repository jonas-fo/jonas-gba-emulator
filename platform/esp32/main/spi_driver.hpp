//TODO: This does not currently work. Update to make it look like the c6 header file.
#include <stdint.h>

#define SPI_2_BASE_ADDRESS 0x60024000
#define SPI_3_BASE_ADDRESS 0x60025000

#define SPI_CTRL_REG 0x0008
#define SPI_RD_BIT_ORDER 23
#define SPI_WR_BIT_ORDER 25
#define SPI_CLOCK_REG 0x000C
#define SPI_CLKCNT_L 0
#define SPI_CLKCNT_H 6
#define SPI_CLKCNT_N 12
#define SPI_CLKDIV_PRE 18
#define SPI_CLK_EQU_SYSCLK (1U << 31)
#define SPI_CLK_GATE_REG 0x00E8
#define SPI_CMD_REG 0x0000
#define SPI_UPDATE (1U << 23)
#define SPI_USR (1U << 24)
#define SPI_CLK_EN (1U << 0)
#define SPI_MST_CLK_ACTIVATE (1U << 1)
#define SPI_MST_CLK_SEL (1U << 2)
#define SPI_DIN_MODE_REG 0x0024
#define SPI_TIMING_HCLK_ACTIVE (1U << 16)
#define SPI_USER_REG 0x0010
#define SPI_DOUTDIN (1U << 0)
#define SPI_CS_HOLD (1U << 6)
#define SPI_CS_SETUP (1U << 7)
#define SPI_CK_OUT_EDGE (1U << 9)
#define SPI_USR_MOSI (1U << 27)
#define SPI_USR_MISO (1U << 28)
#define SPI_USR_DUMMY (1U << 29)
#define SPI_USR_ADDR (1U << 30)
#define SPI_USR_COMMAND (1U << 31)
#define SPI_USER2_REG 0x0018
#define SPI_USR_COMMAND_VALUE 0
#define SPI_SLAVE_REG 0x00E0
#define SPI_SLAVE_MODE (1U << 26)
#define SPI_MISC_REG 0x0020 // This register is different depending on if its spi2 or spi3
#define SPI_CS0_DIS (1U << 0)
#define SPI_CS1_DIS (1U << 1)
#define SPI_CS2_DIS (1U << 2)
#define SPI_CS3_DIS (1U << 3)
#define SPI_CS4_DIS (1U << 4)
#define SPI_CS5_DIS (1U << 5)
#define SPI_CK_IDLE_EDGE (1U << 29)
#define SPI_MS_DLEN_REG 0x001C
#define SPI_DMA_CONF_REG 0x0030
#define SPI_RX_AFIFO_RST (1U << 29)
#define SPI_BUF_AFIFO_RST (1U << 30)
#define SPI_DMA_AFIFO_RST (1U << 31)
#define SPI_W0_REG 0x0098



#define SYSTEM_REGISTERS_BASE_ADDRESS 0x600C0000
#define SYSTEM_PERIP_CLK_EN0_REG 0x0018
#define SYSTEM_SPI2_CLK_EN (1U << 6)
#define SYSTEM_SPI3_CLK_EN (1U << 16)
#define SYSTEM_PERIP_RST_EN0_REG 0x0020
#define SYSTEM_SPI2_CLK_RST (1U << 6)
#define SYSTEM_SPI3_CLK_RST (1U << 16)

#define GPIO_BASE_ADDRESS 0x60004000
#define GPIO_ENABLE_REG 0x0020
#define GPIO_ENABLE_W1TS_REG 0x0024
#define GPIO_ENABLE_W1TC_REG 0x0028
#define GPIO_FUNC2_OUT_SEL_CFG_REG (0x0554+0x4*0x2)
#define GPIO_FUNC4_OUT_SEL_CFG_REG (0x0554+0x4*0x4)
#define GPIO_FUNC7_OUT_SEL_CFG_REG (0x0554+0x4*0x7)
#define GPIO_SIGy_IN_SEL (1U << 7)
#define GPIO_FUNCx_OUT_INV_SEL (1U << 9)
#define GPIO_FUNCx_OEN_SEL (1U << 10)
#define GPIO_FUNCx_OEN_INV_SEL (1U << 11)
#define GPIO_FUNC9_OUT_SEL_CFG_REG (0x0554+0x4*0x9)
#define GPIO_2 (1U << 2)
#define GPIO_4 (1U << 4)
#define GPIO_7 (1U << 7)
#define GPIO_8 (1U << 8)
#define GPIO_9 (1U << 9)
#define FSPICLK 101
#define FSPIQ 102
#define FSPID 103
#define FSPICS0 110
#define GPIO_FUNCfspiq_IN_SEL_CFG_REG (0x0154+0x4*FSPIQ)
#define GPIO_OUT_W1TS_REG 0x0008
#define GPIO_OUT_W1TC_REG 0x000C


#define IO_MUX_BASE_ADDRESS 0x60009000
#define IO_MUX_GPIO2_REG (0x0004+4*2)
#define IO_MUX_GPIO4_REG (0x0004+4*4)
#define IO_MUX_GPIO7_REG (0x0004+4*7)
#define IO_MUX_GPIO8_REG (0x0004+4*8)
#define IO_MUX_GPIO9_REG (0x0004+4*9)
#define IO_MUX_MCU_SEL (1U << 12)
#define IO_MUX_MCU_IE (1U << 9)


void spi2_init();
void spi2_write_byte(uint8_t data);
void set_dc_pin(bool state);

void setup_spi(uint32_t cmd, uint32_t addr, uint32_t dummy, uint32_t din);