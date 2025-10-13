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

    Dht11Sensor dht(DHT11_DATA); // conecta el DHT11 al pin GPIO4
    dht.init();
    float temperature = 0;
    float humidity = 0;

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

        esp_err_t dht_status = dht.read(temperature, humidity);

        if (dht_status == ESP_OK)
        {
            lcd.setCursor(0, 1); // row 1 = second line
            std::string humStr = std::to_string(humidity).substr(0, 4);
            std::string tempStr = std::to_string(temperature).substr(0, 4);
            lcd.print("T2:" + tempStr + "C H:" + humStr + "%");
            printf("Temperature: %.1f °C | Humidity: %.1f %%\n", temperature, humidity);
        }
        else
        {
            printf("Error reading DHT11 sensor\n");
        }
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}