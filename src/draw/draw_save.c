#include <stdio.h>
#include <string.h>
#include "esp_timer.h"
#include "custom.h"
#include "draw_internal.h"

t_draw_session	*draw_session(void)
{
	static t_draw_session	session;

	return (&session);
}

static bool	recv_drawing(httpd_req_t *req, char *data, int len)
{
	int	got;
	int	stalls;
	int	n;

	got = 0;
	stalls = 0;
	while (got < len)
	{
		n = httpd_req_recv(req, data + got, len - got);
		if (n == HTTPD_SOCK_ERR_TIMEOUT && ++stalls < 2)
			continue ;
		if (n <= 0)
			return (false);
		got += n;
	}
	return (true);
}

static bool	save_too_soon(int64_t now, int len)
{
	static int64_t	last_save;
	int64_t			gap;

	gap = (len == CUSTOM_PRO_LEN) ? PRO_SAVE_GAP_US : SAVE_GAP_US;
	if (last_save && now - last_save < gap)
		return (true);
	last_save = now;
	return (false);
}

static bool	store_drawing(const char *data, int len)
{
	const char	*had;
	int			had_len;
	bool		same;

	had = draw_stored(&had_len);
	same = had_len == len && memcmp(had, data, len) == 0;
	if (!same && !custom_store(data, len))
		return (false);
	draw_session()->saved = true;
	printf("draw: %s\n", same ? "same creature again" : "saved a new creature");
	return (true);
}

esp_err_t	draw_post_save(httpd_req_t *req)
{
	static char	data[CUSTOM_MAX_LEN];
	int64_t		now;
	int			len;

	now = esp_timer_get_time();
	draw_session()->last_activity = now;
	len = (int)req->content_len;
	if (len != CUSTOM_HEX_LEN && len != CUSTOM_PRO_LEN)
	{
		httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "not a drawing's size");
		return (ESP_FAIL);
	}
	if (!recv_drawing(req, data, len))
		return (ESP_FAIL);
	if (save_too_soon(now, len))
	{
		httpd_resp_set_status(req, "429 Too Many Requests");
		return (httpd_resp_sendstr(req, "slow down"));
	}
	if (!store_drawing(data, len))
		return (httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST,
				"not a drawing"));
	httpd_resp_set_type(req, "text/plain");
	return (httpd_resp_sendstr(req, "ok"));
}
