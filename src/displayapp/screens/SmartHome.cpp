#include "displayapp/screens/SmartHome.h"
#include "displayapp/DisplayApp.h"
#include "displayapp/LittleVgl.h"
#include "displayapp/InfiniTimeTheme.h"

#include <cstdlib> // for rand()

using namespace Pinetime::Applications::Screens;

static void event_handler(lv_obj_t* obj, lv_event_t event) {
  SmartHome* screen = static_cast<SmartHome*>(obj->user_data);
  screen->OnObjectEvent(obj, event);
}

SmartHome::SmartHome(Pinetime::Components::LittleVgl& lvgl) : lvgl {lvgl} {
  lv_obj_t* icon;
  lv_obj_t* desc;

  lv_style_init(&btn_style);
  lv_style_set_radius(&btn_style, LV_STATE_DEFAULT, 20);
  lv_style_set_bg_color(&btn_style, LV_STATE_DEFAULT, Colors::bgAlt);

  status = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_align(status, nullptr, LV_ALIGN_IN_TOP_MID, -32, 20);
  lv_label_set_text_static(status, "Connected");
  lv_label_set_align(status, LV_ALIGN_IN_TOP_MID);
  lv_obj_set_width(status, LV_HOR_RES);

  light1 = lv_btn_create(lv_scr_act(), nullptr);
  light1->user_data = this;
  lv_obj_set_event_cb(light1, event_handler);
  lv_obj_set_size(light1, 105, 105);
  lv_obj_align(light1, nullptr, LV_ALIGN_IN_BOTTOM_LEFT, 10, -10);
  lv_obj_add_style(light1, LV_STATE_DEFAULT, &btn_style);

  light1_icon = lv_label_create(light1, nullptr);
  lv_obj_set_style_local_text_font(light1_icon, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, &lv_font_sys_48);

  desc = lv_label_create(light1, nullptr);
  lv_label_set_text_static(desc, "Lamp 1");

  light2 = lv_btn_create(lv_scr_act(), nullptr);
  light2->user_data = this;
  lv_obj_set_event_cb(light2, event_handler);
  lv_obj_set_size(light2, 105, 105);
  lv_obj_align(light2, nullptr, LV_ALIGN_IN_BOTTOM_RIGHT, -10, -10);
  lv_obj_add_style(light2, LV_STATE_DEFAULT, &btn_style);

  light2_icon = lv_label_create(light2, nullptr);
  lv_obj_set_style_local_text_font(light2_icon, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, &lv_font_sys_48);

  desc = lv_label_create(light2, nullptr);
  lv_label_set_text_static(desc, "Lamp 2");

  slider = lv_slider_create(lv_scr_act(), NULL);
  slider->user_data = this;
  lv_obj_align(slider, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, -20);
  lv_obj_set_event_cb(slider, event_handler);
  lv_obj_set_hidden(slider, true);

  UpdateLights();
  
  pageIndicator.Create();

  taskRefresh = lv_task_create(RefreshTaskCallback, LV_DISP_DEF_REFR_PERIOD, LV_TASK_PRIO_MID, this);
}

SmartHome::~SmartHome() {
  lv_task_del(taskRefresh);
  lv_style_reset(&btn_style);
  lv_obj_clean(lv_scr_act());
}

void SmartHome::UpdateLights() {
  if (light1_status) {
    NRF_LOG_INFO("light1: on");
    lv_label_set_text_static(light1_icon, Symbols::lightOn);
    lv_obj_set_style_local_text_color(light1_icon, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT,Colors::orange);
  } else {
     NRF_LOG_INFO("light1: off");
    lv_label_set_text_static(light1_icon, Symbols::lightOff);
    lv_obj_set_style_local_text_color(light1_icon, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT,LV_COLOR_WHITE);
  }

  if (light2_status) {
    lv_label_set_text_static(light2_icon, Symbols::lightOn);
    lv_obj_set_style_local_text_color(light2_icon, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT,Colors::orange);
  } else {
    lv_label_set_text_static(light2_icon, Symbols::lightOff);
    lv_obj_set_style_local_text_color(light2_icon, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT,LV_COLOR_WHITE);
  }

  if (selected) {
    lv_obj_set_hidden(light2, true);
    lv_obj_set_hidden(slider, false);
    lv_obj_align(light1, nullptr, LV_ALIGN_IN_TOP_MID, 0, 10);
  } else {
    lv_obj_set_hidden(light2, false);
    lv_obj_set_hidden(slider, true);
    lv_obj_align(light1, nullptr, LV_ALIGN_IN_BOTTOM_LEFT, 10, -10);
  }
}

void SmartHome::Refresh() {

}

void SmartHome::OnObjectEvent(lv_obj_t* obj, lv_event_t event) {
  if (event == LV_EVENT_SHORT_CLICKED) {
    if (obj == light1) {
      NRF_LOG_INFO("light1");
      light1_status = !light1_status;
    } else if (obj == light2) {
      NRF_LOG_INFO("light2");
      light2_status = !light2_status;
    }
    UpdateLights();
  } else if (event == LV_EVENT_LONG_PRESSED) {
    NRF_LOG_INFO("long");
    selected = !selected;
    UpdateLights();
  }
}

bool SmartHome::OnTouchEvent(Pinetime::Applications::TouchEvents event) {
  switch (event) {
    case TouchEvents::SwipeUp: {
      pageIndicator.SetPageIndicatorPosition(1);
      return true;
    }
    case TouchEvents::SwipeDown: {
      pageIndicator.SetPageIndicatorPosition(0);
      return true;
    }
    default: {
      return false;
    }
  }
}

bool SmartHome::OnTouchEvent(uint16_t x, uint16_t y) {
  return false;
}
