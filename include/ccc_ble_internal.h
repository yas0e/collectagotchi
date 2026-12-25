#ifndef CCC_BLE_INTERNAL_H
# define CCC_BLE_INTERNAL_H

# include "ccc_ble.h"

# define RSSI_ATTACH -50
# define RSSI_RELEASE -62
# define NEAR_SAMPLES 8
# define FAR_SAMPLES 20

# define BLE_SCAN_INTERVAL 0x0060
# define BLE_SCAN_WINDOW 0x0060

# define BLE_TX_POWER ESP_PWR_LVL_P3

typedef struct s_ccc_ble
{
	volatile bool		meeting_pending;
	volatile bool		in_meeting;
	volatile int		last_rssi;
	volatile uint8_t	peer_creature;
	volatile bool		synced;
	volatile bool		paused;
	int					near_run;
	int					far_run;
	int					rssi_ema;
	uint8_t				own_addr_type;
	uint8_t				payload[CCC_PAYLOAD_LEN];
	int64_t				log_us;
	int					heard;
	int					loudest;
}	t_ccc_ble;

t_ccc_ble	*ccc_ble_state(void);
void		ccc_ble_start_adv(void);
void		ccc_ble_start_scan(void);
void		ccc_ble_heard(t_ccc_ble *ble, uint8_t creature, int rssi);

#endif
