#include <stdlib.h>
#include "artpack_internal.h"

int	artpack_count(void)
{
	return (artpack_state()->count);
}

const t_art_anim	*artpack_get(int index)
{
	const t_artpack	*pack;

	pack = artpack_state();
	if (index < 0 || index >= pack->count)
		return (NULL);
	return (&pack->anims[index]);
}

int	artpack_visible(int *out, int max)
{
	const t_artpack	*pack;
	int				found;
	int				i;

	pack = artpack_state();
	found = 0;
	for (i = 0; i < pack->count && found < max; i++)
	{
		if (!(pack->anims[i].flags & ART_HIDDEN))
			out[found++] = i;
	}
	return (found);
}

int	artpack_find_flag(uint16_t flag)
{
	const t_artpack	*pack;
	int				i;

	pack = artpack_state();
	for (i = 0; i < pack->count; i++)
	{
		if (pack->anims[i].flags & flag)
			return (i);
	}
	return (-1);
}

int	artpack_find_label(int number)
{
	const t_artpack	*pack;
	int				i;

	pack = artpack_state();
	for (i = 0; i < pack->count; i++)
	{
		if (atoi(pack->anims[i].label) == number)
			return (i);
	}
	return (-1);
}
