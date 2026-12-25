#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "artpack.h"
#include "ccc_ble.h"
#include "combo.h"
#include "badge.h"

static bool	play_wipe_check(t_badge *badge)
{
	if (!panel_inside_button_down())
	{
		badge->inside_mark = badge->now;
		return (false);
	}
	if (badge->now - badge->inside_mark < WIPE_ARM_US)
		return (false);
	wipe_hold();
	badge->inside_mark = esp_timer_get_time();
	badge->frame_mark = badge->inside_mark;
	badge->note.line1 = NULL;
	badge->dirty = true;
	return (true);
}

static bool	play_sleep_check(t_badge *badge, t_btn_event ev)
{
	if (ev != BTN_RIGHT_LONG)
		return (false);
	if (badge->ble_until)
	{
		badge->ble_until = 0;
		ccc_ble_set_active(false);
	}
	sleepy(badge->slot, badge->frame, badge->ble_started);
	combo_reset();
	badge->frame_mark = esp_timer_get_time();
	badge->note.line1 = NULL;
	badge->dirty = true;
	return (true);
}

static void	play_press(t_badge *badge, t_btn_event ev)
{
	if (ev == BTN_LEFT_LONG)
		play_cycle(badge);
	if (ev == BTN_NONE)
		return ;
	play_taps(badge, ev);
	play_combo(badge, ev);
}

void	play(t_badge *badge)
{
	t_btn_event	ev;

	badge->total = artpack_count() + 1;
	badge->morse_prize = artpack_find_flag(ART_VIA_MORSE);
	badge->ble_prize = artpack_find_flag(ART_VIA_BLE);
	badge->frame_mark = esp_timer_get_time();
	badge->inside_mark = badge->frame_mark;
	badge->dirty = true;
	combo_reset();
	while (true)
	{
		badge->now = esp_timer_get_time();
		ev = panel_button_event();
		if (play_wipe_check(badge) || play_sleep_check(badge, ev))
			continue ;
		play_press(badge, ev);
		play_meeting(badge);
		play_timers(badge);
		play_show(badge);
		vTaskDelay(pdMS_TO_TICKS(2));
	}
}
