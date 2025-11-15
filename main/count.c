#include <stdio.h>
#include "nvs_flash.h"
#include "nvs.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "CONTADOR_NVS";

void app_main(void)
{
    // -----------------------------
    // Inicializar NVS
    // -----------------------------
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    // -----------------------------
    // Abrir NVS en modo lectura/escritura
    // -----------------------------
    nvs_handle_t my_handle;
    ret = nvs_open("storage", NVS_READWRITE, &my_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error al abrir NVS (%s)", esp_err_to_name(ret));
        return;
    }

    // -----------------------------
    // Leer contador de reinicios
    // -----------------------------
    int32_t contador = 0;
    ret = nvs_get_i32(my_handle, "contador", &contador);
    if (ret == ESP_ERR_NVS_NOT_FOUND) {
        ESP_LOGI(TAG, "Contador no encontrado, iniciando en 0");
        contador = 0;
    } else if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error al leer contador (%s)", esp_err_to_name(ret));
        nvs_close(my_handle);
        return;
    } else {
        ESP_LOGI(TAG, "Contador leído de NVS: %ld", (long)contador);
    }

    // Incrementar contador de reinicios
    contador++;
    ESP_LOGI(TAG, "Numero de Reinicios: %ld", (long)contador);

    ret = nvs_set_i32(my_handle, "contador", contador);
    ESP_ERROR_CHECK(ret);

    // -----------------------------
    // Leer tiempo total en segundos
    // -----------------------------
    int32_t tiempo_total = 0;
    ret = nvs_get_i32(my_handle, "tiempo_total", &tiempo_total);
    if (ret == ESP_ERR_NVS_NOT_FOUND) {
        ESP_LOGI(TAG, "Tiempo total no encontrado, iniciando en 0");
        tiempo_total = 0;
    } else if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error al leer tiempo total (%s)", esp_err_to_name(ret));
        nvs_close(my_handle);
        return;
    } else {
        ESP_LOGI(TAG, "Tiempo total leído de NVS: %ld segundos", (long)tiempo_total);
    }

    // Confirmar cambios iniciales
    ret = nvs_commit(my_handle);
    ESP_ERROR_CHECK(ret);

    // -----------------------------
    // Loop principal: incrementar tiempo cada segundo
    // -----------------------------
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000)); // Espera 1 segundo

        tiempo_total++;
        ESP_LOGI(TAG, "Tiempo total encendido: %ld segundos", (long)tiempo_total);

        // Guardar tiempo total actualizado en NVS
        ret = nvs_set_i32(my_handle, "tiempo_total", tiempo_total);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "Error al guardar tiempo total (%s)", esp_err_to_name(ret));
        } else {
            nvs_commit(my_handle); // Confirmar escritura
        }
    }

    // -----------------------------
    // Cerrar NVS (nunca se llega aquí)
    // -----------------------------
    nvs_close(my_handle);
}
