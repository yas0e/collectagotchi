#include <string.h>
#include "panel.h"
#include "custom_internal.h"

static uint16_t	palette_colour(const char *hex, int index)
{
	uint16_t	colour;
	int			rgb[3];
	int			k;

	hex += index * 6;
	for (k = 0; k < 3; k++)
		rgb[k] = custom_hexval(hex[k * 2]) * 16 + custom_hexval(hex[k * 2 + 1]);
	colour = panel_rgb(rgb[0], rgb[1], rgb[2]);
	return (colour ? colour : CUSTOM_BLACK);
}

static void	load_hex(t_custom *c, const char *hex)
{
	uint16_t	pal[CUSTOM_COLOURS];
	int			i;

	pal[0] = 0;
	for (i = 1; i < CUSTOM_COLOURS; i++)
		pal[i] = palette_colour(hex, i);
	hex += CUSTOM_PALETTE_LEN;
	for (i = 0; i < CUSTOM_GRID_LEN; i++)
		c->px[i] = pal[custom_hexval(hex[i])];
	c->n = CUSTOM_N;
	c->still = false;
}

static void	load_pro(t_custom *c, const char *data)
{
	memcpy(c->px, data + CUSTOM_PRO_HEAD, CUSTOM_PRO_CELLS * 2);
	c->n = CUSTOM_PRO_N;
	c->still = (data[3] & CUSTOM_STILL) != 0;
}

static void	find_box(t_custom *c)
{
	int	i;

	c->box = (t_box){c->n, c->n, -1, -1};
	for (i = 0; i < c->n * c->n; i++)
	{
		if (c->px[i])
		{
			if (i % c->n < c->box.x0)
				c->box.x0 = i % c->n;
			if (i % c->n > c->box.x1)
				c->box.x1 = i % c->n;
			if (i / c->n < c->box.y0)
				c->box.y0 = i / c->n;
			if (i / c->n > c->box.y1)
				c->box.y1 = i / c->n;
		}
	}
}

bool	custom_set(const char *data, int len)
{
	t_custom	*c;

	if (!custom_check(data, len))
		return (false);
	c = custom_state();
	if (len == CUSTOM_PRO_LEN)
		load_pro(c, data);
	else
		load_hex(c, data);
	find_box(c);
	c->have = true;
	return (true);
}
