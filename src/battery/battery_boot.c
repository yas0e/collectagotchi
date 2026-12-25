#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_sleep.h"
#include "panel.h"
#include "ui.h"
#include "battery_internal.h"

static void	show_charge_me(void)
{
	uint16_t	*buf;

	panel_init();
	buf = panel_fb(0);
	memset(buf, 0, FB_BYTES);
	ui_centered(buf, 36, "PLEASE", (t_ink){2, UI_RED});
	ui_centered(buf, 59, "CHARGE ME", (t_ink){2, UI_RED});
	ui_centered(buf, 87, "BATTERY LOW", (t_ink){1, UI_GREY});
	panel_blit(buf);
	panel_backlight_fade_in();
	panel_backlight_level(60);
	vTaskDelay(pdMS_TO_TICKS(3000));
	panel_sleep();
}

static void	boot_after_brownout(void)
{
	t_brownout_log	*record;

	record = battery_brownout_log();
	record->count++;
	record->tries++;
	if (record->tries <= 2)
		show_charge_me();
	else
		panel_backlight_hold_off();
	record->tries = 0;
	battery_sleep_until_charged();
}

static void	boot_after_deep_sleep(void)
{
	const t_sleep_marks	*marks;
	bool				by_timer;

	marks = battery_sleep_marks();
	by_timer = esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_TIMER;
	if (marks->box && by_timer)
		battery_box_sleep();
	if (!marks->low)
		return ;
	if (by_timer && !battery_on_usb(USB_WAIT_MS))
		battery_sleep_until_charged();
	printf("woken after low battery - starting normally\n");
	battery_state()->woke_from_low = true;
}

void	battery_boot_check(void)
{
	t_brownout_log		*record;
	t_sleep_marks		*marks;
	esp_reset_reason_t	why;

	record = battery_brownout_log();
	if (record->magic != RTC_MAGIC)
		*record = (t_brownout_log){.magic = RTC_MAGIC};
	marks = battery_sleep_marks();
	why = esp_reset_reason();
	if (why == ESP_RST_BROWNOUT)
		boot_after_brownout();
	record->tries = 0;
	if (why == ESP_RST_DEEPSLEEP)
		boot_after_deep_sleep();
	marks->box = false;
	marks->low = false;
	xTaskCreate(battery_rail_task, "rail", 2048, NULL, 1, NULL);
	xTaskCreate(battery_status_task, "status", 2048, (void *)why, 1, NULL);
}
