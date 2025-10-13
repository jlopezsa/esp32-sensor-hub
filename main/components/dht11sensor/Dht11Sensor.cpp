#include "Dht11Sensor.hpp"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/portmacro.h"

static const char *TAG = "Dht11Sensor";

Dht11Sensor::Dht11Sensor(gpio_num_t pin) : pin_(pin), ready_(false) {}

esp_err_t Dht11Sensor::init()
{
    float temperature, humidity;
    esp_err_t res;
    for (int i = 0; i < 3; i++)
    {
        res = dht_read_float_data(DHT_TYPE_DHT11, pin_, &humidity, &temperature);
        if (res == ESP_OK)
        {
            ESP_LOGI(TAG, "DHT11 initialized successfully on GPIO %d", pin_);
            ready_ = true;
            return ESP_OK;
        }
        ESP_LOGW(TAG, "DHT11 init attempt %d failed (error %d)", i + 1, res);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    ESP_LOGE(TAG, "DHT11 initialization failed after 3 attempts");
    ready_ = false;
    return ESP_FAIL;
}

bool Dht11Sensor::isReady() const
{
    return ready_;
}

esp_err_t Dht11Sensor::read(float &temperature, float &humidity)
{
    esp_err_t res = dht_read_float_data(DHT_TYPE_DHT11, pin_, &humidity, &temperature);
    if (res == ESP_OK)
    {
        ESP_LOGI(TAG, "Temp: %.1f°C | Hum: %.1f%%", temperature, humidity);
    }
    else
    {
        ESP_LOGE(TAG, "Failed to read DHT11 (code %d)", res);
    }
    return res;
}
