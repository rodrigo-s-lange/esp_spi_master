#include <string.h>

#include "esp_log.h"
#include "esp_spi_master.h"

static const char *TAG = "esp_spi_master";
static bool s_initialized = false;
static bool s_log_enabled = false;
static bool s_at_enabled = false;

#define SPI_MASTER_LOGI(...) do { if (s_log_enabled) ESP_LOGI(TAG, __VA_ARGS__); } while (0)

esp_err_t esp_spi_master_init(bool log_enabled, bool at_enabled)
{
    if (s_initialized) return ESP_ERR_INVALID_STATE;

    s_log_enabled = log_enabled;
    s_at_enabled = at_enabled;
    s_initialized = true;
    SPI_MASTER_LOGI("initialized (AT=%s)", s_at_enabled ? "reserved" : "off");
    return ESP_OK;
}

esp_err_t esp_spi_master_deinit(void)
{
    if (!s_initialized) return ESP_ERR_INVALID_STATE;

    s_initialized = false;
    s_log_enabled = false;
    s_at_enabled = false;
    return ESP_OK;
}

bool esp_spi_master_is_initialized(void)
{
    return s_initialized;
}
static esp_spi_master_config_t s_config = {0};

esp_err_t esp_spi_master_configure(const esp_spi_master_config_t *config)
{
    if (!s_initialized) return ESP_ERR_INVALID_STATE;
    if (config == NULL || config->host < 0 || config->sclk_gpio_num < 0 || config->clock_hz == 0U) return ESP_ERR_INVALID_ARG;
    s_config = *config;
    SPI_MASTER_LOGI("configured host=%d sclk=%d hz=%u", s_config.host, s_config.sclk_gpio_num, (unsigned)s_config.clock_hz);
    return ESP_OK;
}
