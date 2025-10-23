#include "Dht11.hpp"

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

Dht11::Dht11(gpio_num_t pin) : pin_(pin), ready_(false), temperature_(0.0f), humidity_(0.0f) {}

esp_err_t Dht11::init()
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
      temperature_ = temperature;
      humidity_ = humidity;
      return ESP_OK;
    }
    ESP_LOGW(TAG, "DHT11 init attempt %d failed (error %d)", i + 1, res);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }

  ESP_LOGE(TAG, "DHT11 initialization failed after 3 attempts");
  ready_ = false;
  return ESP_FAIL;
}

bool Dht11::isReady() const
{
  return ready_;
}

esp_err_t Dht11::update()
{
  if (!ready_) return ESP_FAIL;

  esp_err_t res = dht_read_float_data(DHT_TYPE_DHT11, pin_, &humidity_, &temperature_);
  if (res == ESP_OK)
  {
    ESP_LOGI(TAG, "Updated -> Temp: %.1f°C | Hum: %.1f%%", temperature_, humidity_);
    lastTempData_ = SensorData("DHT11", "Temperature", temperature_, "°C");
    lastHumData_ = SensorData("DHT11", "Humidity", humidity_, "%");
  }
  else
  {
    ESP_LOGW(TAG, "Failed to update DHT11 (code %d)", res);
    lastTempData_.isValid = false;
    lastHumData_.isValid = false;
    lastTempData_.errorCode = lastHumData_.errorCode = res;
  }
  return res;
}

// No se esta utilizando, se deja para posibles usos futuros
esp_err_t Dht11::read(float& temperature, float& humidity)
{
  esp_err_t res = dht_read_float_data(DHT_TYPE_DHT11, pin_, &humidity, &temperature);
  if (res == ESP_OK)
  {
    temperature_ = temperature;
    humidity_ = humidity;
    ESP_LOGI(TAG, "Read -> Temp: %.1f°C | Hum: %.1f%%", temperature, humidity);
  }
  else
  {
    ESP_LOGE(TAG, "Read failed (code %d)", res);
  }
  return res;
}

std::string Dht11::getType() const
{
  return "DHT11";
}

std::string Dht11::getDataAsString() const
{
  char buffer[32];
  snprintf(buffer, sizeof(buffer), "%.1fC %.1f%%", temperature_, humidity_);
  return std::string(buffer);
}

SensorData Dht11::getData() const
{
  return lastTempData_;
}

SensorData Dht11::getHumidityData() const
{
  return lastHumData_;
}