/* main/main.c */
/* Проект расчитан на экран ESP32-S3-Touch-LCD-7 от Waveshare */
/* https://www.waveshare.com/wiki/ESP32-S3-Touch-LCD-7 */
#include <driver/gpio.h>
#include <driver/i2c.h>
#include <esp_err.h>
#include <esp_heap_caps.h>
#include <esp_log.h>
#include <esp_idf_version.h>
// #include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/idf_additions.h>
#include <freertos/task.h>
#include <stdbool.h>
#include <stdint.h>

#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_rgb.h"
#include "esp_lcd_touch_gt911.h"
#include "esp_lvgl_port.h"

// #include "misc/lv_area.h"

/* EEZ Studio UI */
#include "ui/ui.h"

/* Отключить LV_ATTRIBUTE_FAST_MEM_USE_IRAM */


static const char* TAG = "MAIN";

/* Разрешение дисплея */
#define LVGL_PORT_H_RES             (800) /* Разрешение по горизонтали (пикселей) */
#define LVGL_PORT_V_RES             (480) /* Разрешение по вертикали (пикселей) */

/* Параметры задачи LVGL */
#define LVGL_PORT_TASK_CORE         (1)        /* Номер ядра CPU для задачи LVGL (-1 = любое ядро) */
#define LVGL_PORT_TASK_PRIORITY     (4)        /* Приоритет задачи LVGL (0-25, выше = важнее) */
#define LVGL_PORT_TASK_STACK_SIZE   (8 * 1024) /* Размер стека задачи LVGL в байтах (8 КБ) */
#define LVGL_PORT_TICK_PERIOD_MS    (5)        /* Период системного тика LVGL в миллисекундах */
#define LVGL_PORT_TASK_MAX_DELAY_MS (100)      /* Максимальная задержка задачи LVGL в миллисекундах */

/* Параметры RGB-интерфейса */
#define LCD_PCLK_HZ                 (16 * 1000 * 1000)     /* Частота пиксельного тактового сигнала (16 МГц) */
#define LCD_RGB_BOUNCE_BUFFER_SIZE  (40 * LVGL_PORT_H_RES) /* Размер bounce-буфера в пикселях */
#define LCD_RGB_BUFFER_NUMS         (2)                    /* Количество кадровых буферов RGB (2 = двойная буферизация) */

/* Конфигурация I2C (общая шина для CH422G и GT911) */
#define I2C_MASTER_NUM              (0)        /* Номер I2C контроллера (0 или 1) */
#define I2C_MASTER_SDA_IO           GPIO_NUM_8 /* Номер GPIO для линии данных SDA */
#define I2C_MASTER_SCL_IO           GPIO_NUM_9 /* Номер GPIO для линии тактирования SCL */
#define I2C_MASTER_FREQ_HZ          (400000)   /* Частота тактирования I2C в герцах (400 кГц = стандартный режим) */
#define I2C_MASTER_TIMEOUT_MS       (1000)     /* Таймаут операций на шине I2C в миллисекундах */
#define CH422G_I2C_ADDR             (0x24)     /* I2C адрес расширителя портов CH422G (управление подсветкой и сбросом тачскрина) */
#define GT911_I2C_ADDR              (0x5D)     /* I2C адрес контроллера сенсорной панели GT911 */

#define GT911_IRQ                   GPIO_NUM_4 /* GPIO4 используется для прерываний от тачскрина GT911 */

/* Определение пинов RGB-интерфейса согласно документации Waveshare */
#define LCD_RGB_GPIO_HSYNC          GPIO_NUM_46 /* GPIO для сигнала горизонтальной синхронизации (HSYNC) */
#define LCD_RGB_GPIO_VSYNC          GPIO_NUM_3  /* GPIO для сигнала вертикальной синхронизации (VSYNC) */
#define LCD_RGB_GPIO_DE             GPIO_NUM_5  /* GPIO для сигнала разрешения данных (Data Enable) */
#define LCD_RGB_GPIO_PCLK           GPIO_NUM_7  /* GPIO для тактового сигнала пикселей (Pixel Clock) */
#define LCD_RGB_GPIO_DISP           GPIO_NUM_NC /* GPIO для включения дисплея (Not Connected - не используется) */

/* Распределение линий данных (16-битный параллельный интерфейс DB0...DB15) */
static const gpio_num_t LCD_RGB_DATA_GPIO[] = {
    GPIO_NUM_14, GPIO_NUM_38, GPIO_NUM_18, GPIO_NUM_17, GPIO_NUM_10, GPIO_NUM_39, GPIO_NUM_0,  GPIO_NUM_45,
    GPIO_NUM_48, GPIO_NUM_47, GPIO_NUM_21, GPIO_NUM_1,  GPIO_NUM_2,  GPIO_NUM_42, GPIO_NUM_41, GPIO_NUM_40,
};

/* Инициализация дисплея и Touch панели */
esp_err_t rgb_lcd_init() {
  esp_err_t result = ESP_FAIL;
  /* Конфигурация LVGL port */
  ESP_LOGI(TAG, "Init LVGL Port");
  const lvgl_port_cfg_t lvgl_cfg = {
      .task_affinity     = LVGL_PORT_TASK_CORE,
      .task_priority     = LVGL_PORT_TASK_PRIORITY,
      .task_stack        = LVGL_PORT_TASK_STACK_SIZE,
      .timer_period_ms   = LVGL_PORT_TICK_PERIOD_MS,
      .task_max_sleep_ms = LVGL_PORT_TASK_MAX_DELAY_MS,
      // .task_stack_caps   = MALLOC_CAP_DEFAULT | MALLOC_CAP_SPIRAM,
      .task_stack_caps   = MALLOC_CAP_DEFAULT, /* MALLOC_CAP_INTERNAL | MALLOC_CAP_DEFAULT */
  };
  result = lvgl_port_init(&lvgl_cfg);
  if(result != ESP_OK) {
    ESP_LOGE(TAG, "LVGL port init failed: %s", esp_err_to_name(result));
    return result;
  }
  ESP_LOGI(TAG, "LVGL Port Initialized");

  /* Конфигурация RGB-панели */
  ESP_LOGI(TAG, "Install RGB LCD Panel Driver");
  esp_lcd_rgb_panel_config_t panel_config = {
      .clk_src = LCD_CLK_SRC_PLL160M,
#if ESP_IDF_VERSION < ESP_IDF_VERSION_VAL(5, 3, 0)
      .psram_trans_align = 64,
#else
      .dma_burst_size = 64,
#endif
      .timings =
          {
              .pclk_hz           = LCD_PCLK_HZ,
              .h_res             = LVGL_PORT_H_RES,
              .v_res             = LVGL_PORT_V_RES,
              .hsync_back_porch  = 8,
              .hsync_front_porch = 4,
              .hsync_pulse_width = 1,
              .vsync_back_porch  = 8,
              .vsync_front_porch = 4,
              .vsync_pulse_width = 1,
              .flags             = {.pclk_active_neg = 1},
          },
      .data_width            = 16,
      .bits_per_pixel        = 16,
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
    ESP_LOGE(TAG, "RGB panel create failed: %s", esp_err_to_name(result));
    return result;
  }

  /* Инициализация RGB-панели */
  ESP_LOGI(TAG, "Init RGB LCD Panel");
  result = esp_lcd_panel_init(panel_handle);
  if(result != ESP_OK) {
    ESP_LOGE(TAG, "RGB panel init failed: %s", esp_err_to_name(result));
    return result;
  }

  /* Инициализация I2C для CH422G и GT911 */
  ESP_LOGI(TAG, "Init I2C Bus");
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
    ESP_LOGE(TAG, "I2C param config failed: %s", esp_err_to_name(result));
    return result;
  }
  result = i2c_driver_install(I2C_MASTER_NUM, i2c_conf.mode, 0, 0, 0);
  if(result != ESP_OK) {
    ESP_LOGE(TAG, "I2C driver install failed: %s", esp_err_to_name(result));
    return result;
  }

  /* Сброс GT911 через CH422G (Touch Panel Reset) */
  ESP_LOGI(TAG, "Reset GT911 (Touch Panel) via CH422G");
  result = i2c_master_write_to_device(I2C_MASTER_NUM, CH422G_I2C_ADDR, (uint8_t[]) {0x01}, 1, I2C_MASTER_TIMEOUT_MS / portTICK_PERIOD_MS);
  if(result != ESP_OK) return result;
  result = i2c_master_write_to_device(I2C_MASTER_NUM, 0x38, (uint8_t[]) {0x2C}, 1, I2C_MASTER_TIMEOUT_MS / portTICK_PERIOD_MS);
  if(result != ESP_OK) return result;
  esp_rom_delay_us(100 * 1000);
  result = i2c_master_write_to_device(I2C_MASTER_NUM, 0x38, (uint8_t[]) {0x2E}, 1, I2C_MASTER_TIMEOUT_MS / portTICK_PERIOD_MS);
  if(result != ESP_OK) return result;
  esp_rom_delay_us(200 * 1000);

  /* Конфигурация GPIO прерывания тачскрина */
  ESP_LOGI(TAG, "Init IRQ Pin GT911 (Touch Panel)");
  gpio_config_t io_conf = {};
  io_conf.intr_type     = GPIO_INTR_NEGEDGE;
  io_conf.pin_bit_mask  = (1ULL << GT911_IRQ);
  io_conf.mode          = GPIO_MODE_INPUT;
  io_conf.pull_up_en    = GPIO_PULLUP_ENABLE;
  result                = gpio_config(&io_conf);
  if(result != ESP_OK) {
    ESP_LOGE(TAG, "Touch GPIO4 Config Failed: %s", esp_err_to_name(result));
    return result;
  }

  /* Инициализация сенсорной панели GT911 с блокировкой LVGL */
  lvgl_port_lock(-1);
  ESP_LOGI(TAG, "Init GT911 (Touch Panel)");
  esp_lcd_panel_io_handle_t           tp_io_handle = NULL;
  const esp_lcd_panel_io_i2c_config_t tp_io_config = ESP_LCD_TOUCH_IO_I2C_GT911_CONFIG();
  result                                           = esp_lcd_new_panel_io_i2c((esp_lcd_i2c_bus_handle_t) I2C_MASTER_NUM, &tp_io_config, &tp_io_handle);
  if(result != ESP_OK) {
    lvgl_port_unlock();
    ESP_LOGE(TAG, "Touch IO create failed: %s", esp_err_to_name(result));
    return result;
  }
  const esp_lcd_touch_config_t tp_cfg = {
      .x_max        = LVGL_PORT_H_RES,
      .y_max        = LVGL_PORT_V_RES,
      .rst_gpio_num = -1,
      .int_gpio_num = GT911_IRQ,
      .levels       = {.reset = 0, .interrupt = 0},
      .flags        = {.swap_xy = 0, .mirror_x = 0, .mirror_y = 0},
  };
  esp_lcd_touch_handle_t tp_handle = NULL;
  result                           = esp_lcd_touch_new_i2c_gt911(tp_io_handle, &tp_cfg, &tp_handle);
  if(result != ESP_OK) {
    lvgl_port_unlock();
    ESP_LOGE(TAG, "Touch Controller Init Failed: %s", esp_err_to_name(result));
    return result;
  }

  /* Регистрация дисплея в LVGL */
  ESP_LOGI(TAG, "Reg Display");
  lvgl_port_display_cfg_t disp_cfg    = {};
  disp_cfg.panel_handle               = panel_handle;
  disp_cfg.hres                       = LVGL_PORT_H_RES;
  disp_cfg.vres                       = LVGL_PORT_V_RES;
  disp_cfg.buffer_size                = LCD_RGB_BOUNCE_BUFFER_SIZE;
  disp_cfg.double_buffer              = false;

  lvgl_port_display_rgb_cfg_t rgb_cfg = {};
  rgb_cfg.flags.avoid_tearing         = false;
  rgb_cfg.flags.bb_mode               = false;
  lv_display_t* disp                  = lvgl_port_add_disp_rgb(&disp_cfg, &rgb_cfg);
  if(disp == NULL) {
    lvgl_port_unlock();
    ESP_LOGE(TAG, "Display Registration Failed");
    return ESP_FAIL;
  }
  lv_display_set_resolution(disp, LVGL_PORT_H_RES, LVGL_PORT_V_RES);
  ESP_LOGI(TAG, "Display Registered Successfully, Res: %dx%d", LVGL_PORT_H_RES, LVGL_PORT_V_RES);

  /* Регистрация сенсорной панели как устройства ввода */
  ESP_LOGI(TAG, "Reg Touch Panel");
  lvgl_port_touch_cfg_t indev_cfg = {};
  indev_cfg.handle                = tp_handle;
  indev_cfg.disp                  = disp;
  lv_indev_t* indev               = lvgl_port_add_touch(&indev_cfg);
  if(indev == NULL) {
    lvgl_port_unlock();
    ESP_LOGE(TAG, "Touch Device Registration Failed");
    return ESP_FAIL;
  }
  lvgl_port_unlock();
  ESP_LOGI(TAG, "RGB LCD Initialization Completed Successfully");
  return ESP_OK;
}

/* Включение подсветки */
esp_err_t lcd_backlight_on() {
  esp_err_t result = ESP_FAIL;
  result           = i2c_master_write_to_device(I2C_MASTER_NUM, CH422G_I2C_ADDR, (uint8_t[]) {0x01}, 1, I2C_MASTER_TIMEOUT_MS / portTICK_PERIOD_MS);
  if(result != ESP_OK) return result;
  result = i2c_master_write_to_device(I2C_MASTER_NUM, 0x38, (uint8_t[]) {0x1E}, 1, I2C_MASTER_TIMEOUT_MS / portTICK_PERIOD_MS);
  if(result != ESP_OK) return result;
  ESP_LOGI(TAG, "Backlight On");
  return ESP_OK;
}

/* Выключение подсветки */
esp_err_t lcd_backlight_off() {
  esp_err_t result = ESP_FAIL;
  result           = i2c_master_write_to_device(I2C_MASTER_NUM, CH422G_I2C_ADDR, (uint8_t[]) {0x01}, 1, I2C_MASTER_TIMEOUT_MS / portTICK_PERIOD_MS);
  if(result != ESP_OK) return result;
  result = i2c_master_write_to_device(I2C_MASTER_NUM, 0x38, (uint8_t[]) {0x1A}, 1, I2C_MASTER_TIMEOUT_MS / portTICK_PERIOD_MS);
  if(result != ESP_OK) return result;
  ESP_LOGI(TAG, "Backlight Off");
  return ESP_OK;
}


int32_t temp_value;
int32_t get_var_temp_value() {
  static uint32_t value;
  if(temp_value != value) {
    temp_value = value;
    ESP_LOGI(TAG, "Get Value: %d", value);
  }
  return temp_value;
}
void set_var_temp_value(int32_t value) {
  temp_value = value;
  ESP_LOGI(TAG, "Set Value: %d", temp_value);
}



void app_main() {
  vTaskDelay(pdMS_TO_TICKS(500));

  /* Инициализация дисплея */
  if(rgb_lcd_init() != ESP_OK) {
    ESP_LOGE(TAG, "RGB LCD Initialization Failed");
    while(1) { vTaskDelay(pdMS_TO_TICKS(1000)); }
  }
  lcd_backlight_on();
  vTaskDelay(pdMS_TO_TICKS(100));

  set_var_temp_value(50);

  if(lvgl_port_lock(-1)) {
    ui_init();
    lv_timer_create(ui_tick, 10, NULL);
    lvgl_port_unlock();
  }

  /* Запуск графического интерфейса */
  ESP_LOGI(TAG, "App Started");
}


// lv_display_t* disp = lv_display_get_default();
// lv_display_set_resolution(disp, LVGL_PORT_H_RES, LVGL_PORT_V_RES);
// lv_obj_clean(lv_scr_act());
// vTaskDelay(pdMS_TO_TICKS(50));

// lv_demo_widgets();
// example_button();
// example_scatter_chart();