#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "battery_internal.h"

static const uint16_t	g_rail_mv[RAIL_STEPS] = {3270, 3100, 2920, 2760, 2640};

static const char	*reason_name(esp_reset_reason_t why)
{
	switch (why)
	{
		case ESP_RST_POWERON:
			return ("power-on");
		case ESP_RST_SW:
			return ("software");
		case ESP_RST_PANIC:
			return ("crash");
		case ESP_RST_INT_WDT:
			return ("watchdog");
		case ESP_RST_TASK_WDT:
			return ("watchdog");
		case ESP_RST_WDT:
			return ("watchdog");
		case ESP_RST_DEEPSLEEP:
			return ("deep-sleep wake");
		case ESP_RST_BROWNOUT:
			return ("BROWNOUT");
		default :
			return ("other");
	}
}

static void	print_boot(esp_reset_reason_t why)
{
	printf("status: up %llus, booted by %s", esp_timer_get_time() / 1000000,
		reason_name(why));
	if (battery_state()->woke_from_low)
		printf(" (after low-battery sleep)");
	printf(", brownouts %lu\n", (unsigned long)battery_brownout_log()->count);
}

static void	print_rail(const t_battery *battery)
{
	int	now;
	int	i;

	now = battery->rail_now;
	if (now >= RAIL_STEPS)
		printf("rail: under %d mV LOW |", g_rail_mv[RAIL_STEPS - 1]);
	else if (battery->rail_low)
		printf("rail: over %d mV LOW |", g_rail_mv[now]);
	else
		printf("rail: over %d mV |", g_rail_mv[now]);
	for (i = 0; i < RAIL_STEPS; i++)
		printf(" >%d:%lu", g_rail_mv[i], (unsigned long)battery->rail_seen[i]);
	printf(" below:%lu\n", (unsigned long)battery->rail_seen[RAIL_STEPS]);
}

void	battery_status_task(void *arg)
{
	esp_reset_reason_t	why;

	why = (esp_reset_reason_t)(intptr_t)arg;
	while (true)
	{
		print_boot(why);
		print_rail(battery_state());
		vTaskDelay(pdMS_TO_TICKS(10000));
	}
}
