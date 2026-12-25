#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "artpack.h"
#include "custom.h"
#include "badge.h"

int	collection_total(const t_badge *badge)
{
	int	total;
	int	i;

	total = 0;
	for (i = 0; i < artpack_count(); i++)
	{
		if (badge->unlocked & (1u << i))
			total++;
	}
	return (total);
}

int	collection_next(const t_badge *badge, int from)
{
	int	count;
	int	step;
	int	slot;

	count = artpack_count();
	for (step = 1; step <= count + 1; step++)
	{
		slot = (from + step) % (count + 1);
		if (slot == count && custom_have())
			return (slot);
		if (slot != count && (badge->unlocked & (1u << slot)))
			return (slot);
	}
	return (from);
}

bool	collection_unlock(t_badge *badge, int index)
{
	if (index < 0 || (badge->unlocked & (1u << index)))
		return (false);
	badge->unlocked |= 1u << index;
	store_save_unlocked(badge->unlocked);
	printf("unlocked %s\n", artpack_get(index)->label);
	return (true);
}

void	collection_show_prize(t_badge *badge, int index, const t_note *how)
{
	uint16_t	*buf;

	buf = panel_fb(badge->fb_cur);
	ui_unlock_screen(buf, artpack_get(index)->label, how,
		collection_total(badge) > 1);
	panel_blit(buf);
	badge->fb_cur ^= 1;
	vTaskDelay(pdMS_TO_TICKS(PRIZE_MS));
}
