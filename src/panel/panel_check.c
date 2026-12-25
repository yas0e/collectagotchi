#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"
#include "esp_lcd_panel_io.h"
#include "esp_timer.h"
#include "hal/usb_serial_jtag_ll.h"
#include "panel_internal.h"

static int	usb_vote(void)
{
	bool	sof;

	sof = usb_serial_jtag_ll_get_intraw_mask() & USB_SERIAL_JTAG_INTR_SOF;
	usb_serial_jtag_ll_clr_intsts_mask(USB_SERIAL_JTAG_INTR_SOF);
	return (sof);
}

static void	panel_reset_for_usb(t_panel *p, int64_t now, int plugged)
{
	uint32_t	duty;

	if (plugged)
		printf("panel: USB in - resetting the screen\n");
	else
		printf("panel: USB out - resetting the screen\n");
	if (!p->bl_lit)
	{
		panel_setup();
		return ;
	}
	duty = ledc_get_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
	panel_backlight_level(0);
	panel_setup();
	p->next_refresh = now + REFRESH_US;
	p->restore_duty = (int)duty;
}

static bool	panel_poll_usb(t_panel *p, int64_t now)
{
	bool	was_known;
	int		vote;

	p->next_poll = now + USB_POLL_US;
	vote = usb_vote();
	if (vote != p->usb_seen || vote == p->usb)
	{
		p->usb_seen = vote;
		return (false);
	}
	was_known = p->usb >= 0;
	p->usb = vote;
	if (was_known)
		panel_reset_for_usb(p, now, vote);
	return (was_known);
}

static void	panel_refresh(t_panel *p, int64_t now)
{
	p->next_refresh = now + REFRESH_US;
	esp_lcd_panel_io_tx_param(p->io, ST7789_SLPOUT, NULL, 0);
	vTaskDelay(pdMS_TO_TICKS(5));
	esp_lcd_panel_io_tx_param(p->io, ST7789_COLMOD, (uint8_t []){0x55}, 1);
	panel_regs();
}

void	panel_check(void)
{
	t_panel	*p;
	int64_t	now;

	p = panel_state();
	now = esp_timer_get_time();
	if (p->asleep)
		return ;
	if (now >= p->next_poll && panel_poll_usb(p, now))
		return ;
	if (now >= p->next_refresh)
		panel_refresh(p, now);
}
