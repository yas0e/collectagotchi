#include <stdio.h>
#include "driver/gpio.h"
#include "esp_sleep.h"
#include "esp_timer.h"
#include "panel_internal.h"

static const t_button	g_buttons[BUTTON_COUNT] = {
{PIN_BTN_LEFT, BTN_LEFT, BTN_LEFT_LONG},
{PIN_BTN_BOOT, BTN_LEFT, BTN_LEFT_LONG},
{PIN_BTN_RIGHT, BTN_RIGHT, BTN_RIGHT_LONG},
};

static int				g_prev[BUTTON_COUNT] = {1, 1, 1};
static int64_t			g_down[BUTTON_COUNT];

static t_btn_event	button_released(const t_button *button, int64_t held_ms)
{
	t_btn_event	ev;

	if (held_ms < DEBOUNCE_MS)
		return (BTN_NONE);
	ev = button->tap;
	if (held_ms >= BTN_LONG_MS)
		ev = button->lng;
	printf("btn: gpio %d held %lld ms -> ev %d\n", button->pin, held_ms, ev);
	return (ev);
}

t_btn_event	panel_button_event(void)
{
	t_btn_event	ev;
	int64_t		now;
	int			level;
	int			i;

	now = esp_timer_get_time();
	ev = BTN_NONE;
	for (i = 0; i < BUTTON_COUNT; i++)
	{
		level = gpio_get_level(g_buttons[i].pin);
		if (!g_prev[i] && level && ev != BTN_NONE)
			continue ;
		if (g_prev[i] && !level)
			g_down[i] = now;
		else if (!g_prev[i] && level)
			ev = button_released(&g_buttons[i], (now - g_down[i]) / 1000);
		g_prev[i] = level;
	}
	return (ev);
}

void	panel_buttons_wake_enable(bool on)
{
	int	pin;
	int	i;

	for (i = 0; i < BUTTON_COUNT; i++)
	{
		pin = g_buttons[i].pin;
		if (on)
		{
			gpio_sleep_set_direction(pin, GPIO_MODE_INPUT);
			gpio_sleep_set_pull_mode(pin, GPIO_PULLUP_ONLY);
			gpio_wakeup_enable(pin, GPIO_INTR_LOW_LEVEL);
		}
		else
			gpio_wakeup_disable(pin);
	}
	if (on)
		esp_sleep_enable_gpio_wakeup();
}

bool	panel_inside_button_down(void)
{
	return (!gpio_get_level(PIN_BTN_BOOT));
}

bool	panel_any_button_down(void)
{
	int	i;

	for (i = 0; i < BUTTON_COUNT; i++)
	{
		if (!gpio_get_level(g_buttons[i].pin))
			return (true);
	}
	return (false);
}
