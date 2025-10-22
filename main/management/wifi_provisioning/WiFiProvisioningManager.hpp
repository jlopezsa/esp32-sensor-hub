#pragma once

#include "esp_err.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs_flash.h"
#include "sdkconfig.h"
#include "wifi_provisioning/manager.h"
#include "wifi_provisioning/scheme_ble.h"

class WiFiProvisioningManager
{
 public:
  WiFiProvisioningManager();
  esp_err_t init();
  void startBLEProvisioning();
  void waitForCredentials();
  esp_err_t connectToWiFi();
  bool isProvisioned() const;

 private:
  static void eventHandler(void* arg, esp_event_base_t event_base, int32_t event_id,
                           void* event_data);
  void startProvisioningService();
  void startWiFiStation();

  bool provisioned_;
  bool connected_;
  static constexpr const char* TAG = "WiFiProvManager";
};
