#include "Dht11Sensor.hpp"
#include "esp_log.h"
static const char *TAG = "Dht11Sensor";

Dht11Sensor::Dht11Sensor(gpio_num_t pin) : pin_(pin) {}

esp_err_t Dht11Sensor::init()
{
    // DHT11 doesn’t require complex initialization.
    // Optional: test a first reading to verify connection.
    float t, h;
    esp_err_t res = dht_read_float_data(DHT_TYPE_DHT11, pin_, &h, &t);
    if (res == ESP_OK)
    {
        // ESP_LOGI(TAG, "DHT11 initialized on GPIO %d", pin_);
    }
    else
    {
        // ESP_LOGW(TAG, "DHT11 init check failed (code %d). Will retry later.", res);
    }
    return ESP_OK;
}

esp_err_t Dht11Sensor::read(float &temperature, float &humidity)
{
    esp_err_t res = dht_read_float_data(DHT_TYPE_DHT11, pin_, &humidity, &temperature);
    if (res == ESP_OK)
    {
        // ESP_LOGI(TAG, "Temp: %.1f °C | Hum: %.1f %%", temperature, humidity);
    }
    else
    {
        // ESP_LOGE(TAG, "Failed to read DHT11 (code %d)", res);
    }
    return res;
}
