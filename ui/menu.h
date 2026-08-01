#pragma once

#include <stdint.h>

void menu_init(void);

const char* menu_get_title(void);

const char* menu_get_item(uint8_t index);

uint8_t menu_get_count(void);

/* Scanner */

const char* scanner_get_device(uint8_t index);

uint8_t scanner_get_count(void);