#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_sleep.h"
#include "esp_timer.h"
#include "hal/usb_serial_jtag_ll.h"
#include "battery_internal.h"

static const gpio_config_t	g_wake_cfg = {
	.pin_bit_mask = 1ULL << WAKE_PIN,
	.mode = GPIO_MODE_INPUT,
	.pull_up_en = GPIO_PULLUP_ENABLE,
};

bool	battery_on_usb(int wait_ms)
{
	int64_t	until;

	until = esp_timer_get_time() + wait_ms * 1000LL;
	usb_serial_jtag_ll_clr_intsts_mask(USB_SERIAL_JTAG_INTR_SOF);
	while (esp_timer_get_time() < until)
	{
		vTaskDelay(pdMS_TO_TICKS(10));
		if (usb_serial_jtag_ll_get_intraw_mask() & USB_SERIAL_JTAG_INTR_SOF)
			return (true);
	}
	return (false);
}

void	battery_sleep_until_charged(void)
{
	battery_sleep_marks()->low = true;
	gpio_config(&g_wake_cfg);
	esp_deep_sleep_enable_gpio_wakeup(1ULL << WAKE_PIN,
		ESP_GPIO_WAKEUP_GPIO_LOW);
	esp_sleep_enable_timer_wakeup(RECHECK_US);
	printf("battery low - sleeping, wakes on right button or USB\n");
	fflush(stdout);
	esp_deep_sleep_start();
}

void	battery_box_sleep(void)
{
	battery_sleep_marks()->box = true;
	gpio_config(&g_wake_cfg);
	vTaskDelay(pdMS_TO_TICKS(2));
	if (gpio_get_level(WAKE_PIN) == 0)
	{
		esp_sleep_enable_timer_wakeup(BOX_RECHECK_US);
		printf("boxed - sleeping, right button is held down, "
			"looking again in a minute\n");
	}
	else
	{
		esp_deep_sleep_enable_gpio_wakeup(1ULL << WAKE_PIN,
			ESP_GPIO_WAKEUP_GPIO_LOW);
		printf("boxed - sleeping, wakes on the right button\n");
	}
	fflush(stdout);
	esp_deep_sleep_start();
}
