#include <stdio.h>
#include <string.h>
#include "host/ble_hs.h"
#include "ccc_ble_internal.h"

static const struct ble_gap_disc_params	g_scan_params = {
	.itvl = BLE_SCAN_INTERVAL,
	.window = BLE_SCAN_WINDOW,
	.passive = 1,
	.filter_duplicates = 0,
};

static bool	payload_is_ours(const uint8_t *m)
{
	return (memcmp(m, ccc_ble_state()->payload, CCC_PAYLOAD_LEN - 1) == 0);
}

static bool	find_payload(const uint8_t *data, uint8_t len, uint8_t *creature)
{
	uint8_t	field_len;
	int		i;

	for (i = 0; i + 1 < len; i += 1 + field_len)
	{
		field_len = data[i];
		if (field_len == 0 || i + 1 + field_len > len)
			return (false);
		if (data[i + 1] == BLE_HS_ADV_TYPE_MFG_DATA
			&& field_len >= 1 + CCC_PAYLOAD_LEN
			&& payload_is_ours(&data[i + 2]))
		{
			*creature = data[i + 2 + CCC_PAYLOAD_LEN - 1];
			return (true);
		}
	}
	return (false);
}

static int	gap_event(struct ble_gap_event *ev, void *arg)
{
	uint8_t	creature;

	(void)arg;
	if (ev->type != BLE_GAP_EVENT_DISC)
		return (0);
	if (!find_payload(ev->disc.data, ev->disc.length_data, &creature))
		return (0);
	ccc_ble_heard(ccc_ble_state(), creature, ev->disc.rssi);
	return (0);
}

void	ccc_ble_start_scan(void)
{
	int	rc;

	rc = ble_gap_disc(ccc_ble_state()->own_addr_type, BLE_HS_FOREVER,
			&g_scan_params, gap_event, NULL);
	if (rc)
		printf("ble: scan rc=%d\n", rc);
	else
		printf("ble: scanning\n");
}
