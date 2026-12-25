#ifndef ARTPACK_INTERNAL_H
# define ARTPACK_INTERNAL_H

# include "esp_partition.h"
# include "artpack.h"

# define ARTPACK_MAGIC 0x50545241u
# define ARTPACK_VERSION 3
# define ARTPACK_OLD_VERSION 2
# define MAX_ANIMS 32

# define RLE_REPEAT 0x8000
# define RLE_COUNT 0x7FFF

typedef struct __attribute__((packed)) s_artpack_header
{
	uint32_t	magic;
	uint16_t	version;
	uint16_t	count;
	uint32_t	reserved;
}	t_artpack_header;

typedef struct s_artpack
{
	const esp_partition_t	*part;
	const uint8_t			*map;
	t_art_anim				anims[MAX_ANIMS];
	int						count;
}	t_artpack;

t_artpack	*artpack_state(void);

#endif
