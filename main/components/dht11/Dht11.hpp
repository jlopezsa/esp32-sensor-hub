#pragma once

#include "../../management/sensors/Sensor.hpp"
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"

extern "C"
{
#include "dht.h"
}

class Dht11 : public Sensor
{
 public:
  explicit Dht11(gpio_num_t pin);

  // Implementa los métodos obligatorios de la interfaz Sensor
  esp_err_t init() override;                     // inicializa el sensor
  esp_err_t update() override;                   // lee y actualiza los valores
  std::string getType() const override;          // devuelve el tipo de sensor
  std::string getDataAsString() const override;  // devuelve las lecturas formateadas

  // Métodos específicos del DHT11 (opcionales)
  esp_err_t read(float &temperature, float &humidity);
  bool isReady() const;

 private:
  gpio_num_t pin_;
  bool ready_;
  float temperature_;  // última temperatura leída
  float humidity_;     // última humedad leída
  static constexpr const char *TAG = "DHT11";
};
