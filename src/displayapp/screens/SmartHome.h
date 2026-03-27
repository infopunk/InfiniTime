#pragma once

#include <lvgl/lvgl.h>
#include <cstdint>
#include "displayapp/screens/Screen.h"
#include "displayapp/widgets/PageIndicator.h"
#include "displayapp/apps/Apps.h"
#include "displayapp/Controllers.h"
#include "Symbols.h"

namespace Pinetime {
  namespace Components {
    class LittleVgl;
  }

  namespace Applications {
    namespace Screens {

      class SmartHome : public Screen {
      public:
        SmartHome(Pinetime::Components::LittleVgl& lvgl);
        ~SmartHome() override;

        void Refresh() override;

        void OnObjectEvent(lv_obj_t* obj, lv_event_t event);

      private:

        bool OnTouchEvent(TouchEvents event) override;
        bool OnTouchEvent(uint16_t x, uint16_t y) override;

        void UpdateLights();

        Pinetime::Components::LittleVgl& lvgl;

        lv_obj_t* status;

        lv_obj_t* light1;
        lv_obj_t* light1_icon;
        lv_obj_t* light2;
        lv_obj_t* light2_icon;

        bool selected = false;
        lv_obj_t* slider;

        bool light1_status = false;
        bool light2_status = false;

        lv_style_t btn_style;

        lv_task_t* taskRefresh;

        Widgets::PageIndicator pageIndicator = Widgets::PageIndicator(0, 2);
      };
    }

    template <>
    struct AppTraits<Apps::SmartHome> {
      static constexpr Apps app = Apps::SmartHome;
      static constexpr const char* icon = Screens::Symbols::lightOn;

      static Screens::Screen* Create(AppControllers& controllers) {
        return new Screens::SmartHome(controllers.lvgl);
      };

      static bool IsAvailable(Pinetime::Controllers::FS& /*filesystem*/) {
        return true;
      };
    };
  }
}
