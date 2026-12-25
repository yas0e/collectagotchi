#include <stdio.h>
#include "esp_timer.h"
#include "ccc_ble_internal.h"

static void	log_heard(t_ccc_ble *ble, uint8_t creature)
{
	int64_t	now;

	ble->heard++;
	if (ble->last_rssi > ble->loudest)
		ble->loudest = ble->last_rssi;
	now = esp_timer_get_time();
	if (now - ble->log_us < 1000000)
		return ;
	printf("ble: badge %u heard %dx, loudest %d, avg %d (attach at %d)\n",
		creature, ble->heard, ble->loudest, ble->rssi_ema, RSSI_ATTACH);
	ble->log_us = now;
	ble->heard = 0;
	ble->loudest = -127;
}

static void	track_approach(t_ccc_ble *ble, uint8_t creature)
{
	if (ble->rssi_ema < RSSI_ATTACH)
	{
		if (ble->near_run > 0)
			ble->near_run--;
		return ;
	}
	ble->near_run++;
	if (ble->near_run < NEAR_SAMPLES)
		return ;
	ble->peer_creature = creature;
	ble->in_meeting = true;
	ble->meeting_pending = true;
	ble->near_run = 0;
}

static void	track_departure(t_ccc_ble *ble)
{
	if (ble->rssi_ema > RSSI_RELEASE)
	{
		ble->far_run = 0;
		return ;
	}
	ble->far_run++;
	if (ble->far_run < FAR_SAMPLES)
		return ;
	ble->in_meeting = false;
	ble->far_run = 0;
	ble->rssi_ema = 0;
}

void	ccc_ble_heard(t_ccc_ble *ble, uint8_t creature, int rssi)
{
	ble->last_rssi = rssi;
	ble->rssi_ema = ble->rssi_ema ? (ble->rssi_ema * 3 + rssi) / 4 : rssi;
	log_heard(ble, creature);
	if (!ble->in_meeting)
		track_approach(ble, creature);
	else
		track_departure(ble);
}

bool	ccc_ble_take_meeting(uint8_t *peer_creature)
{
	t_ccc_ble	*ble;

	ble = ccc_ble_state();
	if (!ble->meeting_pending)
		return (false);
	ble->meeting_pending = false;
	if (peer_creature)
		*peer_creature = ble->peer_creature;
	return (true);
}
