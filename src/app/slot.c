#include <stdio.h>
#include "artpack.h"
#include "custom.h"
#include "badge.h"

bool	slot_is_custom(int slot)
{
	return (slot == artpack_count());
}

const char	*slot_label(int slot)
{
	static char	last[12];

	if (!slot_is_custom(slot))
		return (artpack_get(slot)->label);
	snprintf(last, sizeof(last), "%03d", artpack_count() + 1);
	return (last);
}

int	slot_frames(int slot)
{
	if (slot_is_custom(slot))
		return (CUSTOM_FRAMES);
	return (artpack_get(slot)->frames);
}

int	slot_frame_ms(int slot)
{
	if (slot_is_custom(slot))
		return (custom_frame_ms());
	return (artpack_get(slot)->frame_ms);
}

bool	slot_read(int slot, int frame, uint16_t *buf)
{
	if (slot_is_custom(slot))
	{
		custom_render(buf, frame);
		return (true);
	}
	return (artpack_read_frame(artpack_get(slot), frame, buf));
}
