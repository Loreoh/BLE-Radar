#pragma once

#include <stdint.h>

typedef struct {
    char name[32];
    int8_t rssi;
    char vendor[32];
} Device;

const Device* device_get(uint8_t index);

uint8_t device_count(void);