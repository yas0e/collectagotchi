#include <string.h>
#include "esp_lcd_panel_ops.h"
#include "panel_internal.h"

uint16_t	*panel_fb(int index)
{
	return (panel_state()->fb[index & 1]);
}

static void	strip_fill(uint16_t *strip, const uint16_t *buf, int y)
{
	const uint16_t	*src;
	uint32_t		*out;
	int				row;
	int				x;

	for (row = 0; row < STRIP_ROWS; row += 2)
	{
		src = buf + ((y + row) / 2) * BOX;
		out = (uint32_t *)(strip + row * SCR_W);
		for (x = 0; x < BOX; x++)
			out[x] = src[x] * 0x00010001u;
		memcpy(strip + (row + 1) * SCR_W, strip + row * SCR_W, SCR_W * 2);
	}
}

static void	panel_relight(t_panel *p)
{
	xSemaphoreTake(p->strip_free, portMAX_DELAY);
	xSemaphoreTake(p->strip_free, portMAX_DELAY);
	xSemaphoreGive(p->strip_free);
	xSemaphoreGive(p->strip_free);
	panel_backlight_level(p->restore_duty);
	p->restore_duty = -1;
}

void	panel_blit(uint16_t *buf)
{
	t_panel		*p;
	uint16_t	*strip;
	int			y;

	p = panel_state();
	panel_check();
	for (y = 0; y < SCR_H; y += STRIP_ROWS)
	{
		xSemaphoreTake(p->strip_free, portMAX_DELAY);
		strip = p->strip[p->strip_next];
		p->strip_next ^= 1;
		strip_fill(strip, buf, y);
		esp_lcd_panel_draw_bitmap(p->lcd, 0, y, SCR_W, y + STRIP_ROWS, strip);
	}
	if (p->restore_duty >= 0)
		panel_relight(p);
}

void	panel_clear(void)
{
	uint16_t	*buf;

	buf = panel_fb(0);
	memset(buf, 0, FB_BYTES);
	panel_blit(buf);
}
