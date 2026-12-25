#include "custom_internal.h"

t_custom	*custom_state(void)
{
	static t_custom	custom;

	return (&custom);
}

bool	custom_have(void)
{
	return (custom_state()->have);
}

int	custom_frame_ms(void)
{
	return (custom_state()->still ? CUSTOM_STILL_MS : CUSTOM_FRAME_MS);
}
