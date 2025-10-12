#include "Lcd.hpp"
#include "driver/i2c.h"
#include "esp_rom_sys.h"
#include "esp32/rom/ets_sys.h"
#include "esp_log.h"

#define I2C_FREQ_HZ 100000
#define LCD_BACKLIGHT 0x08
#define LCD_ENABLE 0x04
#define LCD_RW 0x02
#define LCD_RS 0x01

Lcd::Lcd(i2c_port_t i2c_num, gpio_num_t sda, gpio_num_t scl, uint8_t addr)
    : i2c_num_(i2c_num), sda_(sda), scl_(scl), addr_(addr) {}

void Lcd::init()
{
    i2c_config_t conf = {};
    conf.mode = I2C_MODE_MASTER;
    conf.sda_io_num = sda_;
    conf.scl_io_num = scl_;
    conf.sda_pullup_en = GPIO_PULLUP_ENABLE;
    conf.scl_pullup_en = GPIO_PULLUP_ENABLE;
    conf.master.clk_speed = I2C_FREQ_HZ;
    conf.clk_flags = 0;

    ESP_ERROR_CHECK(i2c_param_config(i2c_num_, &conf));
    ESP_ERROR_CHECK(i2c_driver_install(i2c_num_, conf.mode, 0, 0, 0));

    vTaskDelay(pdMS_TO_TICKS(50));

    sendCommand(0x03);
    vTaskDelay(pdMS_TO_TICKS(5));
    sendCommand(0x03);
    ets_delay_us(150);
    sendCommand(0x03);
    sendCommand(0x02); // Establece modo de 4 bits

    sendCommand(0x28); // 2 líneas, matriz 5x8
    sendCommand(0x0C); // Display ON, cursor OFF
    sendCommand(0x06); // Modo entrada: el cursor se mueve a la derecha
    clear();
}

void Lcd::clear()
{
    sendCommand(0x01);
    vTaskDelay(pdMS_TO_TICKS(2));
}

void Lcd::setCursor(uint8_t col, uint8_t row)
{
    static const uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};
    sendCommand(0x80 | (col + row_offsets[row]));
}

void Lcd::print(const std::string &text)
{
    for (char c : text)
    {
        sendData(c);
    }
}

void Lcd::sendCommand(uint8_t cmd)
{
    uint8_t high = (cmd & 0xF0) | LCD_BACKLIGHT;
    uint8_t low = ((cmd << 4) & 0xF0) | LCD_BACKLIGHT;

    writeByte(high);
    pulseEnable(high);
    writeByte(low);
    pulseEnable(low);
}

void Lcd::sendData(uint8_t data)
{
    uint8_t high = (data & 0xF0) | LCD_RS | LCD_BACKLIGHT;
    uint8_t low = ((data << 4) & 0xF0) | LCD_RS | LCD_BACKLIGHT;

    writeByte(high);
    pulseEnable(high);
    writeByte(low);
    pulseEnable(low);
}

void Lcd::writeByte(uint8_t data)
{
    i2cWrite(data);
}

void Lcd::pulseEnable(uint8_t data)
{
    i2cWrite(data | LCD_ENABLE);
    ets_delay_us(500);
    i2cWrite(data & ~LCD_ENABLE);
    ets_delay_us(2000);
}

void Lcd::i2cWrite(uint8_t data)
{
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (addr_ << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write_byte(cmd, data, true);
    i2c_master_stop(cmd);
    i2c_master_cmd_begin(i2c_num_, cmd, pdMS_TO_TICKS(1000));
    i2c_cmd_link_delete(cmd);
}