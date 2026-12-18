#include <stdio.h>
#include "sensor_manager.h"
#include "data_processing.h"
#include "data_logger.h"
#include "configuration.h"
#include "device_state.h"
#include "checksum.h"

int main(void)
{
    SensorData sample;
    DataLogger logger;
    DeviceConfiguration config;
    DeviceController device;
    float readings[] = {22.1f, 23.5f, 24.0f};

    configuration_set_defaults(&config);
    logger_init(&logger);
    device_init(&device);
    (void)device_transition(&device, DEVICE_IDLE);
    (void)sensor_collect(&sample, 1U);
    (void)logger_push(&logger, &sample);

    printf("Embedded Telemetry Demo\n");
    printf("Device: %s\n", config.device_name);
    printf("Temperature: %.1f C, pressure: %.1f kPa, voltage: %.1f V\n",
           sample.temperature_c, sample.pressure_kpa, sample.supply_voltage_v);
    printf("Average temperature: %.2f C\n",
           calculate_average(readings, 3U));
    printf("CRC example: 0x%04X\n", checksum_crc16((const unsigned char *)"demo", 4U));
    return 0;
}
