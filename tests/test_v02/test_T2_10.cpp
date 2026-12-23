
#include <optional>
#include <string>
#include "core/activity.hpp"


bool test_T2_10() {
    std::optional<Activity> activity = Activity::create("Math\nAlgebra");
    return !activity.has_value();
}