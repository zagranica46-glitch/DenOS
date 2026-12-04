#include <Arduino.h>
#include <lvgl.h>
#include <Arduino_GFX_Library.h>

// Пины SPI для Waveshare ESP32-C5-LCD-1.47
#define GFX_BL 23
Arduino_DataBus *bus = new Arduino_ESP32SPI(21 /* DC */, 22 /* CS */, 19 /* SCK */, 20 /* MOSI */, GFX_NOT_DEFINED /* MISO */);
Arduino_GFX *gfx = new Arduino_ST7789(bus, 18 /* RST */, 0 /* rotation */, true /* IPS */, 172 /* width */, 320 /* height */, 34 /* col offset 1 */, 0 /* row offset 1 */, 34 /* col offset 2 */, 0 /* row offset 2 */);

void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);
    gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)px_map, w, h);
    lv_display_flush_ready(disp);
}

void build_denos_ui() {
    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x0A0E17), 0);

    // Верхний Status Bar (под ширину 172px)
    lv_obj_t *status_bar = lv_obj_create(scr);
    lv_obj_set_size(status_bar, 172, 24);
    lv_obj_set_style_bg_opa(status_bar, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(status_bar, 0, 0);
    lv_obj_set_style_pad_all(status_bar, 0, 0);

    lv_obj_t *time_lbl = lv_label_create(status_bar);
    lv_label_set_text(time_lbl, "9:41");
    lv_obj_set_style_text_color(time_lbl, lv_color_hex(0xFFFFFF), 0);
    lv_obj_align(time_lbl, LV_ALIGN_LEFT_MID, 10, 0);

    lv_obj_t *os_lbl = lv_label_create(status_bar);
    lv_label_set_text(os_lbl, "DenOS");
    lv_obj_set_style_text_color(os_lbl, lv_color_hex(0x30D158), 0);
    lv_obj_align(os_lbl, LV_ALIGN_RIGHT_MID, -10, 0);

    // Нижний Dock в стиле iOS (152x54px)
    lv_obj_t *dock = lv_obj_create(scr);
    lv_obj_set_size(dock, 152, 54);
    lv_obj_align(dock, LV_ALIGN_BOTTOM_MID, 0, -8);
    lv_obj_set_style_radius(dock, 16, 0);
    lv_obj_set_style_bg_color(dock, lv_color_hex(0x2C2C2E), 0);
    lv_obj_set_style_bg_opa(dock, LV_OPA_80, 0);
    lv_obj_set_style_border_width(dock, 0, 0);
}

void setup() {
    Serial.begin(115200);
    gfx->begin();
    gfx->fillScreen(BLACK);

    // Безопасная яркость подсветки (<50% по рекомендации Waveshare)
    pinMode(GFX_BL, OUTPUT);
    analogWrite(GFX_BL, 110);

    lv_init();
    static uint8_t buf[172 * 20 * 2];
    lv_display_t *disp = lv_display_create(172, 320);
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_PARTIAL);

    build_denos_ui();
}

void loop() {
    lv_timer_handler();
    delay(5);
}
