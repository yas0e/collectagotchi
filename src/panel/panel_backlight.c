#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "panel_internal.h"

static const gpio_config_t			g_bl_pin = {
	.pin_bit_mask = 1ULL << PIN_BL,
	.mode = GPIO_MODE_OUTPUT,
};

static const ledc_timer_config_t	g_bl_timer = {
	.speed_mode = LEDC_LOW_SPEED_MODE,
	.duty_resolution = LEDC_TIMER_8_BIT,
	.timer_num = LEDC_TIMER_0,
	.freq_hz = 20000,
	.clk_cfg = LEDC_AUTO_CLK,
};

static const ledc_channel_config_t	g_bl_channel = {
	.gpio_num = PIN_BL,
	.speed_mode = LEDC_LOW_SPEED_MODE,
	.channel = LEDC_CHANNEL_0,
	.timer_sel = LEDC_TIMER_0,
	.duty = 0,
};

static void	backlight_set(int duty)
{
	ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, duty);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
}

void	panel_backlight_pin_off(void)
{
	gpio_hold_dis(PIN_BL);
	gpio_config(&g_bl_pin);
	gpio_set_level(PIN_BL, 0);
}

void	panel_backlight_fade_in(void)
{
	int	duty;

	ledc_timer_config(&g_bl_timer);
	ledc_channel_config(&g_bl_channel);
	panel_state()->bl_lit = true;
	for (duty = 0; duty <= BL_MAX; duty += 3)
	{
		backlight_set(duty);
		vTaskDelay(pdMS_TO_TICKS(4));
	}
	backlight_set(BL_MAX);
}

void	panel_backlight_level(int duty)
{
	if (duty > BL_MAX)
		duty = BL_MAX;
	backlight_set(duty);
}

void	panel_backlight_on(int duty)
{
	ledc_channel_config_t	channel;

	gpio_hold_dis(PIN_BL);
	channel = g_bl_channel;
	channel.duty = duty;
	if (duty > BL_MAX)
		channel.duty = BL_MAX;
	ledc_channel_config(&channel);
	panel_state()->bl_lit = true;
}
