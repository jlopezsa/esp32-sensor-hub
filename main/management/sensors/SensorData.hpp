#pragma once

#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>

#include "esp_timer.h"  // para timestamp en microsegundos desde el arranque

struct SensorData
{
  std::string sensorId;
  std::string type;
  float value;
  std::string unit;
  uint64_t timestamp;  // en microsegundos desde boot o UNIX epoch
  bool isValid;
  int errorCode;

  // Constructor por defecto
  SensorData()
      : sensorId(""), type(""), value(0.0f), unit(""), timestamp(0), isValid(false), errorCode(0)
  {
  }

  // Inicializador rápido
  SensorData(const std::string& id, const std::string& t, float v, const std::string& u,
             bool valid = true, int err = 0)
      : sensorId(id),
        type(t),
        value(v),
        unit(u),
        timestamp(esp_timer_get_time() / 1000ULL),  // ms desde boot
        isValid(valid),
        errorCode(err)
  {
  }

  // Reiniciar valores
  void reset()
  {
    value = 0.0f;
    timestamp = esp_timer_get_time() / 1000ULL;
    isValid = false;
    errorCode = 0;
  }

  // Actualizar valores
  void update(float newValue, bool valid = true, int err = 0)
  {
    value = newValue;
    timestamp = esp_timer_get_time() / 1000ULL;
    isValid = valid;
    errorCode = err;
  }

  // Convertir a texto legible (para debugging o LCD)
  std::string toString() const
  {
    std::ostringstream ss;
    ss << sensorId << " (" << type << "): " << std::fixed << std::setprecision(2) << value << " "
       << unit << " @ " << timestamp << "ms";
    return ss.str();
  }

  // Convertir a JSON (para backend o MQTT)
  std::string toJSON() const
  {
    std::ostringstream ss;
    ss << "{"
       << "\"sensorId\":\"" << sensorId << "\","
       << "\"type\":\"" << type << "\","
       << "\"value\":" << std::fixed << std::setprecision(2) << value << ","
       << "\"unit\":\"" << unit << "\","
       << "\"timestamp\":" << timestamp << ","
       << "\"isValid\":" << (isValid ? "true" : "false") << ","
       << "\"errorCode\":" << errorCode << "}";
    return ss.str();
  }
};
