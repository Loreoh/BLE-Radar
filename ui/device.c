#include "device.h"

static Device devices[] = {
    {
        .name = "iPhone",
        .rssi = -42,
        .vendor = "Apple",
    },
    {
        .name = "AirPods Pro",
        .rssi = -57,
        .vendor = "Apple",
    },
    {
        .name = "Galaxy S25",
        .rssi = -71,
        .vendor = "Samsung",
    },
};

const Device* device_get(uint8_t index) {
    return &devices[index];
}

uint8_t device_count(void) {
    return sizeof(devices) / sizeof(devices[0]);
}