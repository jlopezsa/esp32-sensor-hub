#pragma once
#include <memory>
#include <vector>

#include "../../management/sensors/SensorData.hpp"
#include "Sensor.hpp"
#include "esp_err.h"

class SensorManager
{
 public:
  // Registra un nuevo sensor
  void registerSensor(std::shared_ptr<Sensor> sensor);

  // Inicializa todos los sensores registrados
  void initAll();

  // Actualiza todos los sensores
  void updateAll();

  // Devuelve los datos formateados (para LCD o backend)
  std::string getSummary() const;

  std::vector<SensorData> getLatestReadings() const;
  std::string getJSONSummary() const;

 private:
  std::vector<std::shared_ptr<Sensor>> sensors_;
  std::vector<SensorData> latestData_;
};
