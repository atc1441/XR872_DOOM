#include <stdio.h>
#include <string.h>
#include "lcd_st7789.h"
#include "kernel/os/os.h"
#include "driver/chip/hal_clock.h"

#define iprintf(fmt, arg...)	printf("[st7789] [inf] "fmt, ##arg)
#define eprintf(fmt, arg...)	printf("[st7789] [err] "fmt, ##arg)

#define LITTLE_ENDIAN_32(_VAL_) (((_VAL_ & 0x000000ff) << 24 ) | ((_VAL_ & 0x0000ff00) << 8) | ((_VAL_ & 0x00ff0000) >> 8) | ((_VAL_ & 0xff000000 ) >> 24))
#define LITTLE_ENDIAN_16(_VAL_) (((_VAL_ & 0x00ff) << 8 ) | ((_VAL_ & 0xff00) >> 8))

#define RESET_ENABLE()			HAL_GPIO_WritePin(lcd_para.rst.port, lcd_para.rst.pin, GPIO_PIN_LOW)
#define RESET_DISABLE()			HAL_GPIO_WritePin(lcd_para.rst.port, lcd_para.rst.pin, GPIO_PIN_HIGH)
		
#define BRIGHTNESS_ENABLE()		HAL_GPIO_WritePin(lcd_para.blk.port, lcd_para.blk.pin, GPIO_PIN_HIGH)
#define BRIGHTNESS_DISABLE()	HAL_GPIO_WritePin(lcd_para.blk.port, lcd_para.blk.pin, GPIO_PIN_LOW)

#define ENTER_COMMAND_MODE()	HAL_GPIO_WritePin(lcd_para.cmd.port, lcd_para.cmd.pin, GPIO_PIN_LOW)
#define ENTER_DATA_MODE()		HAL_GPIO_WritePin(lcd_para.cmd.port, lcd_para.cmd.pin, GPIO_PIN_HIGH)

static lcd_para_t lcd_para;

static int spi_transmit_command(void *command, unsigned int length)
{
	ENTER_COMMAND_MODE();
	HAL_SPI_CS(lcd_para.spi.port, 1);
	if (HAL_SPI_Transmit(lcd_para.spi.port, command, length) != HAL_OK) {
		HAL_SPI_CS(lcd_para.spi.port, 0);
		return -1;
	}
	HAL_SPI_CS(lcd_para.spi.port, 0);
	
	return 0;
}

static int spi_transmit_data(void *data, unsigned int length)
{
	ENTER_DATA_MODE();
	HAL_SPI_CS(lcd_para.spi.port, 1);
	if (HAL_SPI_Transmit(lcd_para.spi.port, data, length) != HAL_OK) {
		HAL_SPI_CS(lcd_para.spi.port, 0);
		return -1;
	}
	HAL_SPI_CS(lcd_para.spi.port, 0);
	
	return 0;
}

static int spi_transmit_reg(unsigned char reg)
{
	return spi_transmit_command(&reg, sizeof(unsigned char));
}

static int spi_transmit_val(unsigned char val)
{
	return spi_transmit_data(&val, sizeof(unsigned char));
}

static int lcd_set_window(unsigned short x1, unsigned short y1, unsigned short x2, unsigned short y2)
{
	unsigned int x = 0;
	unsigned int y = 0;
	
	x = x1 << 16 | x2;
	y = y1 << 16 | y2;

	x = LITTLE_ENDIAN_32(x);
	y = LITTLE_ENDIAN_32(y);
	
	spi_transmit_reg(0x2a);
	spi_transmit_data(&x, sizeof(unsigned int));
	spi_transmit_reg(0x2b);
	spi_transmit_data(&y, sizeof(unsigned int));
	spi_transmit_reg(0x2c);

	return 0;
}

static int lcd_get_info(lcd_info_t *info)
{
	info->name = "ST7789";
	info->hor = 240;
	info->ver = 320;
	
	return 0;
}

static int lcd_brush(void *pdata, unsigned int size)
{
	return spi_transmit_data(pdata, size);
}

static int gpio_init()
{
	GPIO_InitParam param;
	param.driving = GPIO_DRIVING_LEVEL_1;
	param.mode = GPIOx_Pn_F1_OUTPUT;
	param.pull = GPIO_PULL_NONE;
	
	HAL_GPIO_Init(lcd_para.blk.port, lcd_para.blk.pin, &param);
	HAL_GPIO_WritePin(lcd_para.blk.port, lcd_para.blk.pin, GPIO_PIN_LOW);
	
	HAL_GPIO_Init(lcd_para.rst.port, lcd_para.rst.pin, &param);
	HAL_GPIO_WritePin(lcd_para.rst.port, lcd_para.rst.pin, GPIO_PIN_LOW);
	
	HAL_GPIO_Init(lcd_para.cmd.port, lcd_para.cmd.pin, &param);
	HAL_GPIO_WritePin(lcd_para.cmd.port, lcd_para.cmd.pin, GPIO_PIN_LOW);
	
	return 0;
}

static int gpio_deinit()
{
	HAL_GPIO_WritePin(lcd_para.blk.port, lcd_para.blk.pin, GPIO_PIN_LOW);
	HAL_GPIO_WritePin(lcd_para.cmd.port, lcd_para.cmd.pin, GPIO_PIN_LOW);
	HAL_GPIO_WritePin(lcd_para.rst.port, lcd_para.rst.pin, GPIO_PIN_LOW);
	
	HAL_GPIO_DeInit(lcd_para.blk.port, lcd_para.blk.pin);
	HAL_GPIO_DeInit(lcd_para.rst.port, lcd_para.rst.pin);
	HAL_GPIO_DeInit(lcd_para.cmd.port, lcd_para.cmd.pin);
	return 0;
}

static int spi_init()
{
	SPI_Global_Config spi_param;
	spi_param.cs_level = 0;
	spi_param.mclk = HAL_GetCPUClock();
	if(HAL_SPI_Init(lcd_para.spi.port, &spi_param) != HAL_OK){
		return -1;
	}
	
	SPI_Config spi_Config;
	spi_Config.firstBit = SPI_TCTRL_FBS_MSB;
	spi_Config.mode = SPI_CTRL_MODE_MASTER;
	spi_Config.opMode = SPI_OPERATION_MODE_DMA;
	spi_Config.sclk = HAL_GetCPUClock()/4;
	spi_Config.sclkMode = SPI_SCLK_Mode0;
	if (HAL_SPI_Open(lcd_para.spi.port, lcd_para.spi.ssel, &spi_Config, 1000) != HAL_OK) {
		return -1;
	}
	
	HAL_SPI_Config(lcd_para.spi.port, SPI_ATTRIBUTION_IO_MODE, SPI_IO_MODE_NORMAL);
	HAL_SPI_CS(lcd_para.spi.port, 0);
	
	return 0;
}

static int spi_deinit()
{
	HAL_SPI_CS(lcd_para.spi.port, 0);
	HAL_SPI_Close(lcd_para.spi.port);
	HAL_SPI_Deinit(lcd_para.spi.port);
	
	return 0;
}

static int st7789_init()
{
	BRIGHTNESS_ENABLE();
	OS_MSleep(100);
	
	RESET_ENABLE();
	OS_MSleep(100);
	RESET_DISABLE();
	OS_MSleep(100);
	
	spi_transmit_reg(0x11); 
	OS_MSleep(120);          
	
	spi_transmit_reg(0x36);
	spi_transmit_val(0b00001000);
	
	spi_transmit_reg(0x3A);			
	spi_transmit_val(0x05);

	spi_transmit_reg(0xB2);			
	spi_transmit_val(0x0C);
	spi_transmit_val(0x0C); 
	spi_transmit_val(0x00); 
	spi_transmit_val(0x33); 
	spi_transmit_val(0x33); 			

	spi_transmit_reg(0xB7);			
	spi_transmit_val(0x35);

	spi_transmit_reg(0xBB);			
	spi_transmit_val(0x32); //Vcom=1.35V
					
	spi_transmit_reg(0xC2);
	spi_transmit_val(0x01);

	spi_transmit_reg(0xC3);			
	spi_transmit_val(0x15); //GVDD=4.8V
				
	spi_transmit_reg(0xC4);			
	spi_transmit_val(0x20); //VDV, 0x20:0v

	spi_transmit_reg(0xC6);			
	spi_transmit_val(0x0F); //0x0F:60Hz        	

	spi_transmit_reg(0xD0);			
	spi_transmit_val(0xA4);
	spi_transmit_val(0xA1); 

	spi_transmit_reg(0xE0);
	spi_transmit_val(0xD0);   
	spi_transmit_val(0x08);   
	spi_transmit_val(0x0E);   
	spi_transmit_val(0x09);   
	spi_transmit_val(0x09);   
	spi_transmit_val(0x05);   
	spi_transmit_val(0x31);   
	spi_transmit_val(0x33);   
	spi_transmit_val(0x48);   
	spi_transmit_val(0x17);   
	spi_transmit_val(0x14);   
	spi_transmit_val(0x15);   
	spi_transmit_val(0x31);   
	spi_transmit_val(0x34);   

	spi_transmit_reg(0xE1);     
	spi_transmit_val(0xD0);   
	spi_transmit_val(0x08);   
	spi_transmit_val(0x0E);   
	spi_transmit_val(0x09);   
	spi_transmit_val(0x09);   
	spi_transmit_val(0x15);   
	spi_transmit_val(0x31);   
	spi_transmit_val(0x33);   
	spi_transmit_val(0x48);   
	spi_transmit_val(0x17);   
	spi_transmit_val(0x14);   
	spi_transmit_val(0x15);   
	spi_transmit_val(0x31);   
	spi_transmit_val(0x34);
	spi_transmit_reg(0x20); 

	spi_transmit_reg(0x29);
	
	return 0;
}

static int lcd_init(lcd_para_t *para)
{
	memcpy(&lcd_para, para, sizeof(lcd_para_t));
	
	if(spi_init()){
		eprintf("spi interface failed...");
		return -1;
	}
	
	if(gpio_init()){
		eprintf("gpio interface failed...");
		return -1;
	}
	
	st7789_init();
	return 0;
}

static int lcd_release()
{
	spi_deinit();
	gpio_deinit();
	return 0;
}

int register_operations_st7789(lcd_device_t *device)
{
	memset(device, 0, sizeof(lcd_device_t));
	device->init 			= lcd_init;
	device->set_window		= lcd_set_window;
	device->brush			= lcd_brush;
	device->release 		= lcd_release;
	return 0;
}
