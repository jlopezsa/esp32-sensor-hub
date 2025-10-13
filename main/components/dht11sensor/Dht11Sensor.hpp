#pragma once

#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"

extern "C"
{
#include "dht.h"
}

class Dht11Sensor
{
public:
    explicit Dht11Sensor(gpio_num_t pin);
    esp_err_t init();
    esp_err_t read(float &temperature, float &humidity);

private:
    gpio_num_t pin_;
    static constexpr const char *TAG = "DHT11";
};
