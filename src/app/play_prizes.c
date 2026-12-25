#include <stdio.h>
#include "esp_timer.h"
#include "artpack.h"
#include "ccc_ble.h"
#include "combo.h"
#include "badge.h"

static const t_note	g_how_morse = {"CCC IN MORSE", "-.-. -.-. -.-."};
static const t_note	g_how_met = {"ANOTHER BADGE", "CAME CLOSE"};

void	play_switch_to(t_badge *badge, int slot, int64_t mark)
{
	badge->slot = slot;
	badge->frame = 0;
	badge->frame_mark = mark;
	badge->dirty = true;
}

void	play_cycle(t_badge *badge)
{
	int	next;

	next = collection_next(badge, badge->slot);
	if (next == badge->slot)
		return ;
	play_switch_to(badge, next, badge->now);
	printf("showing %s (%d unlocked)\n", slot_label(next),
		collection_total(badge));
}

void	play_combo(t_badge *badge, t_btn_event ev)
{
	char	symbol;
	bool	done;

	symbol = (ev == BTN_RIGHT) ? '-' : '.';
	done = combo_feed(symbol, badge->now);
	if (!done || badge->morse_prize < 0)
		return ;
	if (collection_unlock(badge, badge->morse_prize))
		collection_show_prize(badge, badge->morse_prize, &g_how_morse);
	play_switch_to(badge, badge->morse_prize, esp_timer_get_time());
}

static int	collect_peer(t_badge *badge, uint8_t peer)
{
	const t_art_anim	*anim;
	int					theirs;

	theirs = artpack_find_label(peer);
	anim = artpack_get(theirs);
	if (!anim)
		printf("  no creature %u in this pack - ignored\n", peer);
	else if (anim->flags & ART_HIDDEN)
		printf("  creature %u is a secret, not tradeable - ignored\n", peer);
	else if (collection_unlock(badge, theirs))
		return (theirs);
	return (-1);
}

void	play_meeting(t_badge *badge)
{
	uint8_t	peer;
	int		show;
	int		theirs;

	if (!ccc_ble_take_meeting(&peer))
		return ;
	printf("met a board: creature %u\n", peer);
	show = collection_unlock(badge, badge->ble_prize) ? badge->ble_prize : -1;
	theirs = collect_peer(badge, peer);
	if (theirs >= 0)
		show = theirs;
	if (show < 0)
		return ;
	collection_show_prize(badge, show, &g_how_met);
	play_switch_to(badge, show, esp_timer_get_time());
}
