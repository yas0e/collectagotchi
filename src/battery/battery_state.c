#include "esp_attr.h"
#include "battery_internal.h"

t_battery	*battery_state(void)
{
	static t_battery	battery;

	return (&battery);
}

t_brownout_log	*battery_brownout_log(void)
{
	static RTC_NOINIT_ATTR t_brownout_log	record;

	return (&record);
}

t_sleep_marks	*battery_sleep_marks(void)
{
	static RTC_DATA_ATTR t_sleep_marks	marks;

	return (&marks);
}

bool	battery_low(void)
{
	return (battery_state()->rail_low);
}
