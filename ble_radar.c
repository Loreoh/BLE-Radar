#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>

#include <ble_radar_icons.h>

#include "ui/menu.h"
#include "ui/device.h"

typedef enum {
    ScreenMenu,
    ScreenScanner,
} Screen;

typedef struct {
    Screen screen;

    uint8_t menu_selected;
    uint8_t scanner_selected;

    bool running;
} BleRadarApp;

static void draw_menu(Canvas* canvas, BleRadarApp* app) {

    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 18, 12, menu_get_title());

    canvas_set_font(canvas, FontSecondary);

    for(uint8_t i = 0; i < menu_get_count(); i++) {

        char line[64];

        snprintf(
            line,
            sizeof(line),
            "%c %s",
            (i == app->menu_selected) ? '>' : ' ',
            menu_get_item(i));

        canvas_draw_str(canvas, 8, 28 + i * 11, line);
    }
}

static void draw_scanner(Canvas* canvas, BleRadarApp* app) {

    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 8, 12, "Scanner BLE");

    canvas_set_font(canvas, FontSecondary);

    char line[64];

    snprintf(line, sizeof(line), "%u appareils", device_count());

    canvas_draw_str(canvas, 8, 24, line);

    for(uint8_t i = 0; i < device_count(); i++) {

        const Device* dev = device_get(i);

        snprintf(
            line,
            sizeof(line),
            "%c %.20s  %d",
            (i == app->scanner_selected) ? '>' : ' ',
            dev->name,
            (int)dev->rssi);

        canvas_draw_str(canvas, 8, 40 + i * 10, line);
    }
}

static void ble_radar_draw(Canvas* canvas, void* context) {

    BleRadarApp* app = context;

    canvas_clear(canvas);

    switch(app->screen) {

    case ScreenMenu:
        draw_menu(canvas, app);
        break;

    case ScreenScanner:
        draw_scanner(canvas, app);
        break;
    }
}

static void ble_radar_input(InputEvent* event, void* context) {

    BleRadarApp* app = context;

    if(event->type != InputTypePress)
        return;

    switch(app->screen) {

    case ScreenMenu:

        switch(event->key) {

        case InputKeyUp:
            if(app->menu_selected > 0)
                app->menu_selected--;
            break;

        case InputKeyDown:
            if(app->menu_selected + 1 < menu_get_count())
                app->menu_selected++;
            break;

        case InputKeyOk:

            if(app->menu_selected == 0)
                app->screen = ScreenScanner;

            break;

        case InputKeyBack:
            app->running = false;
            break;

        default:
            break;
        }

        break;

    case ScreenScanner:

        switch(event->key) {

        case InputKeyUp:

            if(app->scanner_selected > 0)
                app->scanner_selected--;

            break;

        case InputKeyDown:

            if(app->scanner_selected + 1 < device_count())
                app->scanner_selected++;

            break;

        case InputKeyBack:

            app->screen = ScreenMenu;

            break;

        default:
            break;
        }

        break;
    }
}

int32_t ble_radar_app(void* p) {

    UNUSED(p);

    menu_init();

    BleRadarApp app = {
        .screen = ScreenMenu,
        .menu_selected = 0,
        .scanner_selected = 0,
        .running = true,
    };

    ViewPort* viewport = view_port_alloc();

    view_port_draw_callback_set(viewport, ble_radar_draw, &app);
    view_port_input_callback_set(viewport, ble_radar_input, &app);

    Gui* gui = furi_record_open(RECORD_GUI);

    gui_add_view_port(gui, viewport, GuiLayerFullscreen);

    while(app.running) {

        view_port_update(viewport);

        furi_delay_ms(20);
    }

    gui_remove_view_port(gui, viewport);

    view_port_free(viewport);

    furi_record_close(RECORD_GUI);

    return 0;
}