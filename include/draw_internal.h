#ifndef DRAW_INTERNAL_H
# define DRAW_INTERNAL_H

# include <stdint.h>
# include "esp_http_server.h"
# include "draw_mode.h"

# define DRAW_MAGIC 0xD2A3C0DEu
# define IDLE_EXIT_US 300000000
# define SAVED_NOTE_US 1500000
# define HEAP_LOG_US 10000000
# define SAVE_GAP_US 500000
# define PRO_SAVE_GAP_US 2000000
# define IO_TIMEOUT_S 3
# define AP_TX_POWER 34
# define DNS_PACKET_MAX 300

typedef struct s_draw_session
{
	volatile int64_t	last_activity;
	volatile bool		saved;
}	t_draw_session;

typedef struct s_draw_screen
{
	bool	live;
	int		frame;
	int		fb_cur;
	int64_t	frame_mark;
	int64_t	note_until;
	int64_t	heap_mark;
}	t_draw_screen;

t_draw_session	*draw_session(void);
void			draw_make_password(char *out);
void			draw_start_network(const char *ssid, const char *password);
void			draw_http_start(void);
const char		*draw_stored(int *len);
esp_err_t		draw_post_save(httpd_req_t *req);
void			draw_dns_task(void *arg);
void			draw_log_heap(void);
void			draw_screen_start(t_draw_screen *screen, const char *ssid,
					const char *password);
void			draw_screen_step(t_draw_screen *screen, int64_t now);

#endif
