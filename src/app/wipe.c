#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "badge.h"

static void	wipe_badge(void)
{
	uint16_t	*buf;

	store_erase();
	printf("wiped - rebooting as a fresh badge\n");
	buf = panel_fb(0);
	memset(buf, 0, FB_BYTES);
	ui_centered(buf, 46, "RESET", (t_ink){2, UI_GOLD});
	ui_centered(buf, 73, "AS NEW", (t_ink){1, UI_GREY});
	panel_blit(buf);
	vTaskDelay(pdMS_TO_TICKS(1200));
	esp_restart();
}

static void	wipe_draw_countdown(int seconds_left)
{
	char		digits[12];
	uint16_t	*buf;

	snprintf(digits, sizeof(digits), "%d", seconds_left);
	buf = panel_fb(0);
	memset(buf, 0, FB_BYTES);
	ui_centered(buf, 8, "WIPE", (t_ink){2, UI_RED});
	ui_centered(buf, 26, "BADGE?", (t_ink){2, UI_RED});
	ui_centered(buf, 52, digits, (t_ink){4, UI_GOLD});
	ui_centered(buf, 94, "LET GO", (t_ink){1, UI_PAPER});
	ui_centered(buf, 106, "TO CANCEL", (t_ink){1, UI_PAPER});
	panel_blit(buf);
}

void	wipe_hold(void)
{
	int64_t	start;
	int		left;
	int		shown;

	start = esp_timer_get_time();
	shown = -1;
	(void)panel_button_event();
	while (panel_inside_button_down())
	{
		left = WIPE_HOLD_S - (int)((esp_timer_get_time() - start) / 1000000);
		if (left <= 0)
			wipe_badge();
		if (left != shown)
			wipe_draw_countdown(left);
		shown = left;
		vTaskDelay(pdMS_TO_TICKS(20));
		(void)panel_button_event();
	}
	vTaskDelay(pdMS_TO_TICKS(50));
	(void)panel_button_event();
	printf("wipe cancelled\n");
}
