#include <iostream>
#include <string>
#include "core/session_line.hpp"
#include <optional>
#include "core/activity.hpp"
#include "core/session.hpp"

bool test_T2_2(){
    const std::optional<Activity> activity = Activity::create("Reading");
    std::optional<Session> session = Session::create(&activity.value(), 0, 1500);
    std::string result = session_to_line(session.value());
    bool check_1 = !result.empty();
    bool check_2 = result == "Reading,0,1500";
    return check_1 && check_2;
}