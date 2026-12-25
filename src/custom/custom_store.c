#include <string.h>
#include "nvs.h"
#include "custom_internal.h"

int	custom_read(char *out, int size)
{
	nvs_handle_t	nvs;
	size_t			len;
	int				got;

	if (nvs_open("art", NVS_READONLY, &nvs) != ESP_OK)
		return (0);
	got = 0;
	len = (size_t)size;
	if (nvs_get_blob(nvs, "pro", out, &len) == ESP_OK)
		got = (int)len;
	len = (size_t)size;
	if (!got && nvs_get_str(nvs, "custom", out, &len) == ESP_OK)
		got = (int)len - 1;
	nvs_close(nvs);
	return (got);
}

bool	custom_load(void)
{
	static char	data[CUSTOM_MAX_LEN + 1];
	int			len;

	len = custom_read(data, sizeof(data));
	return (len > 0 && custom_set(data, len));
}

static bool	store_hex(nvs_handle_t nvs, const char *hex)
{
	char	text[CUSTOM_HEX_LEN + 1];

	memcpy(text, hex, CUSTOM_HEX_LEN);
	text[CUSTOM_HEX_LEN] = 0;
	if (nvs_set_str(nvs, "custom", text) != ESP_OK)
		return (false);
	nvs_erase_key(nvs, "pro");
	return (true);
}

static bool	store_pro(nvs_handle_t nvs, const char *data)
{
	if (nvs_set_blob(nvs, "pro", data, CUSTOM_PRO_LEN) != ESP_OK)
		return (false);
	nvs_erase_key(nvs, "custom");
	return (true);
}

bool	custom_store(const char *data, int len)
{
	nvs_handle_t	nvs;
	bool			ok;

	if (!custom_check(data, len))
		return (false);
	if (nvs_open("art", NVS_READWRITE, &nvs) != ESP_OK)
		return (false);
	if (len == CUSTOM_PRO_LEN)
		ok = store_pro(nvs, data);
	else
		ok = store_hex(nvs, data);
	ok = ok && nvs_commit(nvs) == ESP_OK;
	nvs_close(nvs);
	return (ok);
}
