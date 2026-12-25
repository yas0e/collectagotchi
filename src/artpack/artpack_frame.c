#include <string.h>
#include "panel.h"
#include "artpack_internal.h"

static int	rle_run(const uint16_t **cursor, const uint16_t *end,
				uint16_t *dst, int room)
{
	const uint16_t	*src;
	uint16_t		word;
	int				count;
	int				i;

	src = *cursor;
	if (src + 1 >= end)
		return (0);
	word = *src++;
	count = word & RLE_COUNT;
	if (count == 0 || count > room)
		return (0);
	if (word & RLE_REPEAT)
	{
		for (i = 0; i < count; i++)
			dst[i] = *src;
		*cursor = src + 1;
		return (count);
	}
	if (src + count > end)
		return (0);
	memcpy(dst, src, count * 2);
	*cursor = src + count;
	return (count);
}

static bool	rle_frame(const uint8_t *from, const uint8_t *to, uint16_t *dst)
{
	const uint16_t	*src;
	const uint16_t	*end;
	int				room;
	int				count;

	src = (const uint16_t *)from;
	end = (const uint16_t *)to;
	room = FB_PIXELS;
	while (room > 0)
	{
		count = rle_run(&src, end, dst, room);
		if (count == 0)
			return (false);
		dst += count;
		room -= count;
	}
	return (true);
}

static bool	read_packed(const t_artpack *pack, const t_art_anim *anim,
				int frame, uint16_t *dst)
{
	const uint8_t	*table;
	uint32_t		at;
	uint32_t		next;

	if (!pack->map)
		return (false);
	table = pack->map + anim->offset + frame * 4;
	memcpy(&at, table, 4);
	memcpy(&next, table + 4, 4);
	if (at >= next || next > pack->part->size || (at & 1))
		return (false);
	return (rle_frame(pack->map + at, pack->map + next, dst));
}

bool	artpack_read_frame(const t_art_anim *anim, int frame, uint16_t *dst)
{
	const t_artpack	*pack;
	uint32_t		offset;

	pack = artpack_state();
	if (!anim || frame < 0 || frame >= anim->frames)
		return (false);
	if (anim->w != BOX || anim->h != BOX)
		return (false);
	if (anim->flags & ART_RLE)
		return (read_packed(pack, anim, frame, dst));
	offset = anim->offset + (uint32_t)frame * FB_BYTES;
	return (esp_partition_read(pack->part, offset, dst, FB_BYTES) == ESP_OK);
}
