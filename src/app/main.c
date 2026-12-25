#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "bootloader_random.h"
#include "nvs_flash.h"
#include "artpack.h"
#include "battery.h"
#include "custom.h"
#include "draw_mode.h"
#include "badge.h"

static int	pick_creature(void)
{
	int	visible[MAX_VISIBLE];
	int	count;

	if (!artpack_open())
		return (-1);
	count = artpack_visible(visible, MAX_VISIBLE);
	if (count == 0)
		return (-1);
	return (visible[identity_board_hash() % (uint32_t)count]);
}

static void	no_art(void)
{
	uint16_t	*buf;

	printf("no art pack - flash one to the 'art' partition\n");
	buf = panel_fb(0);
	memset(buf, 0, FB_BYTES);
	ui_centered(buf, 40, "NO ART", (t_ink){2, UI_GOLD});
	ui_centered(buf, 66, "FLASH A PACK", (t_ink){1, UI_GREY});
	panel_blit(buf);
	panel_backlight_fade_in();
	while (true)
		vTaskDelay(pdMS_TO_TICKS(1000));
}

static void	nvs_start(void)
{
	esp_err_t	err;

	err = nvs_flash_init();
	if (err == ESP_ERR_NVS_NO_FREE_PAGES
		|| err == ESP_ERR_NVS_NEW_VERSION_FOUND)
	{
		nvs_flash_erase();
		nvs_flash_init();
	}
}

static void	first_run(int pick)
{
	if (store_intro_seen())
	{
		panel_backlight_fade_in();
		return ;
	}
	box_gate();
	bootloader_random_enable();
	reveal_splash();
	reveal(pick);
	bootloader_random_disable();
	store_mark_intro_seen();
}

void	app_main(void)
{
	static t_badge	badge;
	char			id[8];
	int				pick;

	battery_boot_check();
	panel_init();
	panel_clear();
	pick = pick_creature();
	if (pick < 0)
		no_art();
	nvs_start();
	badge.unlocked = store_load_unlocked();
	identity_board_id(id, sizeof(id));
	printf("board %s -> %s\n", id, artpack_get(pick)->label);
	first_run(pick);
	badge.unlocked |= 1u << pick;
	store_save_unlocked(badge.unlocked);
	if (draw_mode_requested())
		draw_mode_run(id);
	badge.slot = custom_load() ? artpack_count() : pick;
	badge.creature = (uint8_t)atoi(artpack_get(pick)->label);
	play(&badge);
}
