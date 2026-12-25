#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_attr.h"
#include "esp_timer.h"
#include "panel.h"
#include "draw_internal.h"

static uint32_t	*draw_magic(void)
{
	static RTC_NOINIT_ATTR uint32_t	magic;

	return (&magic);
}

void	draw_mode_request(void)
{
	*draw_magic() = DRAW_MAGIC;
	esp_restart();
}

bool	draw_mode_requested(void)
{
	bool	yes;

	yes = *draw_magic() == DRAW_MAGIC && esp_reset_reason() == ESP_RST_SW;
	*draw_magic() = 0;
	return (yes);
}

static bool	draw_should_leave(int64_t now)
{
	t_btn_event	ev;

	ev = panel_button_event();
	if (ev == BTN_RIGHT || ev == BTN_RIGHT_LONG)
		return (true);
	if (now - draw_session()->last_activity > IDLE_EXIT_US)
	{
		printf("draw: idle, leaving\n");
		return (true);
	}
	return (false);
}

void	draw_mode_run(const char *board_id)
{
	t_draw_screen	screen;
	char			ssid[16];
	char			password[9];
	int64_t			now;

	snprintf(ssid, sizeof(ssid), "CCC-%s", board_id);
	draw_make_password(password);
	draw_session()->last_activity = esp_timer_get_time();
	draw_start_network(ssid, password);
	printf("draw: hotspot \"%s\" password %s, http://192.168.4.1/\n",
		ssid, password);
	draw_log_heap();
	draw_screen_start(&screen, ssid, password);
	now = esp_timer_get_time();
	while (!draw_should_leave(now))
	{
		draw_screen_step(&screen, now);
		vTaskDelay(pdMS_TO_TICKS(10));
		now = esp_timer_get_time();
	}
	printf("draw: leaving draw mode\n");
	esp_restart();
}
