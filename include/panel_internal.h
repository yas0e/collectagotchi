#ifndef PANEL_INTERNAL_H
# define PANEL_INTERNAL_H

# include "freertos/FreeRTOS.h"
# include "freertos/semphr.h"
# include "esp_lcd_types.h"
# include "panel.h"

# define PIN_SCLK 4
# define PIN_MOSI 3
# define PIN_RST 2
# define PIN_DC 1
# define PIN_CS -1
# define PIN_BL 0

# define PIN_BTN_LEFT 6
# define PIN_BTN_RIGHT 5
# define PIN_BTN_BOOT 9
# define BUTTON_COUNT 3
# define DEBOUNCE_MS 30
# define BL_MAX 255
# define SPI_HZ 20000000
# define PANEL_ROTATION 90
# define STRIP_ROWS 16
# define STRIP_BYTES 7680
# define REFRESH_US 1000000
# define USB_POLL_US 250000
# define ST7789_SLPIN 0x10
# define ST7789_SLPOUT 0x11
# define ST7789_COLMOD 0x3A

typedef struct s_panel
{
	esp_lcd_panel_handle_t		lcd;
	esp_lcd_panel_io_handle_t	io;
	SemaphoreHandle_t			strip_free;
	uint16_t					*fb[2];
	uint16_t					*strip[2];
	int							strip_next;
	bool						bl_lit;
	bool						asleep;
	int							restore_duty;
	int64_t						next_refresh;
	int64_t						next_poll;
	int							usb;
	int							usb_seen;
}	t_panel;

typedef struct s_button
{
	int			pin;
	t_btn_event	tap;
	t_btn_event	lng;
}	t_button;

t_panel	*panel_state(void);
void	panel_setup(void);
void	panel_regs(void);
void	panel_check(void);
void	panel_backlight_pin_off(void);

#endif
