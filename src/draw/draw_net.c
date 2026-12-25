#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "esp_mac.h"
#include "esp_timer.h"
#include "esp_random.h"
#include "bootloader_random.h"
#include "draw_internal.h"

static void	on_wifi(void *arg, esp_event_base_t base, int32_t id, void *data)
{
	(void)arg;
	(void)base;
	(void)data;
	if (id != WIFI_EVENT_AP_STACONNECTED)
		return ;
	draw_session()->last_activity = esp_timer_get_time();
	printf("draw: a phone joined\n");
}

void	draw_make_password(char *out)
{
	int	i;

	bootloader_random_enable();
	for (i = 0; i < 8; i++)
		out[i] = (char)('0' + esp_random() % 10);
	out[8] = 0;
	bootloader_random_disable();
}

static void	ap_config(wifi_config_t *ap, const char *ssid, const char *password)
{
	static const uint8_t	channels[3] = {1, 6, 11};
	uint8_t					mac[6];

	memset(mac, 0, sizeof(mac));
	esp_efuse_mac_get_default(mac);
	memset(ap, 0, sizeof(*ap));
	ap->ap.channel = channels[mac[5] % 3];
	ap->ap.authmode = WIFI_AUTH_WPA2_PSK;
	ap->ap.max_connection = 1;
	ap->ap.pmf_cfg.capable = true;
	ap->ap.pmf_cfg.required = false;
	ap->ap.ssid_len = (uint8_t)snprintf((char *)ap->ap.ssid,
			sizeof(ap->ap.ssid), "%s", ssid);
	snprintf((char *)ap->ap.password, sizeof(ap->ap.password), "%s", password);
}

static void	start_ap(const char *ssid, const char *password)
{
	const wifi_init_config_t	init = WIFI_INIT_CONFIG_DEFAULT();
	wifi_config_t				ap;

	ESP_ERROR_CHECK(esp_wifi_init(&init));
	esp_wifi_set_storage(WIFI_STORAGE_RAM);
	esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_wifi, NULL);
	ap_config(&ap, ssid, password);
	ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
	ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &ap));
	ESP_ERROR_CHECK(esp_wifi_start());
	esp_wifi_set_max_tx_power(AP_TX_POWER);
	esp_wifi_set_inactive_time(WIFI_IF_AP, 30);
}

void	draw_start_network(const char *ssid, const char *password)
{
	ESP_ERROR_CHECK(esp_netif_init());
	ESP_ERROR_CHECK(esp_event_loop_create_default());
	esp_netif_create_default_wifi_ap();
	start_ap(ssid, password);
	draw_http_start();
	xTaskCreate(draw_dns_task, "dns", 3072, NULL, 4, NULL);
}
