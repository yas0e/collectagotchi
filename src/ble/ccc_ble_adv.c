#include <stdio.h>
#include <string.h>
#include "host/ble_hs.h"
#include "ccc_ble_internal.h"

static const struct ble_gap_adv_params	g_adv_params = {
	.conn_mode = BLE_GAP_CONN_MODE_NON,
	.disc_mode = BLE_GAP_DISC_MODE_GEN,
	.itvl_min = 160,
	.itvl_max = 240,
};

void	ccc_ble_start_adv(void)
{
	t_ccc_ble					*ble;
	struct ble_hs_adv_fields	fields;
	int							rc;

	ble = ccc_ble_state();
	memset(&fields, 0, sizeof(fields));
	fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;
	fields.mfg_data = ble->payload;
	fields.mfg_data_len = CCC_PAYLOAD_LEN;
	fields.name = (const uint8_t *)"CCC";
	fields.name_len = 3;
	fields.name_is_complete = 1;
	rc = ble_gap_adv_set_fields(&fields);
	if (rc)
	{
		printf("ble: adv fields rc=%d\n", rc);
		return ;
	}
	rc = ble_gap_adv_start(ble->own_addr_type, NULL, BLE_HS_FOREVER,
			&g_adv_params, NULL, NULL);
	if (rc)
		printf("ble: adv rc=%d\n", rc);
	else
		printf("ble: advertising\n");
}
