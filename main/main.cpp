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
#include "management/wifi_connector/WiFiConnector.hpp"
#include "management/wifi_provisioning/WiFiProvisioningManager.hpp"
// #include "nvs_flash.h"

#define LED_GPIO GPIO_NUM_2         // GPIO26
#define THERMISTOR_PIN GPIO_NUM_35  // GPIO35
#define I2C_NUM_0 I2C_NUM_0         // Usar el puerto I2C 0
#define SDA_PIN GPIO_NUM_21         // GPIO21 para SDA
#define SCL_PIN GPIO_NUM_22         // GPIO22 para SCL
#define DHT11_DATA GPIO_NUM_4       // GPIO04 para DHT11

extern "C" void app_main(void)
{
  printf("... WiFi Provisioning Manager ... \n");
  WiFiConnector wifi("Tartarugos", "Floripa20151106");
  wifi.connect();
  // WiFiProvisioningManager wifiManager;
  // wifiManager.init();
  // wifiManager.waitForCredentials();
  // esp_err_t ret = nvs_flash_init();
  // if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
  // {
  //   ESP_ERROR_CHECK(nvs_flash_erase());
  //   ret = nvs_flash_init();
  // }
  // ESP_ERROR_CHECK(ret);
  // WiFiProvisioningManager wifiManager;
  // wifiManager.beginProvisioning("ESP32_Device", "mypassword");
  // wifiManager.waitForProvisioning();
  printf("... ESP32 Sensor Hub ... \n");

  Led led(LED_GPIO);
  Lcd lcd(I2C_NUM_0, SDA_PIN, SCL_PIN, 0x27);

  lcd.init();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ESP32 Sensor Hub");

  // --- Crear y registrar sensores ---
  std::shared_ptr<Dht11> dht = std::make_shared<Dht11>(DHT11_DATA);
  std::shared_ptr<Thermistor> thermistor =
      std::make_shared<Thermistor>(ADC_UNIT_1, ADC_CHANNEL_7, THERMISTOR_PIN);

  SensorManager manager;
  manager.registerSensor(dht);
  manager.registerSensor(thermistor);

  // --- Inicializar todos los sensores ---
  manager.initAll();
  vTaskDelay(pdMS_TO_TICKS(2000));

  while (1)
  {
    led.toggle();

    manager.updateAll();

    // --- Obtener lecturas ---
    std::string thermoStr = thermistor->getDataAsString();
    std::string dhtStr = dht->getDataAsString();

    static std::string prevThermoStr;
    static std::string prevDhtStr;

    // --- Línea 1: Thermistor ---
    if (thermoStr != prevThermoStr)  // solo actualiza si cambió
    {
      lcd.setCursor(0, 0);
      lcd.print("                ");  // limpia solo esa línea (16 espacios)
      lcd.setCursor(0, 0);
      lcd.print("T1:" + thermoStr);
      prevThermoStr = thermoStr;
    }

    // --- Línea 2: DHT11 ---
    if (dhtStr != prevDhtStr)
    {
      lcd.setCursor(0, 1);
      lcd.print("                ");  // limpia línea 2
      lcd.setCursor(0, 1);
      lcd.print("DHT:" + dhtStr);
      prevDhtStr = dhtStr;
    }

    // --- Mostrar resumen JSON opcional ---
    printf("JSON Summary: %s\n", manager.getJSONSummary().c_str());
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}