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

/*session 700000 to 710000 (entirely after the window)*/
bool test_T3_15() {
        std::vector<Session> list_of_sessions{};
    std::optional<Session> session_reading_1 = std::nullopt;
    std::optional<Session> session_writing_1 = std::nullopt;
    std::optional<Activity> activity_reading = Activity::create("Reading");
    if(!activity_reading.has_value()){return false;}
    std::optional<Activity> activity_writing = Activity::create("Writing");
    if(!activity_writing.has_value()){return false;}
    std::shared_ptr<Activity> activity_1_ptr = std::make_shared<Activity>(activity_reading.value());
    session_reading_1 = Session::create(activity_1_ptr, 700000, 710000);
    std::shared_ptr<Activity> activity_2_ptr = std::make_shared<Activity>(activity_writing.value());
    session_writing_1 = Session::create(activity_2_ptr, 720000, 730000);

    if(session_reading_1.has_value() && session_writing_1.has_value()){
        list_of_sessions.push_back(session_reading_1.value());
        list_of_sessions.push_back(session_writing_1.value());
    }else{return false;};
    
    
    long long actual_time = actual_seconds_of_activity(activity_reading.value().get_activity_name(), list_of_sessions, 0);
    bool actual_more_than_week = actual_time == 0;
    if (actual_more_than_week){
        return true;
    }else{

        return false;
    }
}