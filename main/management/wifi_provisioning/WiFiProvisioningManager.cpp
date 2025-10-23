#include "WiFiProvisioningManager.hpp"

#include "esp_log.h"
#include "wifi_provisioning/scheme_softap.h"

WiFiProvisioningManager::WiFiProvisioningManager()
{
  ESP_ERROR_CHECK(esp_event_loop_create_default());
  ESP_ERROR_CHECK(esp_event_handler_register(WIFI_PROV_EVENT, ESP_EVENT_ANY_ID,
                                             &WiFiProvisioningManager::eventHandler, this));
  ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID,
                                             &WiFiProvisioningManager::eventHandler, this));
  ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP,
                                             &WiFiProvisioningManager::eventHandler, this));
}

WiFiProvisioningManager::~WiFiProvisioningManager()
{
  endProvisioning();
}

esp_err_t WiFiProvisioningManager::beginProvisioning(const char* service_name, const char* pop)
{
  ESP_LOGI(TAG, "Iniciando provisión WiFi usando BLE...");

  wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(esp_wifi_init(&cfg));
  ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));

  bool provisioned = false;
  ESP_ERROR_CHECK(wifi_prov_mgr_is_provisioned(&provisioned));

  if (!provisioned)
  {
    ESP_LOGI(TAG, "Dispositivo no provisionado. Iniciando BLE provisioning...");

    wifi_prov_mgr_config_t prov_cfg = {.scheme = wifi_prov_scheme_softap,
                                       .scheme_event_handler = WIFI_PROV_EVENT_HANDLER_NONE};

    ESP_ERROR_CHECK(wifi_prov_mgr_init(prov_cfg));
    ESP_ERROR_CHECK(wifi_prov_mgr_start_provisioning(WIFI_PROV_SECURITY_1, (const void*)pop,
                                                     service_name, nullptr));

    return ESP_OK;
  }
  else
  {
    ESP_LOGI(TAG, "Dispositivo ya provisionado. Conectando a red guardada...");
    initWiFi();
    return ESP_OK;
  }
}

void WiFiProvisioningManager::initWiFi()
{
  ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
  ESP_ERROR_CHECK(esp_wifi_start());
  ESP_ERROR_CHECK(esp_wifi_connect());
}

esp_err_t WiFiProvisioningManager::waitForProvisioning()
{
  ESP_LOGI(TAG, "Esperando conexión WiFi...");
  while (!provisioning_done_)
  {
    vTaskDelay(pdMS_TO_TICKS(500));
  }
  return ESP_OK;
}

void WiFiProvisioningManager::endProvisioning()
{
  wifi_prov_mgr_deinit();
}

void WiFiProvisioningManager::eventHandler(void* arg, esp_event_base_t event_base, int32_t event_id,
                                           void* event_data)
{
  WiFiProvisioningManager* self = static_cast<WiFiProvisioningManager*>(arg);

  if (event_base == WIFI_PROV_EVENT)
  {
    switch (event_id)
    {
      case WIFI_PROV_START:
        ESP_LOGI(TAG, "Provisioning iniciado");
        break;
      case WIFI_PROV_CRED_RECV:
        ESP_LOGI(TAG, "Credenciales recibidas");
        break;
      case WIFI_PROV_CRED_SUCCESS:
        ESP_LOGI(TAG, "Provisioning exitoso");
        break;
      case WIFI_PROV_END:
        ESP_LOGI(TAG, "Provisioning finalizado");
        wifi_prov_mgr_stop_provisioning();
        self->initWiFi();
        break;
    }
  }
  else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_CONNECTED)
  {
    ESP_LOGI(TAG, "WiFi conectado");
  }
  else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
  {
    ESP_LOGI(TAG, "Dirección IP obtenida");
    self->provisioning_done_ = true;
  }
}
