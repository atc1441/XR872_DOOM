
#ifndef __LCD_DEVICE_H__
#define __LCD_DEVICE_H__

typedef struct{
	unsigned int ssel;
	unsigned int port;
}lcd_spi_t;

typedef struct{
	unsigned int port;
	unsigned int pin;
}lcd_gpio_t;

typedef struct{
	unsigned char   dir;
	lcd_spi_t		spi;
	lcd_gpio_t		rst;
	lcd_gpio_t		blk;
	lcd_gpio_t		cmd;
}lcd_para_t;

typedef struct{
	const char *name;
	unsigned int hor;
	unsigned int ver;
}lcd_info_t;

typedef struct{
	int (*init)(lcd_para_t *para);
	int (*release)();
	int (*set_rotation)(unsigned char angle);
	int (*set_window)(unsigned short x1, unsigned short x2, unsigned short y1, unsigned short y2);
	int (*brush)(void *pdata, unsigned int size);
}lcd_device_t;

#endif
