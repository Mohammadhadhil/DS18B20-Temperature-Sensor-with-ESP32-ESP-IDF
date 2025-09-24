#include <inttypes.h>
#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <ds18x20.h>
#include <esp_log.h>
#include <esp_err.h>

#define  CONFIG_EXAMPLE_ONEWIRE_GPIO 5
#define  CONFIG_EXAMPLE_DS18X20_MAX_SENSORS 4

extern const gpio_num_t SENSOR_GPIO = CONFIG_EXAMPLE_ONEWIRE_GPIO;

extern const int MAX_SENSORS = CONFIG_EXAMPLE_DS18X20_MAX_SENSORS;
extern const int RESCAN_INTERVAL = 8;
extern const uint32_t LOOP_DELAY_MS = 500;

extern const char *TAG = "ds18x20_read_task";

extern const char *sensor_type(uint8_t family_id)
{
    switch (family_id)
    {
        case DS18X20_FAMILY_DS18S20:
            return "DS18S20";
        case DS18X20_FAMILY_DS1822:
            return "DS1822";
        case DS18X20_FAMILY_DS18B20:
            return "DS18B20";
        case DS18X20_FAMILY_MAX31850:
            return "MAX31850";
    }
    return "Unknown";
}

void ds18x20_read_task(void *pvParameter);
// {
//     onewire_addr_t addrs[MAX_SENSORS];
//     float temps[MAX_SENSORS];
//     size_t sensor_count = 0;

//     // There is no special initialization required before using the ds18x20
//     // routines.  However, we make sure that the internal pull-up resistor is
//     // enabled on the GPIO pin so that one can connect up a sensor without
//     // needing an external pull-up (Note: The internal (~47k) pull-ups of the
//     // ESP do appear to work, at least for simple setups (one or two sensors
//     // connected with short leads), but do not technically meet the pull-up
//     // requirements from the ds18x20 datasheet and may not always be reliable.
//     // For a real application, a proper 4.7k external pull-up resistor is
//     // recommended instead!)

//     //gpio_set_pull_mode(SENSOR_GPIO, GPIO_PULLUP_ONLY);

//     esp_err_t res;
//     while (1)
//     {
//         // Every RESCAN_INTERVAL samples, check to see if the sensors connected
//         // to our bus have changed.
//         res = ds18x20_scan_devices(SENSOR_GPIO, addrs, MAX_SENSORS, &sensor_count);
//         if (res != ESP_OK)
//         {
//             ESP_LOGE(TAG, "Sensors scan error %d (%s)", res, esp_err_to_name(res));
//             continue;
//         }

//         if (!sensor_count)
//         {
//             ESP_LOGW(TAG, "No sensors detected!");
//             continue;
//         }

//         ESP_LOGI(TAG, "%d sensors detected", sensor_count);

//         // If there were more sensors found than we have space to handle,
//         // just report the first MAX_SENSORS..
//         if (sensor_count > MAX_SENSORS)
//             sensor_count = MAX_SENSORS;

//         // Do a number of temperature samples, and print the results.
//         for (int i = 0; i < RESCAN_INTERVAL; i++)
//         {
//             ESP_LOGI(TAG, "Measuring...");

//             res = ds18x20_measure_and_read_multi(SENSOR_GPIO, addrs, sensor_count, temps);
//             if (res != ESP_OK)
//             {
//                 ESP_LOGE(TAG, "Sensors read error %d (%s)", res, esp_err_to_name(res));
//                 continue;
//             }

//             for (int j = 0; j < sensor_count; j++)
//             {
//                 float temp_c = temps[j];
//                 float temp_f = (temp_c * 1.8) + 32;
//                 // Float is used in printf(). You need non-default configuration in
//                 // sdkconfig for ESP8266, which is enabled by default for this
//                 // example. See sdkconfig.defaults.esp8266
//                 ESP_LOGI(TAG, "Sensor %08" PRIx32 "%08" PRIx32 " (%s) reports %.3f°C (%.3f°F)",
//                          (uint32_t)(addrs[j] >> 32), (uint32_t)addrs[j],
//                          sensor_type(addrs[j]),
//                          temp_c, temp_f);
//             }

//             // Wait for a little bit between each sample (note that the
//             // ds18x20_measure_and_read_multi operation already takes at
//             // least 750ms to run, so this is on top of that delay).
//             vTaskDelay(pdMS_TO_TICKS(LOOP_DELAY_MS));
//         }
//     }
// }

void app_main()
{
    xTaskCreate(ds18x20_read_task, "ds18x20_read_task", configMINIMAL_STACK_SIZE * 4, NULL, 5, NULL);
}


// void app_main()
// {
//     // Create task for DS18x20 sensor test
//     xTaskCreate(ds18x20_read_task, "ds18x20_read_task", configMINIMAL_STACK_SIZE * 4, NULL, 5, NULL);
// }


// #include <stdio.h>
// #include <freertos/FreeRTOS.h>
// #include <freertos/task.h>
// #include "ds18x20.h"  // Your driver header
// #include "esp_log.h"

// static const char *TAG = "app";

// // GPIO for the 1-Wire bus
// static const gpio_num_t ONE_WIRE_GPIO = GPIO_NUM_4;

// // Sensor addresses (64-bit, replace with your actual addresses, e.g., 0x280123456789ABCDULL)
// static const onewire_addr_t sensor1_addr = 0xcc0417b1f281ff28;  // For temperature1
// static const onewire_addr_t sensor2_addr = 0xea0517b1ab21ff28;  // For temperature2

// // Global temperature variables (can be extern if needed for Modbus)
// float temperature1 = -127.0f;
// float temperature2 = -127.0f;

// // Function to get temperatures from the two specific sensors
// void get_temperatures(void) {
//     esp_err_t err;

//     // Measure and read for sensor 1
//     err = ds18x20_measure_and_read(ONE_WIRE_GPIO, sensor1_addr, &temperature1);
//     if (err != ESP_OK) {
//         ESP_LOGE(TAG, "Error reading sensor 1 (addr: %016" PRIx64 "): %s", sensor1_addr, esp_err_to_name(err));
//         temperature1 = -127.0f;  // Error value
//     }

//     // Measure and read for sensor 2
//     err = ds18x20_measure_and_read(ONE_WIRE_GPIO, sensor2_addr, &temperature2);
//     if (err != ESP_OK) {
//         ESP_LOGE(TAG, "Error reading sensor 2 (addr: %016" PRIx64 "): %s", sensor2_addr, esp_err_to_name(err));
//         temperature2 = -127.0f;  // Error value
//     }

//     // Log for debugging (remove if not needed)
//     ESP_LOGI(TAG, "Temperature 1: %.2f °C", temperature1);
//     ESP_LOGI(TAG, "Temperature 2: %.2f °C", temperature2);
// }

// void app_main(void) {
//     // No explicit init needed for OneWire (handled internally by driver)

//     while (1) {
//         get_temperatures();  // Update temperatures
//         // TODO: Integrate with your Modbus function here, e.g., update_modbus_registers();
//         vTaskDelay(pdMS_TO_TICKS(100));  // Update every 1 second (adjust as needed)
//     }
// }