#include "SensorManager.hpp"

#include "../dht11/Dht11.hpp"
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
  latestData_.clear();
  for (auto &sensor : sensors_)
  {
    sensor->update();

    if (sensor->getType() == "DHT11")
    {
      auto data1 = sensor->getData();  // temperatura
      auto dht = std::static_pointer_cast<Dht11>(sensor);
      auto data2 = dht->getHumidityData();  // humedad
      latestData_.push_back(data1);
      latestData_.push_back(data2);
    }
    else
    {
      latestData_.push_back(sensor->getData());
    }
  }
}

std::vector<SensorData> SensorManager::getLatestReadings() const
{
  return latestData_;
}

std::string SensorManager::getSummary() const
{
  std::string summary;
  for (auto &d : latestData_) summary += d.sensorId + ": " + d.toString() + " | ";
  return summary;
}

std::string SensorManager::getJSONSummary() const
{
  std::string json = "[";
  for (size_t i = 0; i < latestData_.size(); ++i)
  {
    json += latestData_[i].toJSON();
    if (i < latestData_.size() - 1) json += ",";
  }
  json += "]";
  return json;
}

// No se esta utilizando, se deja para posibles usos futuros
// std::string SensorManager::getSummary() const
// {
//   std::string summary;
//   for (auto &sensor : sensors_)
//   {
//     summary += sensor->getType() + ": " + sensor->getDataAsString() + " | ";
//   }
//   return summary;
// }
