#include "combo.h"

#define COMBO_TIMEOUT_US 1500000

static int		g_matched;
static int64_t	g_last_us;

void	combo_reset(void)
{
	g_matched = 0;
}

bool	combo_feed(char symbol, int64_t now_us)
{
	if (g_matched && now_us - g_last_us > COMBO_TIMEOUT_US)
		g_matched = 0;
	g_last_us = now_us;
	if (symbol != COMBO_PATTERN[g_matched])
	{
		g_matched = (symbol == COMBO_PATTERN[0]) ? 1 : 0;
		return (false);
	}
	g_matched++;
	if (COMBO_PATTERN[g_matched] != '\0')
		return (false);
	g_matched = 0;
	return (true);
}
