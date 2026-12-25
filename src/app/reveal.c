#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "esp_random.h"
#include "artpack.h"
#include "badge.h"

void	reveal_splash(void)
{
	uint16_t	*buf;

	buf = panel_fb(0);
	memset(buf, 0, FB_BYTES);
	ui_centered(buf, 14, "YOUR", (t_ink){2, UI_SKY});
	ui_centered(buf, 33, "SECRET", (t_ink){2, UI_SKY});
	ui_centered(buf, 53, "IMAGE", (t_ink){2, UI_SKY});
	ui_centered(buf, 73, "IS...", (t_ink){2, UI_SKY});
	panel_blit(buf);
	vTaskDelay(pdMS_TO_TICKS(1700));
}

static void	show_number(int fb, const char *digits)
{
	uint16_t	*buf;

	buf = panel_fb(fb);
	memset(buf, 0, FB_BYTES);
	ui_centered(buf, 43, digits, (t_ink){4, UI_GOLD});
	panel_blit(buf);
}

static int	scramble(void)
{
	char	digits[8];
	int64_t	until;
	int		step_ms;
	int		fb;

	until = esp_timer_get_time() + 1600000;
	step_ms = 40;
	fb = 0;
	while (esp_timer_get_time() < until)
	{
		snprintf(digits, sizeof(digits), "%03u",
			(unsigned int)(esp_random() % 1000));
		show_number(fb, digits);
		fb ^= 1;
		vTaskDelay(pdMS_TO_TICKS(step_ms));
		step_ms += 5;
	}
	return (fb);
}

void	reveal(int pick)
{
	const t_art_anim	*anim;
	uint16_t			*buf;
	int					fb;

	anim = artpack_get(pick);
	fb = scramble();
	show_number(fb, anim->label);
	fb ^= 1;
	vTaskDelay(pdMS_TO_TICKS(1200));
	buf = panel_fb(fb);
	if (artpack_read_frame(anim, 0, buf))
		panel_blit(buf);
	vTaskDelay(pdMS_TO_TICKS(700));
}
