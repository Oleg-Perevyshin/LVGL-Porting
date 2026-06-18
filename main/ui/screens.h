#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *settings_sta_ssid_list;
    lv_obj_t *settings_sta_scan_ssid;
    lv_obj_t *settings_sta_psk;
    lv_obj_t *settings_sta_is_dhcp;
    lv_obj_t *settings_sta_ip;
    lv_obj_t *settings_sta_ms;
    lv_obj_t *settings_sta_gw;
    lv_obj_t *settings_ap_ssid;
    lv_obj_t *settings_ap_psk;
    lv_obj_t *settings_ap_ip;
    lv_obj_t *settings_ap_ms;
    lv_obj_t *settings_ap_gw;
    lv_obj_t *settings_keyboard;
    lv_obj_t *obj0;
} objects_t;

extern objects_t objects;

enum ScreensEnum {
    SCREEN_ID_MAIN = 1,
};

void create_screen_main();
void tick_screen_main();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/