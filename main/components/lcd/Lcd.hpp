#pragma once

#include "driver/i2c.h"
#include <string>

class Lcd
{
public:
    Lcd(i2c_port_t i2c_num, gpio_num_t sda, gpio_num_t scl, uint8_t addr = 0x27);
    void init();
    void clear();
    void setCursor(uint8_t col, uint8_t row);
    void print(const std::string &text);

private:
    void sendCommand(uint8_t cmd);
    void sendData(uint8_t data);
    void writeByte(uint8_t data);
    void pulseEnable(uint8_t data);
    void i2cWrite(uint8_t data);

    i2c_port_t i2c_num_;
    gpio_num_t sda_;
    gpio_num_t scl_;
    uint8_t addr_;
};