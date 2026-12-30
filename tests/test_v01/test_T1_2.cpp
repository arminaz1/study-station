#include <optional>
#include "core/activity.hpp"


// T2: create("") is rejected
bool test_T1_2() {
    std::optional<Activity> reading = Activity::create("");
    bool check_1 = !reading.has_value();
    return check_1;
}