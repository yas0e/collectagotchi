#include <stdio.h>
#include <string.h>
#include "esp_system.h"
#include "panel.h"
#include "ui.h"
#include "custom.h"
#include "draw_internal.h"

void	draw_log_heap(void)
{
	printf("draw: heap free %u, lowest %u\n",
		(unsigned int)esp_get_free_heap_size(),
		(unsigned int)esp_get_minimum_free_heap_size());
}

static void	draw_instructions(uint16_t *buf, const char *ssid,
				const char *password)
{
	memset(buf, 0, FB_BYTES);
	ui_centered(buf, 4, "DRAW YOUR OWN", (t_ink){1, UI_SKY});
	ui_centered(buf, 18, "1 JOIN WIFI", (t_ink){1, UI_SILVER});
	ui_centered(buf, 28, ssid, (t_ink){2, UI_GOLD});
	ui_centered(buf, 48, "PASSWORD", (t_ink){1, UI_SILVER});
	ui_centered(buf, 58, password, (t_ink){2, UI_GOLD});
	ui_centered(buf, 78, "2 OPEN", (t_ink){1, UI_SILVER});
	ui_centered(buf, 88, "192.168.4.1", (t_ink){1, UI_PAPER});
	ui_centered(buf, 106, "RIGHT BUTTON = EXIT", (t_ink){1, UI_DIM});
}

void	draw_screen_start(t_draw_screen *screen, const char *ssid,
			const char *password)
{
	memset(screen, 0, sizeof(*screen));
	screen->heap_mark = draw_session()->last_activity;
	draw_instructions(panel_fb(0), ssid, password);
	panel_blit(panel_fb(0));
	screen->fb_cur = 1;
}

static void	draw_live_frame(t_draw_screen *screen, int64_t now)
{
	uint16_t	*buf;

	screen->frame_mark = now;
	screen->frame = (screen->frame + 1) % CUSTOM_FRAMES;
	buf = panel_fb(screen->fb_cur);
	custom_render(buf, screen->frame);
	if (now < screen->note_until)
		ui_centered(buf, 5, "SAVED", (t_ink){2, UI_GREEN});
	ui_centered(buf, 107, "RIGHT BUTTON = DONE", (t_ink){1, UI_PAPER});
	panel_blit(buf);
	screen->fb_cur ^= 1;
}

void	draw_screen_step(t_draw_screen *screen, int64_t now)
{
	t_draw_session	*session;

	session = draw_session();
	if (session->saved)
	{
		session->saved = false;
		screen->live = custom_load();
		screen->note_until = now + SAVED_NOTE_US;
		screen->frame_mark = 0;
	}
	if (screen->live && (now - screen->frame_mark) / 1000 >= CUSTOM_FRAME_MS)
		draw_live_frame(screen, now);
	if (now - screen->heap_mark > HEAP_LOG_US)
	{
		screen->heap_mark = now;
		draw_log_heap();
	}
}
