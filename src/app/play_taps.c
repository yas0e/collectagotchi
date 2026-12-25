#include <stdio.h>
#include "battery.h"
#include "ccc_ble.h"
#include "draw_mode.h"
#include "badge.h"

static bool	tap_is_third(t_taps *taps, int64_t now)
{
	if (now - taps->mark > TRIPLE_GAP_US)
		taps->count = 0;
	taps->mark = now;
	taps->count++;
	if (taps->count < 3)
		return (false);
	taps->count = 0;
	return (true);
}

static bool	refuse_if_low(t_badge *badge, const char *radio)
{
	if (!battery_low())
		return (false);
	play_say(badge, "CHARGE ME", "FIRST");
	badge->low_note_at = badge->now + LOW_NOTE_US;
	printf("%s refused: battery low\n", radio);
	return (true);
}

static void	bluetooth_minute(t_badge *badge)
{
	if (refuse_if_low(badge, "bluetooth"))
		return ;
	if (!badge->ble_started)
		ccc_ble_start(badge->creature);
	else
		ccc_ble_set_active(true);
	badge->ble_started = true;
	badge->ble_until = badge->now + BLE_ON_US;
	play_say(badge, "BLUETOOTH", "ON 1 MIN");
	printf("bluetooth on for 60 s\n");
}

static void	draw_request(t_badge *badge)
{
	if (refuse_if_low(badge, "draw mode"))
		return ;
	printf("draw mode requested\n");
	draw_mode_request();
}

void	play_taps(t_badge *badge, t_btn_event ev)
{
	if (ev != BTN_LEFT && ev != BTN_LEFT_LONG)
		badge->left.count = 0;
	else if (tap_is_third(&badge->left, badge->now))
		bluetooth_minute(badge);
	if (ev != BTN_RIGHT)
		badge->right.count = 0;
	else if (tap_is_third(&badge->right, badge->now))
		draw_request(badge);
}
