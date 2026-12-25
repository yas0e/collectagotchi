#ifndef TEXT_H
# define TEXT_H

# include <stdint.h>

# define TEXT_GLYPH_H 7
# define TEXT_GLYPH_W 5

typedef struct s_point
{
	int	x;
	int	y;
}	t_point;

typedef struct s_ink
{
	int			scale;
	uint16_t	colour;
}	t_ink;

void	text_draw(uint16_t *buf, t_point at, const char *s, t_ink ink);
int		text_width(const char *s, int scale);

#endif
