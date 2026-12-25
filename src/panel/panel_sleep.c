#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "panel_internal.h"

void	panel_sleep(void)
{
	t_panel	*p;

	p = panel_state();
	esp_lcd_panel_disp_on_off(p->lcd, false);
	esp_lcd_panel_io_tx_param(p->io, ST7789_SLPIN, NULL, 0);
	p->asleep = true;
	ledc_stop(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
	p->bl_lit = false;
	gpio_set_direction(PIN_BL, GPIO_MODE_OUTPUT);
	gpio_set_level(PIN_BL, 0);
	gpio_hold_en(PIN_BL);
	gpio_deep_sleep_hold_en();
}

void	panel_backlight_hold_off(void)
{
	panel_backlight_pin_off();
	gpio_hold_en(PIN_BL);
	gpio_deep_sleep_hold_en();
}

void	panel_wake(void)
{
	panel_setup();
	panel_state()->asleep = false;
}
