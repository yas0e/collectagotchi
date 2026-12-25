#include <math.h>
#include "panel.h"
#include "custom_internal.h"

static void	bounce_phase(t_bounce *b, int frame)
{
	float	wave;

	wave = sinf(6.2831853f * (float)(frame % CUSTOM_FRAMES) / CUSTOM_FRAMES);
	b->up = 0;
	b->down = 0;
	if (wave > 0)
		b->up = wave;
	if (wave < 0)
		b->down = -wave;
}

static void	bounce_cell(const t_custom *c, t_bounce *b)
{
	int	longest;
	int	room;

	b->cw = c->box.x1 - c->box.x0 + 1;
	b->ch = c->box.y1 - c->box.y0 + 1;
	longest = b->cw;
	if (b->ch > longest)
		longest = b->ch;
	room = c->still ? BOX : BOX * 4 / 5;
	b->cell = room / longest;
	if (b->cell > BOX / 8)
		b->cell = BOX / 8;
}

static void	bounce_place(t_bounce *b)
{
	int	hop;

	hop = BOX / 12;
	b->w = (int)(b->cw * b->cell
			* (1.0f + 0.10f * b->down - 0.04f * b->up) + 0.5f);
	b->h = (int)(b->ch * b->cell
			* (1.0f - 0.10f * b->down + 0.05f * b->up) + 0.5f);
	if (b->w < 1)
		b->w = 1;
	if (b->h < 1)
		b->h = 1;
	b->ground = (BOX + b->ch * b->cell) / 2 + hop / 2;
	if (b->ground > BOX - 3)
		b->ground = BOX - 3;
	b->left = (BOX - b->w) / 2;
	b->top = b->ground - b->h - (int)(hop * b->up + 0.5f);
}

void	custom_bounce(const t_custom *c, int frame, t_bounce *b)
{
	bounce_phase(b, c->still ? 0 : frame);
	bounce_cell(c, b);
	bounce_place(b);
	if (c->still)
		b->top = (BOX - b->h) / 2;
}
