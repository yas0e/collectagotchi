#ifndef CUSTOM_H
# define CUSTOM_H

# include <stdint.h>
# include <stdbool.h>

# define CUSTOM_N 24
# define CUSTOM_COLOURS 16

# define CUSTOM_PALETTE_LEN 96
# define CUSTOM_GRID_LEN 576
# define CUSTOM_HEX_LEN 672

# define CUSTOM_PRO_N 48
# define CUSTOM_PRO_HEAD 4
# define CUSTOM_PRO_CELLS 2304
# define CUSTOM_PRO_LEN 4612
# define CUSTOM_STILL 0x01

# define CUSTOM_MAX_LEN 4612

# define CUSTOM_FRAMES 12
# define CUSTOM_FRAME_MS 70
# define CUSTOM_STILL_MS 1000

bool	custom_check(const char *data, int len);
bool	custom_set(const char *data, int len);
bool	custom_have(void);
int		custom_frame_ms(void);
void	custom_render(uint16_t *buf, int frame);
bool	custom_load(void);
bool	custom_store(const char *data, int len);
int		custom_read(char *out, int size);

#endif
