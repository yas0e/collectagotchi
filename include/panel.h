#ifndef PANEL_H
# define PANEL_H

# include <stdint.h>
# include <stdbool.h>

# define SCR_W 240
# define SCR_H 240
# define BOX 120
# define BOX_SCALE 2
# define FB_PIXELS 14400
# define FB_BYTES 28800
# define BTN_LONG_MS 1000

typedef enum e_btn_event
{
	BTN_NONE = 0,
	BTN_RIGHT,
	BTN_LEFT,
	BTN_RIGHT_LONG,
	BTN_LEFT_LONG,
}	t_btn_event;

void		panel_init(void);

uint16_t	*panel_fb(int index);
uint16_t	panel_rgb(int r, int g, int b);
void		panel_blit(uint16_t *buf);
void		panel_clear(void);
t_btn_event	panel_button_event(void);
bool		panel_any_button_down(void);
bool		panel_inside_button_down(void);
void		panel_buttons_wake_enable(bool on);
void		panel_backlight_fade_in(void);
void		panel_backlight_level(int duty);
void		panel_backlight_on(int duty);
void		panel_backlight_hold_off(void);
void		panel_sleep(void);
void		panel_wake(void);

#endif
