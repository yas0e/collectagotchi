#include <stdio.h>
#include <string.h>
#include "esp_mac.h"
#include "badge.h"

uint32_t	identity_board_hash(void)
{
	uint8_t		mac[6];
	uint32_t	hash;
	int			i;

	memset(mac, 0, sizeof(mac));
	esp_efuse_mac_get_default(mac);
	hash = 2166136261u;
	for (i = 0; i < 6; i++)
	{
		hash ^= mac[i];
		hash *= 16777619u;
	}
	hash ^= hash >> 16;
	hash *= 0x85ebca6bu;
	hash ^= hash >> 13;
	hash *= 0xc2b2ae35u;
	hash ^= hash >> 16;
	return (hash);
}

void	identity_board_id(char *out, size_t size)
{
	uint8_t	mac[6];

	memset(mac, 0, sizeof(mac));
	esp_efuse_mac_get_default(mac);
	snprintf(out, size, "%02X%02X", mac[4], mac[5]);
}
