#include "Led.hpp"
#include "driver/gpio.h"

Led::Led(gpio_num_t pin) : pin_(pin), state_(false) {
    gpio_set_direction(pin_, GPIO_MODE_OUTPUT);
    gpio_set_level(pin_, state_);
}

void Led::on() {
    state_ = true;
    gpio_set_level(pin_, state_);
}

void Led::off() {
    state_ = false;
    gpio_set_level(pin_, state_);
}

void Led::toggle() {
    state_ = !state_;
    gpio_set_level(pin_, state_);
}

bool Led::is_on() const {
    return state_;
}