#pragma once
#include "esp_event.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "nvs_flash.h"

class WiFiConnector
{
 public:
  WiFiConnector(const char* ssid, const char* password);
  esp_err_t connect();

 private:
  static void eventHandler(void* arg, esp_event_base_t event_base, int32_t event_id,
                           void* event_data);
  void initWiFi();
  const char* ssid_;
  const char* password_;
  static constexpr const char* TAG = "WiFiConnector";
};
