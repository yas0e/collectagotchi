#include <stdio.h>
#include <string.h>
#include "panel.h"
#include "ui.h"

void	ui_text(uint16_t *buf, t_point at, const char *s, t_ink ink)
{
	t_point	below;
	t_ink	shadow;

	below.x = at.x + 1;
	below.y = at.y + 1;
	shadow.scale = ink.scale;
	shadow.colour = UI_BLACK;
	text_draw(buf, below, s, shadow);
	text_draw(buf, at, s, ink);
}

void	ui_centered(uint16_t *buf, int y, const char *s, t_ink ink)
{
	t_point	at;

	at.x = (BOX - text_width(s, ink.scale)) / 2;
	at.y = y;
	ui_text(buf, at, s, ink);
}

void	ui_card_number(uint16_t *buf, const char *label, int total)
{
	char	number[32];
	t_point	at;

	snprintf(number, sizeof(number), "%s/%03d", label, total);
	at.x = BOX - text_width(number, 1) - 4;
	at.y = BOX - 14;
	ui_text(buf, at, number, (t_ink){1, UI_PAPER});
}

void	ui_unlock_screen(uint16_t *buf, const char *label, const t_note *how,
			bool multi)
{
	memset(buf, 0, FB_BYTES);
	ui_centered(buf, 18, "UNLOCKED", (t_ink){2, UI_GREEN});
	ui_centered(buf, 43, label, (t_ink){3, UI_GOLD});
	if (how)
	{
		ui_centered(buf, 79, how->line1, (t_ink){1, UI_SKY});
		ui_centered(buf, 94, how->line2, (t_ink){1, UI_SILVER});
	}
	if (multi)
		ui_centered(buf, 108, "HOLD LEFT FOR NEXT", (t_ink){1, UI_DIM});
}
