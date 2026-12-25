#include <stdio.h>
#include <string.h>
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"
#include "host/util/util.h"
#include "esp_bt.h"
#include "ccc_ble_internal.h"

t_ccc_ble	*ccc_ble_state(void)
{
	static t_ccc_ble	ble = {.loudest = -127};

	return (&ble);
}

static void	on_sync(void)
{
	t_ccc_ble	*ble;

	ble = ccc_ble_state();
	esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_ADV, BLE_TX_POWER);
	esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_SCAN, BLE_TX_POWER);
	esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_DEFAULT, BLE_TX_POWER);
	ble_hs_util_ensure_addr(0);
	if (ble_hs_id_infer_auto(0, &ble->own_addr_type) != 0)
		return ;
	ble->synced = true;
	if (ble->paused)
		return ;
	ccc_ble_start_adv();
	ccc_ble_start_scan();
}

static void	host_task(void *arg)
{
	(void)arg;
	nimble_port_run();
	nimble_port_freertos_deinit();
}

void	ccc_ble_start(uint8_t my_creature)
{
	const uint8_t	payload[CCC_PAYLOAD_LEN] = {
		CCC_COMPANY_ID & 0xFF, (CCC_COMPANY_ID >> 8) & 0xFF,
		'C', 'C', 'C', '!', CCC_PROTO_VER, my_creature};

	memcpy(ccc_ble_state()->payload, payload, CCC_PAYLOAD_LEN);
	if (nimble_port_init() != ESP_OK)
	{
		printf("ble: init failed\n");
		return ;
	}
	ble_hs_cfg.sync_cb = on_sync;
	nimble_port_freertos_init(host_task);
}

void	ccc_ble_set_active(bool on)
{
	t_ccc_ble	*ble;

	ble = ccc_ble_state();
	ble->paused = !on;
	if (!ble->synced)
		return ;
	if (on)
	{
		ccc_ble_start_adv();
		ccc_ble_start_scan();
		return ;
	}
	ble_gap_adv_stop();
	ble_gap_disc_cancel();
	ble->in_meeting = false;
	ble->near_run = 0;
	ble->far_run = 0;
	ble->rssi_ema = 0;
	printf("ble: paused\n");
}
