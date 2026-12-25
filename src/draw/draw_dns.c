#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lwip/sockets.h"
#include "draw_internal.h"

static const uint8_t	g_dns_answer[16] = {0xC0, 0x0C, 0, 1, 0, 1,
	0, 0, 0, 30, 0, 4, 192, 168, 4, 1};

static int	dns_question_end(const uint8_t *pkt, int n)
{
	int	q;

	q = 12;
	while (q < n && pkt[q])
	{
		if (pkt[q] > 63)
			return (0);
		q += pkt[q] + 1;
	}
	if (q + 5 > n)
		return (0);
	return (q + 5);
}

static int	dns_reply(uint8_t *pkt, int n, int cap)
{
	int	end;
	int	qtype;

	if (n < 17 || n > cap)
		return (0);
	if ((pkt[2] & 0xF8) || pkt[4] != 0 || pkt[5] != 1)
		return (0);
	end = dns_question_end(pkt, n);
	if (end == 0)
		return (0);
	qtype = (pkt[end - 4] << 8) | pkt[end - 3];
	pkt[2] = 0x84 | (pkt[2] & 0x01);
	pkt[3] = 0x00;
	memset(pkt + 6, 0, 6);
	if (qtype == 1 && end + (int) sizeof(g_dns_answer) <= cap)
	{
		memcpy(pkt + end, g_dns_answer, sizeof(g_dns_answer));
		end += sizeof(g_dns_answer);
		pkt[7] = 1;
	}
	return (end);
}

static int	dns_open(void)
{
	struct sockaddr_in	me;
	int					sock;

	memset(&me, 0, sizeof(me));
	me.sin_family = AF_INET;
	me.sin_port = htons(53);
	me.sin_addr.s_addr = htonl(INADDR_ANY);
	sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (sock < 0 || bind(sock, (struct sockaddr *)&me, sizeof(me)) < 0)
		return (-1);
	return (sock);
}

void	draw_dns_task(void *arg)
{
	static uint8_t		pkt[DNS_PACKET_MAX];
	struct sockaddr_in	from;
	socklen_t			from_len;
	int					sock;
	int					n;

	(void)arg;
	sock = dns_open();
	if (sock < 0)
	{
		printf("draw: dns could not start\n");
		vTaskDelete(NULL);
	}
	while (true)
	{
		from_len = sizeof(from);
		n = recvfrom(sock, pkt, sizeof(pkt), 0, (struct sockaddr *)&from,
				&from_len);
		n = dns_reply(pkt, n, sizeof(pkt));
		if (n > 0)
			sendto(sock, pkt, n, 0, (struct sockaddr *)&from, from_len);
	}
}
