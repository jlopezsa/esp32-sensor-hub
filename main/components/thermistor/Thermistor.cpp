#include "Thermistor.hpp"

#include <cmath>
#include <cstdio>

#include "../../management/sensors/SensorData.hpp"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

Thermistor::Thermistor(adc_unit_t unit, adc_channel_t channel, gpio_num_t gpio)
    : channel_(channel), gpio_(gpio), cali_enabled_(false), lastTempC_(0.0f)
{
  adc_oneshot_unit_init_cfg_t unit_cfg = {.unit_id = unit};
  adc_oneshot_new_unit(&unit_cfg, &adc_handle_);

  adc_oneshot_chan_cfg_t chan_cfg = {.atten = ADC_ATTEN_DB_11, .bitwidth = ADC_BITWIDTH_DEFAULT};
  adc_oneshot_config_channel(adc_handle_, channel_, &chan_cfg);

  adc_cali_line_fitting_config_t cali_cfg = {
      .unit_id = unit, .atten = ADC_ATTEN_DB_11, .bitwidth = ADC_BITWIDTH_DEFAULT};
  if (adc_cali_create_scheme_line_fitting(&cali_cfg, &cali_handle_) == ESP_OK)
  {
    cali_enabled_ = true;
  }
}

esp_err_t Thermistor::init()
{
  // No hay inicialización compleja, pero validamos hardware
  if (!adc_handle_)
  {
    ESP_LOGE(TAG, "ADC not initialized properly");
    return ESP_FAIL;
  }

  ESP_LOGI(TAG, "Thermistor initialized on GPIO %d (ADC channel %d)", gpio_, channel_);
  return ESP_OK;
}

esp_err_t Thermistor::update()
{
  lastTempC_ = readCelsius();
  ESP_LOGI(TAG, "Temperature: %.2f °C", lastTempC_);
  lastData_ = SensorData("Thermistor", "Temperature", lastTempC_, "°C");
  return ESP_OK;
}

float Thermistor::readCelsius()
{
  int raw = 0, voltage = 0;
  adc_oneshot_read(adc_handle_, channel_, &raw);

  if (cali_enabled_)
    adc_cali_raw_to_voltage(cali_handle_, raw, &voltage);
  else
    voltage = raw;

  // Convertir a voltios (si cali_enabled es true, voltage ya viene en mV)
  float Vr = voltage / 1000.0f;  // en voltios
  float Rt = SERIES_RESISTOR * Vr / (3.3f - Vr);

  float tempK =
      1.0f / (((log(Rt / NOMINAL_RESISTANCE)) / BETA) + (1.0f / (273.15f + NOMINAL_TEMPERATURE)));
  return tempK - 273.15f;
}

float Thermistor::readFahrenheit()
{
  return readCelsius() * 1.8f + 32.0f;
}

std::string Thermistor::getType() const
{
  return "Thermistor";
}

std::string Thermistor::getDataAsString() const
{
  char buf[16];
  snprintf(buf, sizeof(buf), "%.2fC", lastTempC_);
  return std::string(buf);
}

SensorData Thermistor::getData() const
{
  return lastData_;
}