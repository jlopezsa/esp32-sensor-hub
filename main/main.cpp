#include <cstdio>
#include "components/lcd/Lcd.hpp"
#include "components/led/Led.hpp"
#include "components/thermistor/Thermistor.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/portmacro.h"

#define LED_GPIO GPIO_NUM_26       // GPIO26
#define THERMISTOR_PIN GPIO_NUM_35 // GPIO35
#define I2C_NUM_0 I2C_NUM_0        // Usar el puerto I2C 0
#define SDA_PIN GPIO_NUM_21        // GPIO21 para SDA
#define SCL_PIN GPIO_NUM_22        // GPIO22 para SCL

extern "C" void app_main(void)
{
    printf("... ESP32 Sensor Hub ... \n");
    Led led(LED_GPIO);
    Thermistor tempSensor(ADC_UNIT_1, ADC_CHANNEL_7, THERMISTOR_PIN);
    Lcd lcd(I2C_NUM_0, SDA_PIN, SCL_PIN, 0x27);
    lcd.init();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ESP32 Sensor Hub");
    vTaskDelay(pdMS_TO_TICKS(2000));
    while (1)
    {
        led.toggle();
        float tempC = tempSensor.readCelsius();
        float tempF = tempSensor.readFahrenheit();
        printf("Temp: %.2f°C / %.2f°F\n", tempC, tempF);

        lcd.clear();
        lcd.setCursor(1, 0);
        lcd.print("Temp: " + std::to_string(tempC).substr(0, 5) + " C  ");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}