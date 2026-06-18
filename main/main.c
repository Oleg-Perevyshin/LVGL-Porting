/* main/main_sunton.c */
/* Проект для экрана Sunton ESP32-8048S043 */
#include <driver/gpio.h>
#include <driver/i2c.h>
#include <esp_err.h>
#include <esp_heap_caps.h>
#include <esp_idf_version.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/idf_additions.h>
#include <freertos/semphr.h>
#include <freertos/task.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_rgb.h"
#include "esp_lcd_touch_gt911.h"
#include "esp_lvgl_port.h"

/* EEZ Studio UI */
#include "ui/ui.h"
#include "ui/vars.h"


static const char* TAG = "MAIN_SUNTON";

/* Разрешение дисплея и Touch панели */
#define LVGL_PORT_H_RES             (800)
#define LVGL_PORT_V_RES             (480)
#define TOUCH_H_RES                 (480)
#define TOUCH_V_RES                 (272)

/* Параметры задачи LVGL */
#define LVGL_PORT_TASK_CORE         (1)
#define LVGL_PORT_TASK_PRIORITY     (6)
#define LVGL_PORT_TASK_STACK_SIZE   (8 * 1024)
#define LVGL_PORT_TICK_PERIOD_MS    (5)
#define LVGL_PORT_TASK_MAX_DELAY_MS (50)

/* Конфигурация для GT911 И ПОДСВЕТКИ */
#define I2C_MASTER_NUM              (0)
#define I2C_MASTER_SDA_IO           GPIO_NUM_19
#define I2C_MASTER_SCL_IO           GPIO_NUM_20
#define I2C_MASTER_FREQ_HZ          (400000)
#define I2C_MASTER_TIMEOUT_MS       (1000)
#define GT911_I2C_ADDR              (0x5D)
#define GT911_RST                   GPIO_NUM_38
#define GT911_INT                   GPIO_NUM_NC
#define LCD_BACKLIGHT_GPIO          GPIO_NUM_2

/* Параметры и определение пинов RGB-интерфейса */
#define LCD_PCLK_HZ                 (16 * 1000 * 1000)
#define LCD_RGB_BOUNCE_BUFFER_SIZE  (40 * LVGL_PORT_H_RES)
#define LCD_RGB_BUFFER_NUMS         (2)
#define LCD_RGB_GPIO_HSYNC          GPIO_NUM_39
#define LCD_RGB_GPIO_VSYNC          GPIO_NUM_41
#define LCD_RGB_GPIO_DE             GPIO_NUM_40
#define LCD_RGB_GPIO_PCLK           GPIO_NUM_42
#define LCD_RGB_GPIO_DISP           GPIO_NUM_NC
static const gpio_num_t LCD_RGB_DATA_GPIO[] = {
    GPIO_NUM_8,  GPIO_NUM_3,  GPIO_NUM_46, GPIO_NUM_9,  GPIO_NUM_1,  GPIO_NUM_5,  GPIO_NUM_6,  GPIO_NUM_7,
    GPIO_NUM_15, GPIO_NUM_16, GPIO_NUM_4,  GPIO_NUM_45, GPIO_NUM_48, GPIO_NUM_47, GPIO_NUM_21, GPIO_NUM_14,
};

/* Глобальные переменные */
static esp_lcd_touch_handle_t g_tp_handle = NULL;

/* Трансформация координат Touch панели под размер экрана */
static void transform_touch_coords(esp_lcd_touch_handle_t tp, uint16_t* x, uint16_t* y, uint16_t* strength, uint8_t* point_num, uint8_t max_point_num) {
  (void) tp;
  (void) strength;
  (void) max_point_num;
  for(uint8_t i = 0; i < *point_num; i++) {
    if(x) x[i] = (x[i] * LVGL_PORT_H_RES) / TOUCH_H_RES;
    if(y) y[i] = (y[i] * LVGL_PORT_V_RES) / TOUCH_V_RES;
    if(x && x[i] >= LVGL_PORT_H_RES) x[i] = LVGL_PORT_H_RES - 1;
    if(y && y[i] >= LVGL_PORT_V_RES) y[i] = LVGL_PORT_V_RES - 1;
  }
}

/* Инициализация дисплея и Touch панели */
esp_err_t rgb_lcd_init() {
  esp_err_t result = ESP_FAIL;

  /* Инициализация I2C для тачскрина */
  ESP_LOGI(TAG, "Init I2C Bus for Touch");
  i2c_config_t i2c_conf = {
      .mode             = I2C_MODE_MASTER,
      .sda_io_num       = I2C_MASTER_SDA_IO,
      .scl_io_num       = I2C_MASTER_SCL_IO,
      .sda_pullup_en    = GPIO_PULLUP_ENABLE,
      .scl_pullup_en    = GPIO_PULLUP_ENABLE,
      .master.clk_speed = I2C_MASTER_FREQ_HZ,
  };
  result = i2c_param_config(I2C_MASTER_NUM, &i2c_conf);
  if(result != ESP_OK) {
    ESP_LOGE(TAG, "I2C Param Config Failed: %s", esp_err_to_name(result));
    return result;
  }
  result = i2c_driver_install(I2C_MASTER_NUM, i2c_conf.mode, 0, 0, 0);
  if(result != ESP_OK) {
    ESP_LOGE(TAG, "I2C Driver Install Failed: %s", esp_err_to_name(result));
    return result;
  }

  /* Сброс GT911 */
  if(GT911_RST != GPIO_NUM_NC) {
    gpio_config_t rst_conf = {
        .pin_bit_mask = (1ULL << GT911_RST),
        .mode         = GPIO_MODE_OUTPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE,
    };
    gpio_config(&rst_conf);
    gpio_set_level(GT911_RST, 0);
    vTaskDelay(pdMS_TO_TICKS(10));
    gpio_set_level(GT911_RST, 1);
    vTaskDelay(pdMS_TO_TICKS(100));
  }

  /* Конфигурация touch для lvgl_port */
  esp_lcd_panel_io_handle_t     tp_io_handle = NULL;
  esp_lcd_panel_io_i2c_config_t tp_io_config = ESP_LCD_TOUCH_IO_I2C_GT911_CONFIG();
  tp_io_config.dev_addr                      = GT911_I2C_ADDR;
  result                                     = esp_lcd_new_panel_io_i2c((esp_lcd_i2c_bus_handle_t) I2C_MASTER_NUM, &tp_io_config, &tp_io_handle);
  if(result != ESP_OK) {
    ESP_LOGE(TAG, "Touch IO Create Failed: %s", esp_err_to_name(result));
    return result;
  }

  /* Инициализация LVGL Port */
  ESP_LOGI(TAG, "Init LVGL Port");
  const lvgl_port_cfg_t lvgl_cfg = {
      .task_affinity     = LVGL_PORT_TASK_CORE,
      .task_priority     = LVGL_PORT_TASK_PRIORITY,
      .task_stack        = LVGL_PORT_TASK_STACK_SIZE,
      .timer_period_ms   = LVGL_PORT_TICK_PERIOD_MS,
      .task_max_sleep_ms = LVGL_PORT_TASK_MAX_DELAY_MS,
      .task_stack_caps   = MALLOC_CAP_DEFAULT,
  };
  result = lvgl_port_init(&lvgl_cfg);
  if(result != ESP_OK) {
    ESP_LOGE(TAG, "Init LVGL Port Failed: %s", esp_err_to_name(result));
    return result;
  }

  /* Конфигурация RGB панели */
  ESP_LOGI(TAG, "Install RGB LCD Panel Driver");
  esp_lcd_rgb_panel_config_t panel_config = {
      .clk_src        = LCD_CLK_SRC_PLL160M,
      .dma_burst_size = 64,
      .timings =
          {
              .pclk_hz           = LCD_PCLK_HZ,
              .h_res             = LVGL_PORT_H_RES,
              .v_res             = LVGL_PORT_V_RES,
              .hsync_back_porch  = 8,
              .hsync_front_porch = 8,
              .hsync_pulse_width = 4,
              .vsync_back_porch  = 8,
              .vsync_front_porch = 8,
              .vsync_pulse_width = 4,
              .flags             = {.pclk_active_neg = 0},
          },

      .data_width            = 16,
      .num_fbs               = LCD_RGB_BUFFER_NUMS,
      .bounce_buffer_size_px = LCD_RGB_BOUNCE_BUFFER_SIZE,
      .hsync_gpio_num        = LCD_RGB_GPIO_HSYNC,
      .vsync_gpio_num        = LCD_RGB_GPIO_VSYNC,
      .de_gpio_num           = LCD_RGB_GPIO_DE,
      .pclk_gpio_num         = LCD_RGB_GPIO_PCLK,
      .disp_gpio_num         = LCD_RGB_GPIO_DISP,
      .data_gpio_nums = {LCD_RGB_DATA_GPIO[0], LCD_RGB_DATA_GPIO[1], LCD_RGB_DATA_GPIO[2], LCD_RGB_DATA_GPIO[3], LCD_RGB_DATA_GPIO[4], LCD_RGB_DATA_GPIO[5],
                         LCD_RGB_DATA_GPIO[6], LCD_RGB_DATA_GPIO[7], LCD_RGB_DATA_GPIO[8], LCD_RGB_DATA_GPIO[9], LCD_RGB_DATA_GPIO[10], LCD_RGB_DATA_GPIO[11],
                         LCD_RGB_DATA_GPIO[12], LCD_RGB_DATA_GPIO[13], LCD_RGB_DATA_GPIO[14], LCD_RGB_DATA_GPIO[15]},
      .flags          = {.fb_in_psram = 1},
  };
  esp_lcd_panel_handle_t panel_handle = NULL;
  result                              = esp_lcd_new_rgb_panel(&panel_config, &panel_handle);
  if(result != ESP_OK) {
    ESP_LOGE(TAG, "RGB Panel Create Failed: %s", esp_err_to_name(result));
    return result;
  }

  ESP_LOGI(TAG, "Init RGB LCD Panel");
  result = esp_lcd_panel_init(panel_handle);
  if(result != ESP_OK) {
    ESP_LOGE(TAG, "Init RGB Panel Failed: %s", esp_err_to_name(result));
    return result;
  }

  /* Конфигурация дисплея для lvgl_port */
  lvgl_port_display_cfg_t disp_cfg    = {};
  disp_cfg.panel_handle               = panel_handle;
  disp_cfg.hres                       = LVGL_PORT_H_RES;
  disp_cfg.vres                       = LVGL_PORT_V_RES;
  disp_cfg.buffer_size                = LCD_RGB_BOUNCE_BUFFER_SIZE * LCD_RGB_BUFFER_NUMS;
  disp_cfg.double_buffer              = true;
  lvgl_port_display_rgb_cfg_t rgb_cfg = {};
  rgb_cfg.flags.avoid_tearing         = false;
  rgb_cfg.flags.bb_mode               = false;
  lv_display_t* disp                  = lvgl_port_add_disp_rgb(&disp_cfg, &rgb_cfg);
  if(disp == NULL) {
    ESP_LOGE(TAG, "Display Registration Failed");
    return ESP_FAIL;
  }
  lv_display_set_resolution(disp, LVGL_PORT_H_RES, LVGL_PORT_V_RES);

  /* Регистрация Touch панели через lvgl_port */
  ESP_LOGI(TAG, "Init Touch Controller (GT911)");
  esp_lcd_touch_config_t tp_cfg = {
      .x_max               = TOUCH_H_RES,
      .y_max               = TOUCH_V_RES,
      .rst_gpio_num        = GT911_RST,
      .int_gpio_num        = GT911_INT,
      .levels              = {.reset = 0, .interrupt = 0},
      .flags               = {.swap_xy = 0, .mirror_x = 0, .mirror_y = 0},
      .process_coordinates = transform_touch_coords,
  };
  result = esp_lcd_touch_new_i2c_gt911(tp_io_handle, &tp_cfg, &g_tp_handle);
  if(result != ESP_OK) {
    ESP_LOGE(TAG, "Init Touch Controller Failed: %s", esp_err_to_name(result));
    return result;
  }

  /* Добавляем touch как input device через lvgl_port и регистрируем callback для преобразования координат */
  const lvgl_port_touch_cfg_t touch_cfg   = {.disp = disp, .handle = g_tp_handle};
  lv_indev_t*                 touch_indev = lvgl_port_add_touch(&touch_cfg);
  if(touch_indev == NULL) {
    ESP_LOGE(TAG, "Touch Device Registration Failed");
    return ESP_FAIL;
  }

  ESP_LOGI(TAG, "Init LCD Completed");
  return ESP_OK;
}

/* Управление подсветкой */
void lcd_backlight(bool is_on) {
  gpio_set_level(LCD_BACKLIGHT_GPIO, is_on);
  ESP_LOGI(TAG, "Backlight %s", is_on == true ? "On" : "Off");
}



/* STA */
char        sta_ssid[100] = {0};
char        sta_psk[100]  = {0};
bool        is_dhcp       = false;
char        sta_ip[100]   = {0};
char        sta_ms[100]   = {0};
char        sta_gw[100]   = {0};
const char* get_var_sta_ssid() { return sta_ssid; }
void        set_var_sta_ssid(const char* value) { snprintf(sta_ssid, sizeof(sta_ssid), "%s", value); }
const char* get_var_sta_psk() { return sta_psk; }
void        set_var_sta_psk(const char* value) { snprintf(sta_psk, sizeof(sta_psk), "%s", value); }
bool        get_var_is_dhcp() { return is_dhcp; }
void        set_var_is_dhcp(bool value) { is_dhcp = value; }
const char* get_var_sta_ip() { return sta_ip; }
void        set_var_sta_ip(const char* value) { snprintf(sta_ip, sizeof(sta_ip), "%s", value); }
const char* get_var_sta_ms() { return sta_ms; }
void        set_var_sta_ms(const char* value) { snprintf(sta_ms, sizeof(sta_ms), "%s", value); }
const char* get_var_sta_gw() { return sta_gw; }
void        set_var_sta_gw(const char* value) { snprintf(sta_gw, sizeof(sta_gw), "%s", value); }

/* AP */
char        ap_ssid[100] = {0};
char        ap_psk[100]  = {0};
char        ap_ip[100]   = {0};
char        ap_ms[100]   = {0};
char        ap_gw[100]   = {0};
const char* get_var_ap_ssid() { return ap_ssid; }
void        set_var_ap_ssid(const char* value) { snprintf(ap_ssid, sizeof(ap_ssid), "%s", value); }
const char* get_var_ap_psk() { return ap_psk; }
void        set_var_ap_psk(const char* value) { snprintf(ap_psk, sizeof(ap_psk), "%s", value); }
const char* get_var_ap_ip() { return ap_ip; }
void        set_var_ap_ip(const char* value) { snprintf(ap_ip, sizeof(ap_ip), "%s", value); }
const char* get_var_ap_ms() { return ap_ms; }
void        set_var_ap_ms(const char* value) { snprintf(ap_ms, sizeof(ap_ms), "%s", value); }
const char* get_var_ap_gw() { return ap_gw; }
void        set_var_ap_gw(const char* value) { snprintf(ap_gw, sizeof(ap_gw), "%s", value); }

/* Установка значений */
void set_sta_ap_network() {
  set_var_sta_ssid("POE-Net");
  set_var_sta_psk("!MCMega2005!");
  set_var_is_dhcp(false);
  set_var_sta_ip("192.168.10.143");
  set_var_sta_ms("255.255.255.0");
  set_var_sta_gw("192.168.10.1");
  set_var_ap_ssid("POE-Dev");
  set_var_ap_psk("admin");
  set_var_ap_ip("10.20.108.1");
  set_var_ap_ms("255.255.255.0");
  set_var_ap_gw("10.20.108.1");
}


/* Точка входа в программу */
void app_main() {
  vTaskDelay(pdMS_TO_TICKS(250));

  gpio_config_t bl_conf = {
      .pin_bit_mask = (1ULL << LCD_BACKLIGHT_GPIO),
      .mode         = GPIO_MODE_OUTPUT,
      .pull_up_en   = GPIO_PULLUP_DISABLE,
      .pull_down_en = GPIO_PULLDOWN_DISABLE,
      .intr_type    = GPIO_INTR_DISABLE,
  };
  if(gpio_config(&bl_conf) != ESP_OK) {
    ESP_LOGE(TAG, "Backlight GPIO Config Failed");
    while(1) { vTaskDelay(pdMS_TO_TICKS(1000)); }
  }
  gpio_set_level(LCD_BACKLIGHT_GPIO, false);

  if(rgb_lcd_init() != ESP_OK) {
    ESP_LOGE(TAG, "RGB LCD Initialization Failed");
    while(1) { vTaskDelay(pdMS_TO_TICKS(1000)); }
  }
  lcd_backlight(true);
  vTaskDelay(pdMS_TO_TICKS(100));

  if(lvgl_port_lock(-1)) {
    ui_init();
    lv_timer_create(ui_tick, 10, NULL);
    lvgl_port_unlock();
  }

  set_sta_ap_network();
  ESP_LOGI(TAG, "App Started");
}



/* ********** */
/* Чтение X_MAX и Y_MAX из регистров GT911 */
void read_gt911_config() {
  uint8_t          reg_data[4];
  i2c_cmd_handle_t cmd = i2c_cmd_link_create();

  /* Чтение регистра 0x8048 (X_MAX high, X_MAX low) */
  i2c_master_start(cmd);
  i2c_master_write_byte(cmd, GT911_I2C_ADDR << 1 | I2C_MASTER_WRITE, true);
  i2c_master_write_byte(cmd, 0x80, true);
  i2c_master_write_byte(cmd, 0x48, true);
  i2c_master_start(cmd);
  i2c_master_write_byte(cmd, GT911_I2C_ADDR << 1 | I2C_MASTER_READ, true);
  i2c_master_read_byte(cmd, &reg_data[0], I2C_MASTER_ACK);
  i2c_master_read_byte(cmd, &reg_data[1], I2C_MASTER_NACK);
  i2c_master_stop(cmd);
  i2c_master_cmd_begin(I2C_MASTER_NUM, cmd, pdMS_TO_TICKS(100));
  i2c_cmd_link_delete(cmd);
  uint16_t x_max = reg_data[0] | (reg_data[1] << 8);

  /* Чтение регистра 0x804A (Y_MAX high, Y_MAX low) */
  cmd            = i2c_cmd_link_create();
  i2c_master_start(cmd);
  i2c_master_write_byte(cmd, GT911_I2C_ADDR << 1 | I2C_MASTER_WRITE, true);
  i2c_master_write_byte(cmd, 0x80, true);
  i2c_master_write_byte(cmd, 0x4A, true);
  i2c_master_start(cmd);
  i2c_master_write_byte(cmd, GT911_I2C_ADDR << 1 | I2C_MASTER_READ, true);
  i2c_master_read_byte(cmd, &reg_data[2], I2C_MASTER_ACK);
  i2c_master_read_byte(cmd, &reg_data[3], I2C_MASTER_NACK);
  i2c_master_stop(cmd);
  i2c_master_cmd_begin(I2C_MASTER_NUM, cmd, pdMS_TO_TICKS(100));
  i2c_cmd_link_delete(cmd);
  uint16_t y_max = reg_data[2] | (reg_data[3] << 8);

  printf("GT911 Config: X_MAX=%u, Y_MAX=%u\n", x_max, y_max);
}