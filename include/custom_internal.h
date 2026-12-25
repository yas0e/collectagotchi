#ifndef CUSTOM_INTERNAL_H
# define CUSTOM_INTERNAL_H

# include "custom.h"

# define CUSTOM_BLACK 0x2000
# define CUSTOM_SHADOW 0xC318

typedef struct s_box
{
	int	x0;
	int	y0;
	int	x1;
	int	y1;
}	t_box;

typedef struct s_custom
{
	bool		have;
	bool		still;
	int			n;
	uint16_t	px[CUSTOM_PRO_CELLS];
	t_box		box;
}	t_custom;

typedef struct s_bounce
{
	float	up;
	float	down;
	int		cw;
	int		ch;
	int		cell;
	int		w;
	int		h;
	int		left;
	int		top;
	int		ground;
}	t_bounce;

t_custom	*custom_state(void);
int			custom_hexval(char c);
void		custom_bounce(const t_custom *c, int frame, t_bounce *b);

#endif
