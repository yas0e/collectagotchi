#include <stdio.h>
#include "battery.h"
#include "ccc_ble.h"
#include "badge.h"

void	play_say(t_badge *badge, const char *line1, const char *line2)
{
	badge->note.line1 = line1;
	badge->note.line2 = line2;
	badge->note_until = badge->now + NOTE_US;
	badge->dirty = true;
}

void	play_timers(t_badge *badge)
{
	if (badge->ble_until && badge->now >= badge->ble_until)
	{
		badge->ble_until = 0;
		ccc_ble_set_active(false);
		play_say(badge, "BLUETOOTH", "OFF");
		printf("bluetooth off\n");
	}
	if (badge->note.line1 && badge->now >= badge->note_until)
	{
		badge->note.line1 = NULL;
		badge->dirty = true;
	}
	if (!badge->note.line1 && badge->now >= badge->low_note_at
		&& battery_low())
	{
		badge->low_note_at = badge->now + LOW_NOTE_US;
		play_say(badge, "BATTERY", "LOW");
	}
}

static void	play_animate(t_badge *badge)
{
	if ((badge->now - badge->frame_mark) / 1000 < slot_frame_ms(badge->slot))
		return ;
	badge->frame_mark = badge->now;
	badge->frame = (badge->frame + 1) % slot_frames(badge->slot);
	badge->dirty = true;
}

void	play_show(t_badge *badge)
{
	uint16_t	*buf;

	play_animate(badge);
	if (!badge->dirty)
		return ;
	badge->dirty = false;
	buf = panel_fb(badge->fb_cur);
	if (!slot_read(badge->slot, badge->frame, buf))
		return ;
	ui_card_number(buf, slot_label(badge->slot), badge->total);
	if (badge->note.line1)
	{
		ui_centered(buf, 39, badge->note.line1, (t_ink){2, UI_WHITE});
		ui_centered(buf, 62, badge->note.line2, (t_ink){2, UI_WHITE});
	}
	panel_blit(buf);
	badge->fb_cur ^= 1;
}
