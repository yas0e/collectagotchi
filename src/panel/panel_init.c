#include <string.h>
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_heap_caps.h"
#include "esp_attr.h"
#include "esp_err.h"
#include "panel_internal.h"

_Static_assert(BOX * BOX_SCALE == SCR_W && BOX * BOX_SCALE == SCR_H,
	"the art box must fill the panel exactly");
_Static_assert(SCR_H % STRIP_ROWS == 0, "strips must tile the panel");
_Static_assert(FB_PIXELS == BOX * BOX && FB_BYTES == FB_PIXELS * 2,
	"FB_PIXELS and FB_BYTES must follow BOX");
_Static_assert(STRIP_BYTES == SCR_W * STRIP_ROWS * 2,
	"STRIP_BYTES must follow STRIP_ROWS");

static bool IRAM_ATTR	on_strip_done(esp_lcd_panel_io_handle_t io,
	esp_lcd_panel_io_event_data_t *ev, void *ctx)
{
	BaseType_t	woken;

	(void)io;
	(void)ev;
	woken = pdFALSE;
	xSemaphoreGiveFromISR((SemaphoreHandle_t)ctx, &woken);
	return (woken == pdTRUE);
}

static const gpio_config_t					g_btn_cfg = {
	.pin_bit_mask = (1ULL << PIN_BTN_LEFT) | (1ULL << PIN_BTN_RIGHT)
	| (1ULL << PIN_BTN_BOOT),
	.mode = GPIO_MODE_INPUT,
	.pull_up_en = GPIO_PULLUP_ENABLE,
};

static const spi_bus_config_t				g_bus_cfg = {
	.sclk_io_num = PIN_SCLK,
	.mosi_io_num = PIN_MOSI,
	.miso_io_num = -1,
	.quadwp_io_num = -1,
	.quadhd_io_num = -1,
	.max_transfer_sz = STRIP_BYTES,
};

static const esp_lcd_panel_io_spi_config_t	g_io_cfg = {
	.dc_gpio_num = PIN_DC,
	.cs_gpio_num = PIN_CS,
	.pclk_hz = SPI_HZ,
	.lcd_cmd_bits = 8,
	.lcd_param_bits = 8,
	.spi_mode = 3,
	.trans_queue_depth = 4,
	.on_color_trans_done = on_strip_done,
};

static const esp_lcd_panel_dev_config_t		g_lcd_cfg = {
	.reset_gpio_num = PIN_RST,
	.rgb_endian = LCD_RGB_ENDIAN_RGB,
	.bits_per_pixel = 16,
};

static void	panel_init_bus(t_panel *p)
{
	esp_lcd_panel_io_spi_config_t	io_cfg;

	ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &g_bus_cfg,
			SPI_DMA_CH_AUTO));
	io_cfg = g_io_cfg;
	io_cfg.user_ctx = p->strip_free;
	ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi(
			(esp_lcd_spi_bus_handle_t)SPI2_HOST, &io_cfg, &p->io));
	ESP_ERROR_CHECK(esp_lcd_new_panel_st7789(p->io, &g_lcd_cfg, &p->lcd));
}

static void	panel_keep_driven(void)
{
	static const int	driven[4] = {PIN_SCLK, PIN_MOSI, PIN_DC, PIN_RST};
	int					i;

	for (i = 0; i < 4; i++)
		gpio_sleep_sel_dis(driven[i]);
}

static void	panel_alloc(t_panel *p)
{
	const uint32_t	caps = MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL;
	int				i;

	for (i = 0; i < 2; i++)
	{
		p->fb[i] = heap_caps_malloc(FB_BYTES, caps);
		p->strip[i] = heap_caps_malloc(STRIP_BYTES, caps);
		if (!p->fb[i] || !p->strip[i])
			ESP_ERROR_CHECK(ESP_ERR_NO_MEM);
		memset(p->fb[i], 0, FB_BYTES);
	}
}

void	panel_init(void)
{
	t_panel	*p;

	p = panel_state();
	panel_backlight_pin_off();
	p->strip_free = xSemaphoreCreateCounting(2, 2);
	gpio_config(&g_btn_cfg);
	panel_init_bus(p);
	panel_keep_driven();
	panel_setup();
	panel_alloc(p);
}
