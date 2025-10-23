#include "WiFiConnector.hpp"

WiFiConnector::WiFiConnector(const char* ssid, const char* password)
    : ssid_(ssid), password_(password)
{
}

esp_err_t WiFiConnector::connect()
{
  // Inicializa NVS
  esp_err_t ret = nvs_flash_init();
  if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
  {
    ESP_ERROR_CHECK(nvs_flash_erase());
    ret = nvs_flash_init();
  }
  ESP_ERROR_CHECK(ret);

  // Inicializa pila de eventos
  ESP_ERROR_CHECK(esp_netif_init());
  ESP_ERROR_CHECK(esp_event_loop_create_default());
  esp_netif_create_default_wifi_sta();

  // Inicializa WiFi
  wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(esp_wifi_init(&cfg));

  // Registra eventos
  ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID,
                                                      &WiFiConnector::eventHandler, this, nullptr));
  ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP,
                                                      &WiFiConnector::eventHandler, this, nullptr));

  initWiFi();
  return ESP_OK;
}

void WiFiConnector::initWiFi()
{
  wifi_config_t wifi_config = {
      .sta =
          {
              .scan_method = WIFI_FAST_SCAN,
              .bssid_set = false,
          },
  };
  strncpy((char*)wifi_config.sta.ssid, ssid_, sizeof(wifi_config.sta.ssid));
  strncpy((char*)wifi_config.sta.password, password_, sizeof(wifi_config.sta.password));
  wifi_config.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;

  ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
  ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
  ESP_ERROR_CHECK(esp_wifi_start());

  ESP_LOGI(TAG, "Conectando a SSID: %s...", ssid_);
}

void WiFiConnector::eventHandler(void* arg, esp_event_base_t event_base, int32_t event_id,
                                 void* event_data)
{
  if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START)
  {
    esp_wifi_connect();
  }
  else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED)
  {
    ESP_LOGW(TAG, "Desconectado, reintentando...");
    esp_wifi_connect();
  }
  else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
  {
    ip_event_got_ip_t* event = (ip_event_got_ip_t*)event_data;
    ESP_LOGI(TAG, "Conectado! Dirección IP: " IPSTR, IP2STR(&event->ip_info.ip));
  }
}
