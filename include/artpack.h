#ifndef ARTPACK_H
# define ARTPACK_H

# include <stdint.h>
# include <stdbool.h>

# define ART_HIDDEN 0x0001
# define ART_VIA_MORSE 0x0002
# define ART_VIA_BLE 0x0004
# define ART_RLE 0x0008

typedef struct s_art_anim
{
	char		label[16];
	uint16_t	w;
	uint16_t	h;
	uint16_t	frames;
	uint16_t	frame_ms;
	uint16_t	flags;
	uint16_t	reserved;
	uint32_t	offset;
}	t_art_anim;

bool				artpack_open(void);
int					artpack_count(void);
const t_art_anim	*artpack_get(int index);

int					artpack_visible(int *out, int max);

int					artpack_find_flag(uint16_t flag);
int					artpack_find_label(int number);
bool				artpack_read_frame(const t_art_anim *anim, int frame,
						uint16_t *dst);

#endif
