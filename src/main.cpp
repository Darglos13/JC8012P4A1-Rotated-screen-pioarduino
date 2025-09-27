#pragma GCC push_options
#pragma GCC optimize("O3")

#include <Arduino.h>
#include "lvgl.h"
#include "pins_config.h"
#include "lvgl_port_v9.h"
#include "touch/gsl3680_touch.h"

gsl3680_touch touch = gsl3680_touch(TP_I2C_SDA, TP_I2C_SCL, TP_RST, TP_INT);
static lv_obj_t *label;

void my_touchpad_read(lv_indev_t *indev_driver, lv_indev_data_t *data)
{
    bool touched;
    uint16_t touchX, touchY;

    touched = touch.getTouch(&touchX, &touchY);

    if (!touched)
    {
        data->state = LV_INDEV_STATE_REL;
    }
    else
    {
        data->state = LV_INDEV_STATE_PR;

        data->point.x = touchX;
        data->point.y = touchY;
        Serial.printf("x=%d,y=%d \r\n", touchX, touchY);
    }
}

void setup()
{
  Serial.begin(115200);
  Serial.println("ESP32P4 MIPI DSI LVGL");
  lvgl_sw_rotation();
  touch.begin();
  lv_indev_t *indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, my_touchpad_read);

  Serial.println("Setup down");
    lv_obj_set_style_bg_color(lv_scr_act(), lv_palette_main(LV_PALETTE_AMBER), 0);

    // create a style
    static lv_style_t style_big;
    lv_style_init(&style_big);
    lv_style_set_text_font(&style_big, &lv_font_montserrat_48);

    // create label
    label = lv_label_create(lv_scr_act());
    // apply style to label
    lv_obj_add_style(label, &style_big, 0);
    lv_label_set_text(label, "Hello World!");
    lv_obj_center(label);
}


void loop()
{
    lv_timer_handler();

    lv_indev_t *indev = lv_indev_get_next(nullptr);
    if (indev && lv_indev_get_type(indev) == LV_INDEV_TYPE_POINTER)
    {
        lv_point_t point;
        lv_indev_get_point(indev, &point); // gets current or last point
        lv_indev_state_t state = lv_indev_get_state(indev);

        static lv_point_t last = {-1, -1};
        static bool last_pressed = false;

        if (state == LV_INDEV_STATE_PRESSED &&
            (point.x != last.x || point.y != last.y || !last_pressed))
        {
            last = point;
            last_pressed = true;

            char buf[64];
            snprintf(buf, sizeof(buf), "Touch: %d, %d", point.x, point.y);
            lv_label_set_text(label, buf);
            lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
            lv_obj_set_style_text_color(label, lv_palette_main(LV_PALETTE_BLUE), 0);
        }
        else if (state == LV_INDEV_STATE_RELEASED && last_pressed)
        {
            last_pressed = false;
            lv_label_set_text(label, "JC8012P4A1 ESP32-P4");
            lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
            lv_obj_set_style_text_color(label, lv_palette_main(LV_PALETTE_NONE), 0);
        }
    }

    delay(5);
    lv_tick_inc(5);
}