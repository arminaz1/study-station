#include <optional>
#include "core/activity.hpp"
#include "core/session.hpp"

// T5: start after end is rejected
bool test_T1_5() {
    std::optional<Activity> activity = Activity::create("Writing");
    bool check_1 = activity.has_value();
    if(!check_1){return false;}
    std::shared_ptr<Activity> activity_ptr = std::make_shared<Activity>(activity.value());
    std::optional<Session> activity_session = Session::create(activity_ptr, 700, 600);
    bool check_2 = !activity_session.has_value();
    return check_1 && check_2;
}
