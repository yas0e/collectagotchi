#ifndef BATTERY_INTERNAL_H
# define BATTERY_INTERNAL_H

# include <stdint.h>
# include "battery.h"

// The right case button
# define WAKE_PIN 5

# define RECHECK_US 300000000ULL
# define BOX_RECHECK_US 60000000ULL
# define USB_WAIT_MS 1500

# define RTC_MAGIC 0xC3BA77E7u

// The rail meter
# define RAIL_STEPS 5
# define RAIL_FIRST_LEVEL 2
# define RAIL_LOW_STEP 2
# define RAIL_RUN 5
# define RAIL_EVERY_MS 2000
# define RAIL_LOOK_MS 10
# define RAIL_SETTLE_MS 2

typedef struct s_battery
{
	volatile int	rail_now;
	volatile bool	rail_low;
	uint32_t		rail_seen[RAIL_STEPS + 1];
	bool			woke_from_low;
}	t_battery;

typedef struct s_brownout_log
{
	uint32_t	magic;
	uint32_t	tries;
	uint32_t	count;
}	t_brownout_log;

typedef struct s_sleep_marks
{
	bool	low;
	bool	box;
}	t_sleep_marks;

t_battery		*battery_state(void);
t_brownout_log	*battery_brownout_log(void);
t_sleep_marks	*battery_sleep_marks(void);
void			battery_sleep_until_charged(void);
void			battery_rail_task(void *arg);
void			battery_status_task(void *arg);

#endif
