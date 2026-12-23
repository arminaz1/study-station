#include <iostream>
#include <deque>
#include <optional>
#include <string>
#include "core/activity.hpp"
#include "core/session.hpp"
#include "core/session_line.hpp"
#include "platform/session_store.hpp"

bool test_T2_9() {
    std::optional<Activity> activity = Activity::create("Math, Algebra");
    return !activity.has_value();
}