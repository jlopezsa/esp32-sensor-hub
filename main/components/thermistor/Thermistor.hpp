#pragma once

#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

class Thermistor {
public:
    Thermistor(adc_unit_t unit, adc_channel_t channel, gpio_num_t gpio);

    float readCelsius();
    float readFahrenheit();

private:
    adc_oneshot_unit_handle_t adc_handle_;
    adc_cali_handle_t cali_handle_;
    adc_channel_t channel_;
    gpio_num_t gpio_;
    bool cali_enabled_;

    static constexpr float BETA = 3950.0;
    static constexpr float SERIES_RESISTOR = 10000.0;
    static constexpr float NOMINAL_RESISTANCE = 10000.0;
    static constexpr float NOMINAL_TEMPERATURE = 25.0;
};
