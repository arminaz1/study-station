#include <optional>
#include "core/activity.hpp"
#include "core/session.hpp"

// T3: a session from 0 to 1500 has the activity name and duration 1500
// reading is valid (T1 checks it), so taking its address is safe here
bool test_T1_3() {
    std::optional<Activity> reading = Activity::create("Reading");
    bool check_1 = reading.has_value();
    if(!check_1) {return false;};
    std::shared_ptr<Activity> reading_ptr = std::make_shared<Activity>(reading.value());
    std::optional<Session> reading_session = Session::create(reading_ptr, 0, 1500);

    bool check_2 = reading_session.has_value();
    if (!check_2) {return false;};
    bool check_3 = reading_session.value().get_session_activity() == "Reading";
    bool check_4 = reading_session.value().duration_seconds() == 1500;
    return check_1 && check_2 && check_3 && check_4;
}

