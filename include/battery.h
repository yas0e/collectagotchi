#ifndef BATTERY_H
# define BATTERY_H

# include <stdbool.h>

void	battery_boot_check(void);
bool	battery_on_usb(int wait_ms);
bool	battery_low(void);
void	battery_box_sleep(void);

#endif
