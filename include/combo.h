#ifndef COMBO_H
# define COMBO_H

# include <stdbool.h>
# include <stdint.h>

// "CCC" in Morse
# define COMBO_PATTERN "-.-.-.-.-.-."

void	combo_reset(void);
bool	combo_feed(char symbol, int64_t now_us);

#endif
