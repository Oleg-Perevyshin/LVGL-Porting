#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations



// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_STA_SSID_LIST = 0,
    FLOW_GLOBAL_VARIABLE_IS_SCANNING = 1,
    FLOW_GLOBAL_VARIABLE_IS_EDITING = 2,
    FLOW_GLOBAL_VARIABLE_ACTIVE_FIELD = 3,
    FLOW_GLOBAL_VARIABLE_EDITING_TEXT = 4
};

// Native global variables

extern const char *get_var_sta_ssid();
extern void set_var_sta_ssid(const char *value);
extern const char *get_var_sta_psk();
extern void set_var_sta_psk(const char *value);
extern bool get_var_is_dhcp();
extern void set_var_is_dhcp(bool value);
extern const char *get_var_sta_ip();
extern void set_var_sta_ip(const char *value);
extern const char *get_var_sta_ms();
extern void set_var_sta_ms(const char *value);
extern const char *get_var_sta_gw();
extern void set_var_sta_gw(const char *value);
extern const char *get_var_ap_ssid();
extern void set_var_ap_ssid(const char *value);
extern const char *get_var_ap_psk();
extern void set_var_ap_psk(const char *value);
extern const char *get_var_ap_ip();
extern void set_var_ap_ip(const char *value);
extern const char *get_var_ap_ms();
extern void set_var_ap_ms(const char *value);
extern const char *get_var_ap_gw();
extern void set_var_ap_gw(const char *value);


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/