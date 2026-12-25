#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "hal/brownout_ll.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include "sdkconfig.h"
#include "battery_internal.h"

static bool	rail_under(int level)
{
	bool	under;

	REG_WRITE(RTC_CNTL_INT_ENA_W1TC_REG, RTC_CNTL_BROWN_OUT_INT_ENA_W1TC);
	brownout_ll_enable_flash_power_down(false);
	brownout_ll_enable_rf_power_down(false);
	brownout_ll_intr_clear();
	brownout_ll_set_threshold(level);
	vTaskDelay(pdMS_TO_TICKS(RAIL_LOOK_MS));
	under = (REG_READ(RTC_CNTL_INT_RAW_REG) & RTC_CNTL_BROWN_OUT_INT_RAW) != 0;
	brownout_ll_set_threshold(CONFIG_ESP_BROWNOUT_DET_LVL);
	vTaskDelay(pdMS_TO_TICKS(RAIL_SETTLE_MS));
	brownout_ll_intr_clear();
	brownout_ll_enable_flash_power_down(true);
	brownout_ll_enable_rf_power_down(true);
	REG_WRITE(RTC_CNTL_INT_ENA_W1TS_REG, RTC_CNTL_BROWN_OUT_INT_ENA_W1TS);
	return (under);
}

static int	rail_measure(void)
{
	int	step;

	step = 0;
	while (step < RAIL_STEPS && rail_under(RAIL_FIRST_LEVEL + step))
		step++;
	return (step);
}

void	battery_rail_task(void *arg)
{
	t_battery	*battery;
	int			step;
	int			run;

	(void)arg;
	battery = battery_state();
	run = 0;
	while (true)
	{
		vTaskDelay(pdMS_TO_TICKS(RAIL_EVERY_MS));
		step = rail_measure();
		battery->rail_now = step;
		battery->rail_seen[step]++;
		if ((step >= RAIL_LOW_STEP) == battery->rail_low)
			run = 0;
		else
			run++;
		if (run >= RAIL_RUN)
		{
			battery->rail_low = !battery->rail_low;
			run = 0;
		}
	}
}
