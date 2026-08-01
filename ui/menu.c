#include <furi.h>
#include "menu.h"

static const char* menu_items[] = {
    "Scanner",
    "Historique",
    "Parametres",
    "A propos",
};

static const char* scanner_devices[] = {
    "iPhone",
    "AirPods",
    "Apple Watch",
};

void menu_init(void) {
    FURI_LOG_I("MENU", "Menu initialise !");
}

const char* menu_get_title(void) {
    return "BLE Radar+";
}

const char* menu_get_item(uint8_t index) {
    return menu_items[index];
}

uint8_t menu_get_count(void) {
    return sizeof(menu_items) / sizeof(menu_items[0]);
}

const char* scanner_get_device(uint8_t index) {
    return scanner_devices[index];
}

uint8_t scanner_get_count(void) {
    return sizeof(scanner_devices) / sizeof(scanner_devices[0]);
}