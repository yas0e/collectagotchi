#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "battery.h"
#include "badge.h"

static void	box_draw(bool lit)
{
	uint16_t	*buf;

	buf = panel_fb(0);
	memset(buf, 0, FB_BYTES);
	ui_centered(buf, 8, "COLLECT", (t_ink){2, UI_PINK});
	ui_centered(buf, 26, "-A-", (t_ink){1, UI_PINK});
	ui_centered(buf, 36, "GOTCHI", (t_ink){2, UI_PINK});
	ui_centered(buf, 66, "PRESS", (t_ink){2, UI_PAPER});
	if (lit)
		ui_centered(buf, 84, "LEFT", (t_ink){2, UI_GOLD});
	ui_centered(buf, 106, "TO START", (t_ink){1, UI_GREY});
	panel_blit(buf);
}

static bool	box_wait_for_left(void)
{
	t_btn_event	ev;
	int64_t		now;
	int64_t		start;
	bool		lit;

	start = esp_timer_get_time();
	now = start;
	lit = true;
	while (now - start < BOX_AWAKE_US)
	{
		ev = panel_button_event();
		if (ev == BTN_LEFT || ev == BTN_LEFT_LONG)
			return (true);
		if (lit != ((now - start) / BOX_BLINK_US % 2 == 0))
		{
			lit = !lit;
			box_draw(lit);
		}
		vTaskDelay(pdMS_TO_TICKS(20));
		now = esp_timer_get_time();
	}
	return (false);
}

void	box_gate(void)
{
	printf("boxed - start screen\n");
	box_draw(true);
	panel_backlight_fade_in();
	if (box_wait_for_left())
		return ;
	panel_sleep();
	battery_box_sleep();
}
