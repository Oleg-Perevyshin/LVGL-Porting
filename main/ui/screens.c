#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;
lv_obj_t *tick_value_change_obj;

static void event_handler_cb_main_settings_sta_ssid_list(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            bool value = lv_obj_has_state(ta, LV_STATE_CHECKED);
            assignBooleanProperty(flowState, 7, 3, value, "Failed to assign Checked state");
        }
    }
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 7, 0, e);
    }
}

static void event_handler_cb_main_settings_sta_scan_ssid(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 8, 0, e);
    }
}

static void event_handler_cb_main_settings_sta_psk(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 10, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)1;
        flowPropagateValueLVGLEvent(flowState, 10, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 10, 1, e);
    }
}

static void event_handler_cb_main_settings_sta_is_dhcp(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 11, 0, e);
    }
}

static void event_handler_cb_main_settings_sta_ip(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 12, 5, value, "Failed to assign Text in Textarea widget");
        }
    }
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 12, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 12, 1, e);
    }
}

static void event_handler_cb_main_settings_sta_ms(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 13, 5, value, "Failed to assign Text in Textarea widget");
        }
    }
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 13, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 13, 1, e);
    }
}

static void event_handler_cb_main_settings_sta_gw(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 14, 5, value, "Failed to assign Text in Textarea widget");
        }
    }
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 14, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 14, 1, e);
    }
}

static void event_handler_cb_main_settings_ap_ssid(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 17, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 17, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 17, 1, e);
    }
}

static void event_handler_cb_main_settings_ap_psk(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 18, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 18, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 18, 1, e);
    }
}

static void event_handler_cb_main_settings_ap_ip(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 19, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 19, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 19, 1, e);
    }
}

static void event_handler_cb_main_settings_ap_ms(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 20, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 20, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 20, 1, e);
    }
}

static void event_handler_cb_main_settings_ap_gw(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 21, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    
    if (event == LV_EVENT_FOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 21, 0, e);
    }
    if (event == LV_EVENT_DEFOCUSED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 21, 1, e);
    }
}

void create_screen_main() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 800, 480);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_tabview_create(parent_obj);
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 800, 480);
            lv_tabview_set_tab_bar_position(obj, LV_DIR_TOP);
            lv_tabview_set_tab_bar_size(obj, 32);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_FLOATING);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Main");
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            lv_obj_set_pos(obj, 0, -8);
                            lv_obj_set_size(obj, 760, 416);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                        }
                    }
                }
                {
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Settings");
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            lv_obj_set_pos(obj, 0, -8);
                            lv_obj_set_size(obj, 370, 416);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 118, -16);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "STA Mode");
                                }
                                {
                                    // settings_sta_ssid_list
                                    lv_obj_t *obj = lv_dropdown_create(parent_obj);
                                    objects.settings_sta_ssid_list = obj;
                                    lv_obj_set_pos(obj, 0, 10);
                                    lv_obj_set_size(obj, 216, LV_SIZE_CONTENT);
                                    lv_dropdown_set_options(obj, "");
                                    lv_dropdown_set_selected(obj, 0);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_settings_sta_ssid_list, LV_EVENT_ALL, flowState);
                                    lv_obj_set_style_text_letter_space(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                                {
                                    // settings_sta_scan_ssid
                                    lv_obj_t *obj = lv_button_create(parent_obj);
                                    objects.settings_sta_scan_ssid = obj;
                                    lv_obj_set_pos(obj, 230, 10);
                                    lv_obj_set_size(obj, 96, 42);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_settings_sta_scan_ssid, LV_EVENT_ALL, flowState);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 0, 0);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text(obj, "Scan SSID");
                                        }
                                    }
                                }
                                {
                                    // settings_sta_psk
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.settings_sta_psk = obj;
                                    lv_obj_set_pos(obj, 0, 60);
                                    lv_obj_set_size(obj, 216, 42);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_placeholder_text(obj, "Password");
                                    lv_textarea_set_one_line(obj, true);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_settings_sta_psk, LV_EVENT_ALL, flowState);
                                    lv_obj_set_style_text_letter_space(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                                {
                                    // settings_sta_is_dhcp
                                    lv_obj_t *obj = lv_checkbox_create(parent_obj);
                                    objects.settings_sta_is_dhcp = obj;
                                    lv_obj_set_pos(obj, 243, 71);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_checkbox_set_text(obj, "DHCP");
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_settings_sta_is_dhcp, LV_EVENT_ALL, flowState);
                                }
                                {
                                    // settings_sta_ip
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.settings_sta_ip = obj;
                                    lv_obj_set_pos(obj, 0, 110);
                                    lv_obj_set_size(obj, 326, 42);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_placeholder_text(obj, "IP Address");
                                    lv_textarea_set_one_line(obj, true);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_settings_sta_ip, LV_EVENT_ALL, flowState);
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                                    lv_obj_set_style_text_letter_space(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                                {
                                    // settings_sta_ms
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.settings_sta_ms = obj;
                                    lv_obj_set_pos(obj, 0, 160);
                                    lv_obj_set_size(obj, 326, 42);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_placeholder_text(obj, "Network Mask");
                                    lv_textarea_set_one_line(obj, true);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_settings_sta_ms, LV_EVENT_ALL, flowState);
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                                    lv_obj_set_style_text_letter_space(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                                {
                                    // settings_sta_gw
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.settings_sta_gw = obj;
                                    lv_obj_set_pos(obj, 0, 210);
                                    lv_obj_set_size(obj, 326, 42);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_placeholder_text(obj, "Gatway");
                                    lv_textarea_set_one_line(obj, true);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_settings_sta_gw, LV_EVENT_ALL, flowState);
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                                    lv_obj_set_style_text_letter_space(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            lv_obj_set_pos(obj, 390, -8);
                            lv_obj_set_size(obj, 370, 416);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 122, -16);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "AP Mode");
                                }
                                {
                                    // settings_ap_ssid
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.settings_ap_ssid = obj;
                                    lv_obj_set_pos(obj, 0, 10);
                                    lv_obj_set_size(obj, 326, 42);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_placeholder_text(obj, "AP SSID");
                                    lv_textarea_set_one_line(obj, true);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_settings_ap_ssid, LV_EVENT_ALL, flowState);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_letter_space(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                                {
                                    // settings_ap_psk
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.settings_ap_psk = obj;
                                    lv_obj_set_pos(obj, 0, 60);
                                    lv_obj_set_size(obj, 326, 42);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_placeholder_text(obj, "Password");
                                    lv_textarea_set_one_line(obj, true);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_settings_ap_psk, LV_EVENT_ALL, flowState);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_letter_space(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                                {
                                    // settings_ap_ip
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.settings_ap_ip = obj;
                                    lv_obj_set_pos(obj, 0, 110);
                                    lv_obj_set_size(obj, 326, 42);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_placeholder_text(obj, "IP Address");
                                    lv_textarea_set_one_line(obj, true);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_settings_ap_ip, LV_EVENT_ALL, flowState);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_letter_space(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                                {
                                    // settings_ap_ms
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.settings_ap_ms = obj;
                                    lv_obj_set_pos(obj, 0, 160);
                                    lv_obj_set_size(obj, 326, 42);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_placeholder_text(obj, "Network Mask");
                                    lv_textarea_set_one_line(obj, true);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_settings_ap_ms, LV_EVENT_ALL, flowState);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_letter_space(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                                {
                                    // settings_ap_gw
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.settings_ap_gw = obj;
                                    lv_obj_set_pos(obj, 0, 210);
                                    lv_obj_set_size(obj, 326, 42);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_placeholder_text(obj, "Gateway");
                                    lv_textarea_set_one_line(obj, true);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_settings_ap_gw, LV_EVENT_ALL, flowState);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_letter_space(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_spinner_create(parent_obj);
                            objects.obj0 = obj;
                            lv_obj_set_pos(obj, 330, 125);
                            lv_obj_set_size(obj, 100, 100);
                            lv_spinner_set_anim_params(obj, 1000, 60);
                        }
                        {
                            // settings_keyboard
                            lv_obj_t *obj = lv_keyboard_create(parent_obj);
                            objects.settings_keyboard = obj;
                            lv_obj_set_pos(obj, 0, 0);
                            lv_obj_set_size(obj, 760, 135);
                        }
                    }
                }
                {
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Help");
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            lv_obj_set_pos(obj, 0, -8);
                            lv_obj_set_size(obj, 760, 416);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                        }
                    }
                }
            }
        }
    }
    
    tick_screen_main();
}

void tick_screen_main() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
    {
        bool new_val = evalBooleanProperty(flowState, 7, 3, "Failed to evaluate Checked state");
        bool cur_val = lv_obj_has_state(objects.settings_sta_ssid_list, LV_STATE_CHECKED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.settings_sta_ssid_list;
            if (new_val) lv_obj_add_state(objects.settings_sta_ssid_list, LV_STATE_CHECKED);
            else lv_obj_clear_state(objects.settings_sta_ssid_list, LV_STATE_CHECKED);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalStringArrayPropertyAndJoin(flowState, 7, 4, "Failed to evaluate Options in Dropdown widget", "\n");
        const char *cur_val = lv_dropdown_get_options(objects.settings_sta_ssid_list);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.settings_sta_ssid_list;
            lv_dropdown_set_options(objects.settings_sta_ssid_list, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 10, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.settings_sta_psk);
        uint32_t max_length = lv_textarea_get_max_length(objects.settings_sta_psk);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.settings_sta_psk;
            lv_textarea_set_text(objects.settings_sta_psk, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 12, 4, "Failed to evaluate Disabled state");
        bool cur_val = lv_obj_has_state(objects.settings_sta_ip, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.settings_sta_ip;
            if (new_val) lv_obj_add_state(objects.settings_sta_ip, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.settings_sta_ip, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 12, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.settings_sta_ip, LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.settings_sta_ip;
            if (new_val) lv_obj_add_flag(objects.settings_sta_ip, LV_OBJ_FLAG_CLICKABLE);
            else lv_obj_clear_flag(objects.settings_sta_ip, LV_OBJ_FLAG_CLICKABLE);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 12, 5, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.settings_sta_ip);
        uint32_t max_length = lv_textarea_get_max_length(objects.settings_sta_ip);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.settings_sta_ip;
            lv_textarea_set_text(objects.settings_sta_ip, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 13, 4, "Failed to evaluate Disabled state");
        bool cur_val = lv_obj_has_state(objects.settings_sta_ms, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.settings_sta_ms;
            if (new_val) lv_obj_add_state(objects.settings_sta_ms, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.settings_sta_ms, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 13, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.settings_sta_ms, LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.settings_sta_ms;
            if (new_val) lv_obj_add_flag(objects.settings_sta_ms, LV_OBJ_FLAG_CLICKABLE);
            else lv_obj_clear_flag(objects.settings_sta_ms, LV_OBJ_FLAG_CLICKABLE);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 13, 5, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.settings_sta_ms);
        uint32_t max_length = lv_textarea_get_max_length(objects.settings_sta_ms);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.settings_sta_ms;
            lv_textarea_set_text(objects.settings_sta_ms, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 14, 4, "Failed to evaluate Disabled state");
        bool cur_val = lv_obj_has_state(objects.settings_sta_gw, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.settings_sta_gw;
            if (new_val) lv_obj_add_state(objects.settings_sta_gw, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.settings_sta_gw, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 14, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.settings_sta_gw, LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.settings_sta_gw;
            if (new_val) lv_obj_add_flag(objects.settings_sta_gw, LV_OBJ_FLAG_CLICKABLE);
            else lv_obj_clear_flag(objects.settings_sta_gw, LV_OBJ_FLAG_CLICKABLE);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 14, 5, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.settings_sta_gw);
        uint32_t max_length = lv_textarea_get_max_length(objects.settings_sta_gw);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.settings_sta_gw;
            lv_textarea_set_text(objects.settings_sta_gw, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 17, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.settings_ap_ssid);
        uint32_t max_length = lv_textarea_get_max_length(objects.settings_ap_ssid);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.settings_ap_ssid;
            lv_textarea_set_text(objects.settings_ap_ssid, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 18, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.settings_ap_psk);
        uint32_t max_length = lv_textarea_get_max_length(objects.settings_ap_psk);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.settings_ap_psk;
            lv_textarea_set_text(objects.settings_ap_psk, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 19, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.settings_ap_ip);
        uint32_t max_length = lv_textarea_get_max_length(objects.settings_ap_ip);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.settings_ap_ip;
            lv_textarea_set_text(objects.settings_ap_ip, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 20, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.settings_ap_ms);
        uint32_t max_length = lv_textarea_get_max_length(objects.settings_ap_ms);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.settings_ap_ms;
            lv_textarea_set_text(objects.settings_ap_ms, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 21, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.settings_ap_gw);
        uint32_t max_length = lv_textarea_get_max_length(objects.settings_ap_gw);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.settings_ap_gw;
            lv_textarea_set_text(objects.settings_ap_gw, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 22, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.obj0, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj0;
            if (new_val) lv_obj_add_flag(objects.obj0, LV_OBJ_FLAG_HIDDEN);
            else lv_obj_clear_flag(objects.obj0, LV_OBJ_FLAG_HIDDEN);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = evalBooleanProperty(flowState, 23, 3, "Failed to evaluate Hidden flag");
        bool cur_val = lv_obj_has_flag(objects.settings_keyboard, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.settings_keyboard;
            if (new_val) lv_obj_add_flag(objects.settings_keyboard, LV_OBJ_FLAG_HIDDEN);
            else lv_obj_clear_flag(objects.settings_keyboard, LV_OBJ_FLAG_HIDDEN);
            tick_value_change_obj = NULL;
        }
    }
}


static const char *screen_names[] = { "Main" };
static const char *object_names[] = { "main", "settings_sta_ssid_list", "settings_sta_scan_ssid", "settings_sta_psk", "settings_sta_is_dhcp", "settings_sta_ip", "settings_sta_ms", "settings_sta_gw", "settings_ap_ssid", "settings_ap_psk", "settings_ap_ip", "settings_ap_ms", "settings_ap_gw", "settings_keyboard", "obj0" };


typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
};
void tick_screen(int screen_index) {
    tick_screen_funcs[screen_index]();
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen_funcs[screenId - 1]();
}

void create_screens() {
    eez_flow_init_screen_names(screen_names, sizeof(screen_names) / sizeof(const char *));
    eez_flow_init_object_names(object_names, sizeof(object_names) / sizeof(const char *));
    
    lv_disp_t *dispp = lv_disp_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), false, LV_FONT_DEFAULT);
    lv_disp_set_theme(dispp, theme);
    
    create_screen_main();
}
