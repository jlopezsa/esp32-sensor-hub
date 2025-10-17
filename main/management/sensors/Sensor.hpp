#pragma once
#include <string>

#include "SensorData.hpp"
#include "esp_err.h"

// Interface base para todos los sensores
class Sensor
{
 public:
  virtual ~Sensor() = default;

  // Inicializa el sensor (GPIO, librerías, etc.)
  virtual esp_err_t init() = 0;

  // Actualiza las lecturas del sensor
  virtual esp_err_t update() = 0;

  // Devuelve el tipo de sensor (p. ej., "DHT11", "Thermistor")
  virtual std::string getType() const = 0;

  // Devuelve el último valor leído (opcional)
  virtual std::string getDataAsString() const = 0;

  // Método para retornar la última lectura estructurada
  virtual SensorData getData() const = 0;
};
