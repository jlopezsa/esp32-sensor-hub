#include "SensorManager.hpp"

#include "esp_log.h"

static const char *TAG = "SensorManager";

void SensorManager::registerSensor(std::shared_ptr<Sensor> sensor)
{
  sensors_.push_back(sensor);
  ESP_LOGI(TAG, "Registered sensor: %s", sensor->getType().c_str());
}

void SensorManager::initAll()
{
  for (auto &sensor : sensors_)
  {
    esp_err_t res = sensor->init();
    if (res == ESP_OK)
      ESP_LOGI(TAG, "%s initialized OK", sensor->getType().c_str());
    else
      ESP_LOGW(TAG, "%s failed to init", sensor->getType().c_str());
  }
}

void SensorManager::updateAll()
{
  for (auto &sensor : sensors_)
  {
    esp_err_t res = sensor->update();
    if (res != ESP_OK) ESP_LOGW(TAG, "%s update failed", sensor->getType().c_str());
  }
}

// No se esta utilizando, se deja para posibles usos futuros
std::string SensorManager::getSummary() const
{
  std::string summary;
  for (auto &sensor : sensors_)
  {
    summary += sensor->getType() + ": " + sensor->getDataAsString() + " | ";
  }
  return summary;
}
