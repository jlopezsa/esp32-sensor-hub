#include <cstdio>
#include "components/lcd/Lcd.hpp"
#include "components/led/Led.hpp"
#include "components/dht11sensor/Dht11Sensor.hpp"
#include "components/thermistor/Thermistor.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/portmacro.h"

#define LED_GPIO GPIO_NUM_2        // GPIO26
#define THERMISTOR_PIN GPIO_NUM_35 // GPIO35
#define I2C_NUM_0 I2C_NUM_0        // Usar el puerto I2C 0
#define SDA_PIN GPIO_NUM_21        // GPIO21 para SDA
#define SCL_PIN GPIO_NUM_22        // GPIO22 para SCL
#define DHT11_DATA GPIO_NUM_4      // GPIO04 para DHT11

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

    Dht11Sensor dht(DHT11_DATA);
    esp_err_t dht_init_status = dht.init();
    if (dht_init_status != ESP_OK)
    {
        lcd.setCursor(0, 1);
        lcd.print("DHT11 ERROR");
        printf("DHT11 failed to initialize!\n");
    }
    else
    {
        lcd.setCursor(0, 1);
        lcd.print("DHT11 OK");
        printf("DHT11 initialized OK\n");
    }

    vTaskDelay(pdMS_TO_TICKS(2000));
    while (1)
    {
        led.toggle();
        float tempC = tempSensor.readCelsius();
        float tempF = tempSensor.readFahrenheit();
        printf("Temp: %.2f°C / %.2f°F\n", tempC, tempF);

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Temp: " + std::to_string(tempC).substr(0, 5) + " C  ");

        if (dht.isReady())
        {
            float t2 = 0, h2 = 0;
            if (dht.read(t2, h2) == ESP_OK)
            {
                char line2[17];
                snprintf(line2, sizeof(line2), "T2:%.1fC H:%.1f%%", t2, h2);
                lcd.setCursor(0, 1);
                lcd.print(line2);
            }
            else
            {
                lcd.setCursor(0, 1);
                lcd.print("DHT11 READ ERR");
                printf("Error reading DHT11\n");
            }
        }
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}