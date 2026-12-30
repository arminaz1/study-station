#include <deque>
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include "core/activity.hpp"
#include "core/session.hpp"
#include "core/session_line.hpp"
#include "platform/session_store.hpp"
#include "core/plan.hpp"

    /*T3-5	session 0 to 3600 (starts at the window start)	actual 3600*/
bool test_T3_5() {
    std::vector<Session> list_of_sessions{};
    std::optional<Session> session_reading_1 = std::nullopt;
    std::optional<Session> session_reading_2 = std::nullopt;
    std::optional<Activity> activity_reading = Activity::create("Reading");
    if(!activity_reading.has_value()){return false;};
    std::optional<Activity> writing_reading = Activity::create("Writing");
    if(!writing_reading.has_value()){return false;};
    std::shared_ptr<Activity> activity_1_ptr = std::make_shared<Activity>(activity_reading.value());
    session_reading_1 = Session::create(activity_1_ptr, 0, 3600);
    std::shared_ptr<Activity> activity_2_ptr = std::make_shared<Activity>(writing_reading.value());
    session_reading_2 = Session::create(activity_2_ptr, 0, 3600);
    
    if(session_reading_1.has_value() && session_reading_2.has_value()){
        list_of_sessions.push_back(session_reading_1.value());
        list_of_sessions.push_back(session_reading_2.value());
    }else{return false;};
    
    long long actual_time = actual_seconds_of_activity(activity_reading.value().get_activity_name(), list_of_sessions, 0);
    long long actual_time_2 = actual_seconds_of_activity(writing_reading.value().get_activity_name(), list_of_sessions, 0);
    if (actual_time == 3600 && actual_time_2 == 3600){
        return true;
    }else{
        return false;
    }
}