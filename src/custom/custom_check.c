#include "custom_internal.h"

_Static_assert(CUSTOM_PALETTE_LEN == CUSTOM_COLOURS * 6
	&& CUSTOM_GRID_LEN == CUSTOM_N * CUSTOM_N
	&& CUSTOM_HEX_LEN == CUSTOM_PALETTE_LEN + CUSTOM_GRID_LEN,
	"the BASIC lengths must follow CUSTOM_N and CUSTOM_COLOURS");
_Static_assert(CUSTOM_PRO_CELLS == CUSTOM_PRO_N * CUSTOM_PRO_N
	&& CUSTOM_PRO_LEN == CUSTOM_PRO_HEAD + CUSTOM_PRO_CELLS * 2
	&& CUSTOM_MAX_LEN >= CUSTOM_HEX_LEN && CUSTOM_MAX_LEN >= CUSTOM_PRO_LEN,
	"the PRO lengths must follow CUSTOM_PRO_N and CUSTOM_PRO_HEAD");

int	custom_hexval(char c)
{
	if (c >= '0' && c <= '9')
		return (c - '0');
	if (c >= 'a' && c <= 'f')
		return (c - 'a' + 10);
	if (c >= 'A' && c <= 'F')
		return (c - 'A' + 10);
	return (-1);
}

static bool	check_hex(const char *hex)
{
	bool	drawn;
	int		i;

	drawn = false;
	for (i = 0; i < CUSTOM_HEX_LEN; i++)
	{
		if (custom_hexval(hex[i]) < 0)
			return (false);
		if (i >= CUSTOM_PALETTE_LEN && hex[i] != '0')
			drawn = true;
	}
	return (drawn);
}

static bool	check_pro(const char *data)
{
	int	i;

	if (data[0] != 'P' || data[1] != 'R' || data[2] != 'O')
		return (false);
	if (data[3] & ~CUSTOM_STILL)
		return (false);
	for (i = CUSTOM_PRO_HEAD; i < CUSTOM_PRO_LEN; i++)
	{
		if (data[i])
			return (true);
	}
	return (false);
}

bool	custom_check(const char *data, int len)
{
	if (!data)
		return (false);
	if (len == CUSTOM_HEX_LEN)
		return (check_hex(data));
	if (len == CUSTOM_PRO_LEN)
		return (check_pro(data));
	return (false);
}
