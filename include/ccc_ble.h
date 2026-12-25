#ifndef CCC_BLE_H
# define CCC_BLE_H

# include <stdint.h>
# include <stdbool.h>

# define CCC_COMPANY_ID 0xFFFF
# define CCC_PROTO_VER 1
# define CCC_PAYLOAD_LEN 8

void	ccc_ble_start(uint8_t my_creature);
void	ccc_ble_set_active(bool on);
bool	ccc_ble_take_meeting(uint8_t *peer_creature);

#endif
