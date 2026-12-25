#include "esp_timer.h"
#include "custom.h"
#include "draw_internal.h"

static esp_err_t	get_page(httpd_req_t *req)
{
	extern const char	_binary_draw_html_start[];
	extern const char	_binary_draw_html_end[];

	draw_session()->last_activity = esp_timer_get_time();
	httpd_resp_set_type(req, "text/html; charset=utf-8");
	httpd_resp_set_hdr(req, "Cache-Control", "no-store");
	return (httpd_resp_send(req, _binary_draw_html_start,
			_binary_draw_html_end - _binary_draw_html_start));
}

const char	*draw_stored(int *len)
{
	static char	stored[CUSTOM_MAX_LEN + 1];

	*len = custom_read(stored, sizeof(stored));
	return (stored);
}

static esp_err_t	get_sprite(httpd_req_t *req)
{
	const char	*stored;
	const char	*type;
	int			len;

	draw_session()->last_activity = esp_timer_get_time();
	stored = draw_stored(&len);
	httpd_resp_set_hdr(req, "Cache-Control", "no-store");
	if (len <= 0)
	{
		httpd_resp_set_status(req, "204 No Content");
		return (httpd_resp_send(req, NULL, 0));
	}
	type = (len == CUSTOM_PRO_LEN) ? "application/octet-stream" : "text/plain";
	httpd_resp_set_type(req, type);
	return (httpd_resp_send(req, stored, len));
}

static esp_err_t	redirect_home(httpd_req_t *req, httpd_err_code_t err)
{
	(void)err;
	draw_session()->last_activity = esp_timer_get_time();
	httpd_resp_set_status(req, "302 Found");
	httpd_resp_set_hdr(req, "Location", "http://192.168.4.1/");
	httpd_resp_set_hdr(req, "Cache-Control", "no-store");
	return (httpd_resp_send(req, NULL, 0));
}

static const httpd_uri_t	g_routes[3] = {
{.uri = "/", .method = HTTP_GET, .handler = get_page},
{.uri = "/sprite", .method = HTTP_GET, .handler = get_sprite},
{.uri = "/save", .method = HTTP_POST, .handler = draw_post_save},
};

void	draw_http_start(void)
{
	httpd_config_t	cfg;
	httpd_handle_t	server;
	int				i;

	cfg = (httpd_config_t)HTTPD_DEFAULT_CONFIG();
	cfg.max_open_sockets = 4;
	cfg.lru_purge_enable = true;
	cfg.stack_size = 6144;
	cfg.recv_wait_timeout = IO_TIMEOUT_S;
	cfg.send_wait_timeout = IO_TIMEOUT_S;
	ESP_ERROR_CHECK(httpd_start(&server, &cfg));
	for (i = 0; i < 3; i++)
		httpd_register_uri_handler(server, &g_routes[i]);
	httpd_register_err_handler(server, HTTPD_404_NOT_FOUND, redirect_home);
}
