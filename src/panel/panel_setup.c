#include "esp_lcd_panel_ops.h"
#include "esp_err.h"
#include "panel_internal.h"

t_panel	*panel_state(void)
{
	static t_panel	panel = {.restore_duty = -1, .usb = -1, .usb_seen = -1};

	return (&panel);
}

uint16_t	panel_rgb(int r, int g, int b)
{
	uint16_t	c;

	c = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
	return ((uint16_t)((c >> 8) | (c << 8)));
}

static void	panel_rotate(esp_lcd_panel_handle_t lcd)
{
	switch (PANEL_ROTATION)
	{
		case 90:
		{
			esp_lcd_panel_swap_xy(lcd, true);
			esp_lcd_panel_mirror(lcd, true, false);
			break ;
		}
		case 180:
		{
			esp_lcd_panel_mirror(lcd, true, true);
			esp_lcd_panel_set_gap(lcd, 0, 80);
			break ;
		}
		case 270:
		{
			esp_lcd_panel_swap_xy(lcd, true);
			esp_lcd_panel_mirror(lcd, false, true);
			esp_lcd_panel_set_gap(lcd, 80, 0);
			break ;
		}
	}
}

void	panel_regs(void)
{
	esp_lcd_panel_handle_t	lcd;

	lcd = panel_state()->lcd;
	ESP_ERROR_CHECK(esp_lcd_panel_invert_color(lcd, true));
	panel_rotate(lcd);
	ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(lcd, true));
}

void	panel_setup(void)
{
	esp_lcd_panel_handle_t	lcd;

	lcd = panel_state()->lcd;
	ESP_ERROR_CHECK(esp_lcd_panel_reset(lcd));
	ESP_ERROR_CHECK(esp_lcd_panel_init(lcd));
	panel_regs();
}
