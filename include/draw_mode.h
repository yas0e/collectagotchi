#ifndef DRAW_MODE_H
# define DRAW_MODE_H

# include <stdbool.h>

void	draw_mode_request(void);
bool	draw_mode_requested(void);
void	draw_mode_run(const char *board_id);

#endif
