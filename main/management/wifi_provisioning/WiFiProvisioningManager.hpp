#pragma once

#include "esp_err.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "wifi_provisioning/manager.h"
#include "wifi_provisioning/scheme_ble.h"

class WiFiProvisioningManager
{
 public:
  WiFiProvisioningManager();
  ~WiFiProvisioningManager();

  /**
   * @brief Inicializa la provisión WiFi
   * @param service_name Nombre del servicio BLE mostrado al usuario
   * @param pop (Proof of Possession) contraseña opcional
   * @return esp_err_t ESP_OK si se inicializó correctamente
   */
  esp_err_t beginProvisioning(const char* service_name, const char* pop = nullptr);

  /**
   * @brief Espera a que se complete la provisión
   * @return ESP_OK si se conectó exitosamente
   */
  esp_err_t waitForProvisioning();

  /**
   * @brief Finaliza la provisión y limpia recursos
   */
  void endProvisioning();

 private:
  static void eventHandler(void* arg, esp_event_base_t event_base, int32_t event_id,
                           void* event_data);

  void initWiFi();
  bool provisioning_done_ = false;
  static constexpr const char* TAG = "WiFiProvisioningManager";
};
