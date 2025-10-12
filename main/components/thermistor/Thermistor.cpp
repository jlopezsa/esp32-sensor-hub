#include "Thermistor.hpp"
#include <cmath>
#include <cstdio>

Thermistor::Thermistor(adc_unit_t unit, adc_channel_t channel, gpio_num_t gpio)
    : channel_(channel), gpio_(gpio), cali_enabled_(false) {

    adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = unit
    };
    adc_oneshot_new_unit(&unit_cfg, &adc_handle_);

    adc_oneshot_chan_cfg_t chan_cfg = { 
        .atten = ADC_ATTEN_DB_11,
        .bitwidth = ADC_BITWIDTH_DEFAULT
    };
    adc_oneshot_config_channel(adc_handle_, channel_, &chan_cfg);

    adc_cali_line_fitting_config_t cali_cfg = {
        .unit_id = unit,
        .atten = ADC_ATTEN_DB_11,
        .bitwidth = ADC_BITWIDTH_DEFAULT
    };
    if (adc_cali_create_scheme_line_fitting(&cali_cfg, &cali_handle_) == ESP_OK) {
        cali_enabled_ = true;
    }
}

float Thermistor::readCelsius() {
    int raw = 0, voltage = 0;
    adc_oneshot_read(adc_handle_, channel_, &raw);
    if (cali_enabled_) {
        adc_cali_raw_to_voltage(cali_handle_, raw, &voltage);
    } else {
        voltage = raw;
    }

    float Vr = voltage / 1000.0;
    float Rt = SERIES_RESISTOR * Vr / (3.3 - Vr);
    float tempK = 1.0 / (((log(Rt / NOMINAL_RESISTANCE)) / BETA) + (1.0 / (273.15 + NOMINAL_TEMPERATURE)));
    return tempK - 273.15;
}

float Thermistor::readFahrenheit() {
    return readCelsius() * 1.8f + 32.0f;
}
