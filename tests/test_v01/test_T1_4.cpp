#include <optional>
#include "core/activity.hpp"
#include "core/session.hpp"

// T4: start equal to end is accepted, duration is 0
bool test_T1_4() {
    std::optional<Activity> activity = Activity::create("Writing");
    bool check_1 = activity.has_value();
    if(!check_1){return false;}
    std::shared_ptr<Activity> activity_ptr = std::make_shared<Activity>(activity.value());
    std::optional<Session> activity_session = Session::create(activity_ptr, 600, 600);
    bool check_2 = activity_session.has_value();
    if(!check_2){return false;}
    bool check_3 = activity_session.value().get_session_activity() == "Writing";
    bool check_4 = activity_session.value().duration_seconds() == 0;
    return check_1 && check_2 && check_3 && check_4;
}
