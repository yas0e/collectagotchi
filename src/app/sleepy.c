#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_sleep.h"
#include "esp_timer.h"
#include "battery.h"
#include "badge.h"

static void	sleepy_dim(uint16_t *buf)
{
	uint16_t	pixel;
	int			i;

	for (i = 0; i < FB_PIXELS; i++)
	{
		pixel = (uint16_t)((buf[i] >> 8) | (buf[i] << 8));
		pixel = (uint16_t)((((pixel >> 11) / 3) << 11)
				| ((((pixel >> 5) & 63) / 3) << 5) | ((pixel & 31) / 3));
		buf[i] = (uint16_t)((pixel >> 8) | (pixel << 8));
	}
}

static void	sleepy_draw(int slot, int frame, bool peek)
{
	uint16_t	*buf;

	buf = panel_fb(0);
	if (!slot_read(slot, frame, buf))
		memset(buf, 0, FB_BYTES);
	sleepy_dim(buf);
	if (peek)
	{
		ui_centered(buf, 10, "SLEEPY", (t_ink){2, UI_NIGHT});
		ui_centered(buf, 28, "MODE", (t_ink){2, UI_NIGHT});
	}
	else
		ui_centered(buf, 12, "Z Z Z", (t_ink){3, UI_NIGHT});
	ui_centered(buf, 92, "HOLD RIGHT", (t_ink){1, UI_PAPER});
	ui_centered(buf, 104, "TO UNLOCK", (t_ink){1, UI_PAPER});
	panel_blit(buf);
}

static bool	sleepy_wait(int64_t quiet_us)
{
	t_btn_event	ev;
	int64_t		until;

	until = esp_timer_get_time() + quiet_us;
	while (esp_timer_get_time() < until)
	{
		ev = panel_button_event();
		if (ev == BTN_RIGHT_LONG)
			return (true);
		if (ev != BTN_NONE)
			until = esp_timer_get_time() + quiet_us;
		vTaskDelay(pdMS_TO_TICKS(20));
	}
	return (false);
}

static void	sleepy_doze(bool radio_up)
{
	panel_sleep();
	while (panel_any_button_down())
		vTaskDelay(pdMS_TO_TICKS(20));
	if (!radio_up && !battery_on_usb(20))
	{
		panel_buttons_wake_enable(true);
		esp_light_sleep_start();
		panel_buttons_wake_enable(false);
		return ;
	}
	while (!panel_any_button_down())
		vTaskDelay(pdMS_TO_TICKS(20));
}

void	sleepy(int slot, int frame, bool radio_up)
{
	bool	unlocked;

	printf("sleep mode\n");
	sleepy_draw(slot, frame, false);
	panel_backlight_level(SLEEPY_BL);
	unlocked = sleepy_wait(SLEEPY_FIRST_US);
	while (!unlocked)
	{
		sleepy_doze(radio_up);
		panel_wake();
		sleepy_draw(slot, frame, true);
		panel_backlight_on(SLEEPY_BL);
		printf("awake (still locked)\n");
		unlocked = sleepy_wait(SLEEPY_PEEK_US);
	}
	panel_backlight_level(255);
	printf("unlocked\n");
}
