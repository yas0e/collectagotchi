#include <stdio.h>
#include "artpack_internal.h"

_Static_assert(sizeof(t_art_anim) == 32, "t_art_anim must stay 32 bytes");
_Static_assert(sizeof(t_artpack_header) == 12, "the header must stay 12 bytes");

t_artpack	*artpack_state(void)
{
	static t_artpack	pack;

	return (&pack);
}

static bool	read_header(const t_artpack *pack, t_artpack_header *hdr)
{
	if (esp_partition_read(pack->part, 0, hdr, sizeof(*hdr)) != ESP_OK)
		return (false);
	if (hdr->magic != ARTPACK_MAGIC)
	{
		printf("artpack: partition empty or not a pack\n");
		return (false);
	}
	if (hdr->version != ARTPACK_OLD_VERSION && hdr->version != ARTPACK_VERSION)
	{
		printf("artpack: version %u, this firmware speaks %u\n",
			hdr->version, ARTPACK_VERSION);
		return (false);
	}
	return (true);
}

static bool	map_packed(t_artpack *pack)
{
	esp_partition_mmap_handle_t	handle;
	const void					*map;
	int							i;

	i = 0;
	while (i < pack->count && !(pack->anims[i].flags & ART_RLE))
		i++;
	if (i == pack->count)
		return (true);
	if (esp_partition_mmap(pack->part, 0, pack->part->size,
			ESP_PARTITION_MMAP_DATA, &map, &handle) != ESP_OK)
	{
		printf("artpack: could not map the art partition\n");
		return (false);
	}
	pack->map = map;
	return (true);
}

static void	print_table(const t_artpack *pack)
{
	const t_art_anim	*anim;
	int					i;

	printf("artpack: %d animations\n", pack->count);
	for (i = 0; i < pack->count; i++)
	{
		anim = &pack->anims[i];
		printf("  %-6s %ux%u  %u frames  %u ms%s\n", anim->label,
			anim->w, anim->h, anim->frames, anim->frame_ms,
			(anim->flags & ART_HIDDEN) ? "  [hidden]" : "");
	}
}

bool	artpack_open(void)
{
	t_artpack			*pack;
	t_artpack_header	hdr;

	pack = artpack_state();
	pack->part = esp_partition_find_first(ESP_PARTITION_TYPE_DATA,
			ESP_PARTITION_SUBTYPE_ANY, "art");
	if (!pack->part)
	{
		printf("artpack: no 'art' partition in the table\n");
		return (false);
	}
	if (!read_header(pack, &hdr))
		return (false);
	pack->count = hdr.count;
	if (pack->count > MAX_ANIMS)
		pack->count = MAX_ANIMS;
	if (esp_partition_read(pack->part, sizeof(hdr), pack->anims,
			pack->count * sizeof(t_art_anim)) != ESP_OK)
		return (false);
	if (!map_packed(pack))
		return (false);
	print_table(pack);
	return (pack->count > 0);
}
