#include <math.h>
#include <string.h>
#include "panel.h"
#include "custom_internal.h"

static void	shadow_row(uint16_t *line, int half, uint16_t colour)
{
	int	x;

	for (x = BOX / 2 - half; x <= BOX / 2 + half; x++)
	{
		if (x >= 0 && x < BOX)
			line[x] = colour;
	}
}

static void	draw_shadow(uint16_t *buf, const t_bounce *b)
{
	int	rx;
	int	ry;
	int	dy;
	int	half;

	rx = (int)(b->cw * b->cell * (0.46f - 0.14f * b->up));
	if (rx < 2)
		rx = 2;
	ry = BOX / 40;
	if (ry < 2)
		ry = 2;
	for (dy = -ry; dy <= ry; dy++)
	{
		half = (int)(rx * sqrtf(1.0f - (float)(dy * dy)
					/ (float)(ry * ry + 1)));
		if (b->ground + dy >= 0 && b->ground + dy < BOX)
			shadow_row(buf + (b->ground + dy) * BOX, half, CUSTOM_SHADOW);
	}
}

static void	sprite_row(uint16_t *line, const t_custom *c, const t_bounce *b,
				int dy)
{
	const uint16_t	*row;
	uint16_t		colour;
	int				dx;
	int				x;

	row = c->px + (c->box.y0 + dy * b->ch / b->h) * c->n;
	for (dx = 0; dx < b->w; dx++)
	{
		x = b->left + dx;
		colour = row[c->box.x0 + dx * b->cw / b->w];
		if (x >= 0 && x < BOX && colour)
			line[x] = colour;
	}
}

static void	draw_sprite(uint16_t *buf, const t_custom *c, const t_bounce *b)
{
	int	dy;
	int	y;

	for (dy = 0; dy < b->h; dy++)
	{
		y = b->top + dy;
		if (y >= 0 && y < BOX)
			sprite_row(buf + y * BOX, c, b, dy);
	}
}

void	custom_render(uint16_t *buf, int frame)
{
	const t_custom	*c;
	t_bounce		b;

	c = custom_state();
	memset(buf, 0, FB_BYTES);
	if (!c->have)
		return ;
	custom_bounce(c, frame, &b);
	if (!c->still)
		draw_shadow(buf, &b);
	draw_sprite(buf, c, &b);
}
