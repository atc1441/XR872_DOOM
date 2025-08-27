
#include "common/framework/platform_init.h"
#include "common/framework/sys_ctrl/sys_ctrl.h"
#include "common/framework/net_ctrl.h"
#include "kernel/os/os.h"
#include "lcd_st7789.h"
#include "lcd_device.h"
#include "doom1.h"
#include "doom/doomdef.h"
#include "doom/d_main.h"
#include "doom/m_fixed.h"
#include "doom/i_system.h"
#include "doom/i_video.h"
#include "doom/z_zone.h"
#include "doom/lprintf.h"
#include "doom/m_random.h"
#include "doom/doomstat.h"
#include "doom/g_game.h"
#include "doom/m_misc.h"
#include "doom/i_sound.h"
#include "doom/i_main.h"
#include "doom/lprintf.h"
#include "doom/global_data.h"
#include "doom/input.h"

#include "common/apps/buttons/buttons.h"
#include "common/apps/buttons/buttons_low_level.h"
#include "driver/chip/hal_wdg.h"


static button_handle *short_button_left;
static button_handle *short_button_right;
static button_handle *short_button_ok;
static button_handle *short_button_up;
static button_handle *short_button_down;

uint8_t buttons_pressed_left = 0;
uint8_t buttons_pressed_right = 0;
uint8_t buttons_pressed_ok = 0;
uint8_t buttons_pressed_up = 0;
uint8_t buttons_pressed_down = 0;

static void short_button_left_cb(BUTTON_STATE sta, void *arg)
{
	if (sta == RELEASE)
		{
		buttons_pressed_left = 1;
	}
}
static void short_button_right_cb(BUTTON_STATE sta, void *arg)
{
	if (sta == RELEASE)
		{
		buttons_pressed_right = 1;
	}
}
static void short_button_ok_cb(BUTTON_STATE sta, void *arg)
{
	if (sta == RELEASE)
		{
		buttons_pressed_ok = 1;
	}
}
static void short_button_up_cb(BUTTON_STATE sta, void *arg)
{
	if (sta == RELEASE)
		{
		buttons_pressed_up = 1;
	}
}
static void short_button_down_cb(BUTTON_STATE sta, void *arg)
{
	if (sta == RELEASE)
		{
		buttons_pressed_down = 1;
	}
}

uint8_t was_pressed_left = 0;
uint8_t was_pressed_right = 0;
uint8_t was_pressed_ok = 0;
uint8_t was_pressed_up = 0;
uint8_t was_pressed_down = 0;

uint8_t old_state_start = -1;
void I_ProcessKeyEvents()
{
	event_t ev;

	uint8_t current_start = HAL_GPIO_ReadPin(GPIO_PORT_A, GPIO_PIN_7);
	if(current_start != old_state_start){
		old_state_start = current_start;
        	ev.data1 = KEYD_START;
        	ev.type = current_start?ev_keyup:ev_keydown;
        	D_PostEvent(&ev);
	}




	if (buttons_pressed_left) {
        ev.data1 = KEYD_LEFT;
        ev.type = ev_keydown;
        D_PostEvent(&ev);
        was_pressed_left = 10;
        buttons_pressed_left = 0;
    } else if (was_pressed_left > 0) {
        was_pressed_left--;
        if (was_pressed_left == 0) {
            ev.data1 = KEYD_LEFT;
            ev.type = ev_keyup;
            D_PostEvent(&ev);
        }
    }

    if (buttons_pressed_right) {
        ev.data1 = KEYD_RIGHT;
        ev.type = ev_keydown;
        D_PostEvent(&ev);
        was_pressed_right = 10;
        buttons_pressed_right = 0;
    } else if (was_pressed_right > 0) {
        was_pressed_right--;
        if (was_pressed_right == 0) {
            ev.data1 = KEYD_RIGHT;
            ev.type = ev_keyup;
            D_PostEvent(&ev);
        }
    }

    if (buttons_pressed_ok) {
        ev.data1 = KEYD_A;
        ev.type = ev_keydown;
        D_PostEvent(&ev);
        was_pressed_ok = 10;
        buttons_pressed_ok = 0;
    } else if (was_pressed_ok > 0) {
        was_pressed_ok--;
        if (was_pressed_ok == 0) {
            ev.data1 = KEYD_A;
            ev.type = ev_keyup;
            D_PostEvent(&ev);
        }
    }

    if (buttons_pressed_up) {
        ev.data1 = KEYD_UP;
        ev.type = ev_keydown;
        D_PostEvent(&ev);
        was_pressed_up = 10;
        buttons_pressed_up = 0;
    } else if (was_pressed_up > 0) {
        was_pressed_up--;
        if (was_pressed_up == 0) {
            ev.data1 = KEYD_UP;
            ev.type = ev_keyup;
            D_PostEvent(&ev);
        }
    }

    if (buttons_pressed_down) {
        ev.data1 = KEYD_DOWN;
        ev.type = ev_keydown;
        D_PostEvent(&ev);
        was_pressed_down = 10;
        buttons_pressed_down = 0;
    } else if (was_pressed_down > 0) {
        was_pressed_down--;
        if (was_pressed_down == 0) {
            ev.data1 = KEYD_DOWN;
            ev.type = ev_keyup;
            D_PostEvent(&ev);
        }
    }
}

int example_buttons_create(void)
{
	int ret;
	button_impl_t impl = {buttons_low_level_init,buttons_low_level_get_state,buttons_low_level_wait_semaphore,buttons_low_level_release_semaphore,buttons_low_level_deinit};
	buttons_set_thread_priority(4);
	buttons_set_thread_stack_size(1024);
	ret = buttons_init(&impl);


	short_button_left = create_short_button(KEY1);
	short_button_right = create_short_button(KEY2);
	short_button_ok = create_short_button(KEY3);
	short_button_up = create_short_button(KEY4);
	short_button_down = create_short_button(KEY5);


	short_button_left->cb = short_button_left_cb;
	short_button_right->cb = short_button_right_cb;
	short_button_ok->cb = short_button_ok_cb;
	short_button_up->cb = short_button_up_cb;
	short_button_down->cb = short_button_down_cb;




	short_button_left->start(short_button_left);
	short_button_right->start(short_button_right);
	short_button_ok->start(short_button_ok);
	short_button_up->start(short_button_up);
	short_button_down->start(short_button_down);



	return 0;
}

void I_Init(void)
{
}
const unsigned char *doom_iwad;
const unsigned int doom_iwad_len = 6000000;

/* lcd device config */
#define PRJCONF_DEVICE_LCD_SPI_PORT				SPI1
#define PRJCONF_DEVICE_LCD_BL_VCC_GPIO_PORT			GPIO_PORT_A	
#define PRJCONF_DEVICE_LCD_BL_VCC_GPIO_PIN			    GPIO_PIN_20
#define PRJCONF_DEVICE_LCD_BL_GND_GPIO_PORT			GPIO_PORT_A	
#define PRJCONF_DEVICE_LCD_BL_GND_GPIO_PIN			    GPIO_PIN_10

#define PRJCONF_DEVICE_LCD_RST_GPIO_PORT		    GPIO_PORT_A	
#define PRJCONF_DEVICE_LCD_RST_GPIO_PIN			GPIO_PIN_4

#define PRJCONF_DEVICE_LCD_MODE_GPIO_PORT		    GPIO_PORT_B
#define PRJCONF_DEVICE_LCD_MODE_GPIO_PIN		    GPIO_PIN_3

lcd_device_t lcd;
lcd_para_t lcd_para;

void lcd_brush_chunked(uint8_t *data, size_t len) {
    size_t transmitted_len = 0;
    while (transmitted_len < len) {
        size_t chunk_len = len - transmitted_len;
        if (chunk_len > DMA_DATA_MAX_LEN) {
            chunk_len = DMA_DATA_MAX_LEN;
        }
        lcd.brush(data + transmitted_len, chunk_len);
        transmitted_len += chunk_len;
    }
}

int WdgInitResetMode(void)
{
	HAL_Status status = HAL_ERROR;
	WDG_HwInitParam hwParam;
	WDG_InitParam param;

	hwParam.event = WDG_EVT_RESET;
	hwParam.timeout = WDG_TIMEOUT_2SEC;
	hwParam.resetCycle = 1;

	param.hw = hwParam;

	status = HAL_WDG_Init(&param);
	if (status != HAL_OK)
		printf("Wdg Init Error %d\n", status);
	else
		printf("WatchDog ResetMode Started.\n");

	return status;
}
uint8_t colorNow= 0;
int main(void)
{
	platform_init();
	WdgInitResetMode();

	GPIO_InitParam param1;
	param1.driving = GPIO_DRIVING_LEVEL_1;
	param1.mode = GPIOx_Pn_F0_INPUT;
	param1.pull = GPIO_PULL_UP;
	HAL_GPIO_Init(GPIO_PORT_A, GPIO_PIN_7, &param1);

	GPIO_InitParam param;
	param.driving = GPIO_DRIVING_LEVEL_1;
	param.mode = GPIOx_Pn_F1_OUTPUT;
	param.pull = GPIO_PULL_NONE;
	
	HAL_GPIO_Init(PRJCONF_DEVICE_LCD_BL_GND_GPIO_PORT, PRJCONF_DEVICE_LCD_BL_GND_GPIO_PIN, &param);
	HAL_GPIO_WritePin(PRJCONF_DEVICE_LCD_BL_GND_GPIO_PORT, PRJCONF_DEVICE_LCD_BL_GND_GPIO_PIN, GPIO_PIN_HIGH);

	memset(&lcd_para, 0, sizeof(lcd_para_t));
	lcd_para.spi.ssel 	= SPI_TCTRL_SS_SEL_SS0;
	lcd_para.spi.port	= PRJCONF_DEVICE_LCD_SPI_PORT;
	lcd_para.blk.port	= PRJCONF_DEVICE_LCD_BL_VCC_GPIO_PORT;
	lcd_para.blk.pin	= PRJCONF_DEVICE_LCD_BL_VCC_GPIO_PIN;
	lcd_para.rst.port	= PRJCONF_DEVICE_LCD_RST_GPIO_PORT;
	lcd_para.rst.pin	= PRJCONF_DEVICE_LCD_RST_GPIO_PIN;
	lcd_para.cmd.port	= PRJCONF_DEVICE_LCD_MODE_GPIO_PORT;
	lcd_para.cmd.pin	= PRJCONF_DEVICE_LCD_MODE_GPIO_PIN;
	register_operations_st7789(&lcd);
	
	lcd.init(&lcd_para);


	example_buttons_create();
	//lcd.set_window(0, 0, 239, 319);

	//memset(display_buffer,0x12,sizeof(display_buffer));

	//lcd_brush_chunked(display_buffer, sizeof(display_buffer));
	//for(int i=0;i<(320*240*2);i++)
	//	lcd.brush((void *)(0xff),1);

	doom_iwad = rawData;
	I_PreInitGraphics();
	Z_Init();
	InitGlobals();
	D_DoomMain();


	while (1) {
		HAL_WDG_Feed();
		lcd.set_window(0, 0, 239, 319);
		//memset(display_buffer,colorNow++,sizeof(display_buffer));
		//lcd_brush_chunked(display_buffer, sizeof(display_buffer));

		for(int i=0;i<(320*240*2);i++)
			lcd.brush((void *)(i&0xff),1);
		OS_MSleep(100);
	}

	return 0;
}






