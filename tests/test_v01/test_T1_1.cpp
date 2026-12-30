#include <optional>
#include "core/activity.hpp"


// T1: create("Reading") stores the name
bool test_T1_1() {
    std::optional<Activity> reading = Activity::create("Reading");
    bool check_1 = reading.has_value();
    if(!check_1){return false;}
    bool check_2 = reading.value().get_activity_name() == "Reading";
    return check_1 && check_2;
}