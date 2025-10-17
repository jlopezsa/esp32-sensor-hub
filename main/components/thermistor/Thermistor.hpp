#pragma once

#include <string>

#include "../../management/sensors/Sensor.hpp"
#include "../../management/sensors/SensorData.hpp"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_err.h"

class Thermistor : public Sensor
{
 public:
  Thermistor(adc_unit_t unit, adc_channel_t channel, gpio_num_t gpio);

  // Métodos de la interfaz Sensor
  esp_err_t init() override;
  esp_err_t update() override;
  std::string getType() const override;
  std::string getDataAsString() const override;

  // Método para retornar la última lectura estructurada
  SensorData getData() const override;

  // Métodos específicos del termistor
  float readCelsius();
  float readFahrenheit();

 private:
  adc_oneshot_unit_handle_t adc_handle_;
  adc_cali_handle_t cali_handle_;
  adc_channel_t channel_;
  gpio_num_t gpio_;
  bool cali_enabled_;

  // Última lectura almacenada
  float lastTempC_;
  SensorData lastData_;

  static constexpr float BETA = 3950.0;
  static constexpr float SERIES_RESISTOR = 10000.0;
  static constexpr float NOMINAL_RESISTANCE = 10000.0;
  static constexpr float NOMINAL_TEMPERATURE = 25.0;

  static constexpr const char *TAG = "Thermistor";
};
