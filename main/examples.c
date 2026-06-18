/* main/examples.c */
#include "esp_lvgl_port.h"
/* ********************************************************************************************************** */
/* Демонстрационная функция кнопки */
static int8_t    btn_counter = 0;
static lv_obj_t* label_dec   = NULL;
static lv_obj_t* label_inc   = NULL;
static lv_obj_t* value_label = NULL;
static void      update_all_labels(void) {
  /* Обновляем текст на всех лейблах */
  if(label_dec) { lv_label_set_text_fmt(label_dec, "Decrement: %d", btn_counter); }
  if(label_inc) { lv_label_set_text_fmt(label_inc, "Increment: %d", btn_counter); }
  if(value_label) { lv_label_set_text_fmt(value_label, "Value: %d", btn_counter); }
}
static void btn_decrement_cb(lv_event_t* e) {
  lv_event_code_t code = lv_event_get_code(e);
  if(code == LV_EVENT_CLICKED) {
    btn_counter--;
    update_all_labels();
  }
}
static void btn_increment_cb(lv_event_t* e) {
  lv_event_code_t code = lv_event_get_code(e);
  if(code == LV_EVENT_CLICKED) {
    btn_counter++;
    update_all_labels();
  }
}
void example_button(void) {
  lv_obj_t* scr     = lv_screen_active();
  /* Первая кнопка - декремент */
  lv_obj_t* btn_dec = lv_button_create(scr);
  lv_obj_align(btn_dec, LV_ALIGN_TOP_LEFT, 10, 10);
  lv_obj_set_size(btn_dec, 150, 50);
  lv_obj_add_event_cb(btn_dec, btn_decrement_cb, LV_EVENT_ALL, NULL);
  label_dec = lv_label_create(btn_dec);
  lv_label_set_text(label_dec, "Decrement: 0");
  lv_obj_center(label_dec);
  /* Вторая кнопка - инкремент */
  lv_obj_t* btn_inc = lv_button_create(scr);
  lv_obj_align(btn_inc, LV_ALIGN_TOP_RIGHT, -10, 10);
  lv_obj_set_size(btn_inc, 150, 50);
  lv_obj_add_event_cb(btn_inc, btn_increment_cb, LV_EVENT_ALL, NULL);
  label_inc = lv_label_create(btn_inc);
  lv_label_set_text(label_inc, "Increment: 0");
  lv_obj_center(label_inc);
  /* Отображение текущего значения большим шрифтом */
  value_label = lv_label_create(scr);
  lv_label_set_text_fmt(value_label, "Value: %d", btn_counter);
  lv_obj_set_style_text_font(value_label, &lv_font_montserrat_24, 0);
  lv_obj_align(value_label, LV_ALIGN_TOP_MID, 0, 10);
}


/* Демонстрационная функция диаграммы рассеяния */
/* This demo UI is adapted from LVGL official example: https://docs.lvgl.io/master/examples.html#scatter-chart */
static void add_data(lv_timer_t* timer) {
  lv_obj_t*          chart = (lv_obj_t*) lv_timer_get_user_data(timer);
  lv_chart_series_t* ser   = lv_chart_get_series_next(chart, NULL);
  if(ser) lv_chart_set_next_value2(chart, ser, lv_rand(0, 500), lv_rand(0, 250));
}
void example_scatter_chart(void) {
  lv_obj_t* scr   = lv_screen_active();
  lv_obj_t* chart = lv_chart_create(scr);
  lv_obj_set_size(chart, 500, 250);
  lv_obj_align(chart, LV_ALIGN_CENTER, 0, 0);
  lv_chart_set_type(chart, LV_CHART_TYPE_SCATTER);
  lv_chart_set_axis_range(chart, LV_CHART_AXIS_PRIMARY_X, 0, 500);
  lv_chart_set_axis_range(chart, LV_CHART_AXIS_PRIMARY_Y, 0, 250);
  lv_chart_set_point_count(chart, 10);
  /* Включаем сетку */
  lv_chart_set_div_line_count(chart, 10, 20);
  /* Добавляем серию и заполняем начальными данными */
  lv_chart_series_t* ser = lv_chart_add_series(chart, lv_color_hex(0x00FF00), LV_CHART_AXIS_PRIMARY_Y);
  for(int i = 0; i < 10; i++) { lv_chart_set_next_value2(chart, ser, lv_rand(0, 500), lv_rand(0, 250)); }
  /* Запускаем таймер обновления */
  lv_timer_create(add_data, 50, chart);
}