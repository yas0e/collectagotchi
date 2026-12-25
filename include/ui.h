#ifndef UI_H
# define UI_H

# include <stdint.h>
# include <stdbool.h>
# include "text.h"

# define UI_BLACK 0x0000
# define UI_WHITE 0xFFFF // 255, 255, 255
# define UI_PAPER 0x5EEF // 235, 235, 245
# define UI_GOLD 0x86FE // 255, 210, 50
# define UI_GREY 0x1284 // 130, 130, 145
# define UI_SILVER 0xB494 // 150, 150, 165
# define UI_DIM 0xD07B // 120, 120, 135
# define UI_PINK 0x76FB // 255, 110, 180
# define UI_RED 0xC8FA // 255, 90, 70
# define UI_GREEN 0xF47F // 120, 255, 160
# define UI_SKY 0x5F7E // 120, 200, 255
# define UI_NIGHT 0xBF95 // 150, 180, 255

typedef struct s_note
{
	const char	*line1;
	const char	*line2;
}	t_note;

void	ui_text(uint16_t *buf, t_point at, const char *s, t_ink ink);
void	ui_centered(uint16_t *buf, int y, const char *s, t_ink ink);
void	ui_card_number(uint16_t *buf, const char *label, int total);
void	ui_unlock_screen(uint16_t *buf, const char *label, const t_note *how,
			bool multi);

#endif
