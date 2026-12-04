#pragma once

#include <array>
#include "displayapp/Controllers.h"
#include "displayapp/apps/Apps.h"
#include "displayapp/screens/Screen.h"

namespace Pinetime::Applications {
  namespace Screens {
    class WatchFacePapier final : public Screen {
    public:
      WatchFacePapier(Controllers::DateTime& clock, Controllers::Settings& settings);
      ~WatchFacePapier() override;
      void Refresh() override;

    private:
      Controllers::DateTime& clock;
      Controllers::Settings& settings;
      lv_obj_t* background;
      std::array<lv_obj_t*, 5> digits {};
      lv_obj_t* date;
      lv_obj_t* period;
      lv_task_t* refreshTask;
      std::array<int, 6> previous {{-1, -1, -1, -1, -1, -1}};
    };
  }

  template <>
  struct WatchFaceTraits<WatchFace::Papier> {
    static constexpr WatchFace watchFace = WatchFace::Papier;
    static constexpr const char* name = "Papier";
    static Screens::Screen* Create(AppControllers& controllers) {
      return new Screens::WatchFacePapier(controllers.dateTimeController, controllers.settingsController);
    }
    static bool IsAvailable(Controllers::FS&) { return true; }
  };
}
