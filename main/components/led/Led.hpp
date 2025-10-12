#pragma once

#include "driver/gpio.h"

class Led {
public:
    explicit Led(gpio_num_t pin);

    void on();
    void off();
    void toggle();
    bool is_on() const; //Esta palabra indica que el método no modifica el estado del objeto

private:
    gpio_num_t pin_;
    bool state_;
};