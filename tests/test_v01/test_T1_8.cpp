#include <optional>
#include "core/activity.hpp"
#include "core/session.hpp"
// T8 Session for "Reading", 0 to 1500	activity name is "Reading"
bool test_T1_8() {
    std::optional<Activity> activity = Activity::create("Reading");
    bool check_1 = activity.has_value();
    if(!check_1){return false;}
    std::shared_ptr<Activity> activity_ptr = std::make_shared<Activity>(activity.value());
    std::optional<Session> activity_session = Session::create(activity_ptr, 0, 1500);
    bool check_2 = activity_session.has_value();
    if(!check_2){return false;}
    bool check_3 = activity_session.value().get_session_activity() == "Reading";
    bool check_4 = activity_session.value().duration_seconds() == 1500;
    return check_1 && check_2 && check_3 && check_4;
}