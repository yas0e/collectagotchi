#include "nvs.h"
#include "badge.h"

uint32_t	store_load_unlocked(void)
{
	nvs_handle_t	nvs;
	uint32_t		unlocked;

	unlocked = 0;
	if (nvs_open("art", NVS_READONLY, &nvs) != ESP_OK)
		return (0);
	nvs_get_u32(nvs, "unlocked", &unlocked);
	nvs_close(nvs);
	return (unlocked);
}

void	store_save_unlocked(uint32_t unlocked)
{
	nvs_handle_t	nvs;

	if (nvs_open("art", NVS_READWRITE, &nvs) != ESP_OK)
		return ;
	nvs_set_u32(nvs, "unlocked", unlocked);
	nvs_commit(nvs);
	nvs_close(nvs);
}

bool	store_intro_seen(void)
{
	nvs_handle_t	nvs;
	uint8_t			seen;

	seen = 0;
	if (nvs_open("art", NVS_READONLY, &nvs) != ESP_OK)
		return (false);
	nvs_get_u8(nvs, "intro", &seen);
	nvs_close(nvs);
	return (seen != 0);
}

void	store_mark_intro_seen(void)
{
	nvs_handle_t	nvs;

	if (nvs_open("art", NVS_READWRITE, &nvs) != ESP_OK)
		return ;
	nvs_set_u8(nvs, "intro", 1);
	nvs_commit(nvs);
	nvs_close(nvs);
}

void	store_erase(void)
{
	nvs_handle_t	nvs;

	if (nvs_open("art", NVS_READWRITE, &nvs) != ESP_OK)
		return ;
	nvs_erase_all(nvs);
	nvs_commit(nvs);
	nvs_close(nvs);
}
