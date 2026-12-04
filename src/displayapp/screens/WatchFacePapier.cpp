#include "displayapp/screens/WatchFacePapier.h"
#include "displayapp/screens/PapierDigits.h"
#include "components/datetime/DateTimeController.h"
#include "components/settings/Settings.h"

using namespace Pinetime::Applications::Screens;

namespace {
  constexpr uint32_t ink = 0x29251f;
  constexpr uint32_t paper = 0xf1eadb;
  constexpr uint32_t accent = 0x9a3e34;

  lv_obj_t* label(lv_obj_t* parent, const char* text, uint32_t color, int y) {
    auto* object = lv_label_create(parent, nullptr);
    lv_label_set_text(object, text);
    lv_obj_set_style_local_text_color(object, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(color));
    lv_obj_align(object, parent, LV_ALIGN_IN_TOP_MID, 0, y);
    return object;
  }
}

WatchFacePapier::WatchFacePapier(Controllers::DateTime& clock, Controllers::Settings& settings) : clock {clock}, settings {settings} {
  background = lv_obj_create(lv_scr_act(), nullptr);
  lv_obj_clean_style_list(background, LV_OBJ_PART_MAIN);
  lv_obj_set_size(background, 240, 240);
  lv_obj_set_pos(background, 0, 0);
  lv_obj_set_style_local_bg_color(background, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(paper));
  lv_obj_set_style_local_bg_opa(background, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
  lv_obj_set_click(background, false);
  label(background, "P A P I E R", accent, 39);
  constexpr int positions[] = {17, 63, 109, 132, 178};
  for (size_t i = 0; i < digits.size(); ++i) {
    digits[i] = lv_img_create(background, nullptr);
    lv_obj_set_pos(digits[i], positions[i], 81);
  }
  auto* rule = lv_obj_create(background, nullptr);
  lv_obj_clean_style_list(rule, LV_OBJ_PART_MAIN);
  lv_obj_set_size(rule, 132, 2);
  lv_obj_set_pos(rule, 54, 152);
  lv_obj_set_style_local_bg_color(rule, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(accent));
  lv_obj_set_style_local_bg_opa(rule, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
  date = label(background, "", ink, 168);
  period = label(background, "", accent, 194);
  Refresh();
  refreshTask = lv_task_create(RefreshTaskCallback, 500, LV_TASK_PRIO_MID, this);
}

WatchFacePapier::~WatchFacePapier() {
  lv_task_del(refreshTask);
  lv_obj_del(background);
}

void WatchFacePapier::Refresh() {
  const int hour = clock.Hours();
  const int minute = clock.Minutes();
  const int day = clock.Day();
  const int month = static_cast<int>(clock.Month());
  const int weekday = static_cast<int>(clock.DayOfWeek());
  const bool twelveHour = settings.GetClockType() == Controllers::Settings::ClockType::H12;
  const std::array<int, 6> state {hour, minute, day, month, weekday, twelveHour};
  if (state == previous) return;
  previous = state;
  const int shown = twelveHour ? ((hour + 11) % 12 + 1) : hour;
  const int sequence[] = {shown / 10, shown % 10, 10, minute / 10, minute % 10};
  for (size_t i = 0; i < digits.size(); ++i) lv_img_set_src(digits[i], &papierDigits[sequence[i]]);
  lv_label_set_text_static(period, twelveHour ? (hour < 12 ? "AM" : "PM") : "");
  lv_obj_align(period, background, LV_ALIGN_IN_TOP_MID, 0, 194);
  constexpr const char* days[] = {"", "MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN"};
  lv_label_set_text_fmt(date, "%s  %02d/%02d", days[(weekday >= 0 && weekday <= 7) ? weekday : 0], day, month);
  lv_obj_align(date, background, LV_ALIGN_IN_TOP_MID, 0, 168);
}
