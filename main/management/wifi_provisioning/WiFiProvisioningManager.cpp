#include "WiFiProvisioningManager.hpp"

#include "esp_log.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "sdkconfig.h"
#include "wifi_provisioning/scheme_ble.h"

extern const wifi_prov_scheme_t wifi_prov_scheme_ble;

static EventGroupHandle_t wifi_event_group;
const int WIFI_CONNECTED_BIT = BIT0;
const int WIFI_FAIL_BIT = BIT1;

WiFiProvisioningManager::WiFiProvisioningManager() : provisioned_(false), connected_(false) {}

esp_err_t WiFiProvisioningManager::init()
{
  esp_err_t ret = nvs_flash_init();
  if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
  {
    ESP_ERROR_CHECK(nvs_flash_erase());
    ret = nvs_flash_init();
  }

  ESP_ERROR_CHECK(esp_netif_init());
  ESP_ERROR_CHECK(esp_event_loop_create_default());
  esp_netif_create_default_wifi_sta();

  wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(esp_wifi_init(&cfg));

  wifi_event_group = xEventGroupCreate();

  ESP_ERROR_CHECK(esp_event_handler_instance_register(
      WIFI_EVENT, ESP_EVENT_ANY_ID, &WiFiProvisioningManager::eventHandler, this, NULL));

  ESP_ERROR_CHECK(esp_event_handler_instance_register(
      IP_EVENT, IP_EVENT_STA_GOT_IP, &WiFiProvisioningManager::eventHandler, this, NULL));

  // Initialize the provisioning manager with a default config instead of passing NULL
  wifi_prov_mgr_config_t default_wifi_prov_cfg = {
      .scheme = &wifi_prov_scheme_ble,
      .scheme_event_handler = WIFI_PROV_EVENT_HANDLER_NONE,
      .app_event_handler = {.event_cb = nullptr, .user_data = nullptr},
      .wifi_prov_conn_cfg = 0};
  ESP_ERROR_CHECK(wifi_prov_mgr_init(default_wifi_prov_cfg));

  bool provisioned = false;
  wifi_prov_mgr_is_provisioned(&provisioned);
  provisioned_ = provisioned;

  if (!provisioned_)
  {
    ESP_LOGI(TAG, "Device not provisioned. Starting BLE provisioning...");
    startBLEProvisioning();
  }
  else
  {
    ESP_LOGI(TAG, "Already provisioned. Connecting to Wi-Fi...");
    connectToWiFi();
  }

  return ESP_OK;
}

void WiFiProvisioningManager::eventHandler(void* arg, esp_event_base_t event_base, int32_t event_id,
                                           void* event_data)
{
  WiFiProvisioningManager* self = static_cast<WiFiProvisioningManager*>(arg);

  if (event_base == WIFI_EVENT)
  {
    switch (event_id)
    {
      case WIFI_EVENT_STA_START:
        esp_wifi_connect();
        break;
      case WIFI_EVENT_STA_CONNECTED:
        ESP_LOGI(TAG, "Connected to AP");
        break;
      case WIFI_EVENT_STA_DISCONNECTED:
        ESP_LOGW(TAG, "Disconnected. Retrying...");
        esp_wifi_connect();
        break;
      default:
        break;
    }
  }
  else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
  {
    ip_event_got_ip_t* event = (ip_event_got_ip_t*)event_data;
    ESP_LOGI(TAG, "Got IP: " IPSTR, IP2STR(&event->ip_info.ip));
    self->connected_ = true;
    xEventGroupSetBits(wifi_event_group, WIFI_CONNECTED_BIT);
  }
}

void WiFiProvisioningManager::startBLEProvisioning()
{
  // wifi_prov_mgr_config_t config = {
  //     .scheme = wifi_prov_scheme_ble,
  //     .scheme_event_handler = WIFI_PROV_EVENT_HANDLER_NONE,
  // };

  // ESP_ERROR_CHECK(wifi_prov_mgr_init(config));

  // Nombre BLE visible en la app de Espressif
  const char* device_name = "ESP32-SensorHub";
#ifdef CONFIG_WIFI_PROV_TRANSPORT_BLE
  wifi_prov_scheme_ble_set_service_uuid((uint8_t*)"12345678-1234-5678-1234-56789abcdef0");
#else
  ESP_LOGW(TAG, "CONFIG_WIFI_PROV_TRANSPORT_BLE disabled: skipping BLE service UUID set");
#endif
  ESP_ERROR_CHECK(
      wifi_prov_mgr_start_provisioning(WIFI_PROV_SECURITY_1, "abcd1234", device_name, NULL));

  ESP_LOGI(TAG, "Provisioning started, use ESP BLE Provisioning App.");
}

void WiFiProvisioningManager::waitForCredentials()
{
  ESP_LOGI(TAG, "Waiting for provisioning to complete...");
  wifi_prov_mgr_wait();
  ESP_LOGI(TAG, "Provisioning finished. Connecting to Wi-Fi...");
}

esp_err_t WiFiProvisioningManager::connectToWiFi()
{
  wifi_config_t wifi_cfg;
  esp_wifi_get_config(WIFI_IF_STA, &wifi_cfg);
  ESP_LOGI(TAG, "Connecting to SSID: %s", wifi_cfg.sta.ssid);

  ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
  ESP_ERROR_CHECK(esp_wifi_start());

  EventBits_t bits = xEventGroupWaitBits(wifi_event_group, WIFI_CONNECTED_BIT, pdFALSE, pdFALSE,
                                         pdMS_TO_TICKS(15000));

  if (bits & WIFI_CONNECTED_BIT)
  {
    ESP_LOGI(TAG, "Wi-Fi Connected!");
    connected_ = true;
    return ESP_OK;
  }
  else
  {
    ESP_LOGE(TAG, "Wi-Fi Connection failed!");
    return ESP_FAIL;
  }
}

bool WiFiProvisioningManager::isProvisioned() const
{
  return provisioned_;
}
