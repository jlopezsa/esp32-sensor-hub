#include <cstdio>
#include <memory>
#include <string>

#include "components/dht11/Dht11.hpp"
#include "components/lcd/Lcd.hpp"
#include "components/led/Led.hpp"
#include "components/thermistor/Thermistor.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/portmacro.h"
#include "freertos/task.h"
#include "management/sensors/SensorManager.hpp"

#define LED_GPIO GPIO_NUM_2         // GPIO26
#define THERMISTOR_PIN GPIO_NUM_35  // GPIO35
#define I2C_NUM_0 I2C_NUM_0         // Usar el puerto I2C 0
#define SDA_PIN GPIO_NUM_21         // GPIO21 para SDA
#define SCL_PIN GPIO_NUM_22         // GPIO22 para SCL
#define DHT11_DATA GPIO_NUM_4       // GPIO04 para DHT11

extern "C" void app_main(void)
{
  printf("... ESP32 Sensor Hub ... \n");

  Led led(LED_GPIO);
  Lcd lcd(I2C_NUM_0, SDA_PIN, SCL_PIN, 0x27);

  lcd.init();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ESP32 Sensor Hub");

  // --- Crear y registrar sensores ---
  std::shared_ptr<Dht11> dht = std::make_shared<Dht11>(DHT11_DATA);
  // std::shared_ptr<Thermistor> thermistor =
  // std::make_shared<Thermistor>(ADC_UNIT_1, ADC_CHANNEL_7, THERMISTOR_PIN);

  SensorManager manager;
  manager.registerSensor(dht);
  Thermistor tempSensor(ADC_UNIT_1, ADC_CHANNEL_7, THERMISTOR_PIN);

  // --- Inicializar todos los sensores ---
  manager.initAll();

  // if (dht_init_status != ESP_OK)
  // {
  //   lcd.setCursor(0, 1);
  //   lcd.print("DHT11 ERROR");
  //   printf("DHT11 failed to initialize!\n");
  // }
  // else
  // {
  //   lcd.setCursor(0, 1);
  //   lcd.print("DHT11 OK");
  //   printf("DHT11 initialized OK\n");
  // }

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

    manager.updateAll();
    std::string summary = manager.getSummary();

    // Mostrar en consola
    printf("%s\n", summary.c_str());

    // Mostrar en el LCD (máx 16 chars por línea)
    lcd.clear();
    // lcd.setCursor(0, 0);
    lcd.setCursor(0, 1);
    lcd.print(summary.substr(0, 16));  // primera línea
    // if (summary.size() > 16) lcd.print(summary.substr(16, 16));

    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}