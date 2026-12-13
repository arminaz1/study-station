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

/*T3-16	week start 604800, session 0 to 3600 (entirely before the window)	actual 0*/
bool test_T3_16() {
        std::vector<Session> list_of_sessions{};
    std::optional<Session> session_reading_1 = std::nullopt;
    // std::optional<Session> session_writing_1 = std::nullopt;
    std::optional<Activity> activity_reading = Activity::create("Reading");
    // std::optional<Activity> activity_writing = Activity::create("Writing");
    if(!activity_reading.has_value()){return false;};
    // if(!activity_writing.has_value()){return false;};
    session_reading_1 = Session::create(&activity_reading.value(), 0, 3600);
    // session_writing_1 = Session::create(&activity_writing.value(), 720000, 730000);
    
    if(session_reading_1.has_value()){
        list_of_sessions.push_back(session_reading_1.value());
        // list_of_sessions.push_back(session_writing_1.value());
    }else{return false;};
    
    
    long long actual_time = actual_seconds_of_activity(activity_reading.value().get_activity_name(), list_of_sessions, 604800);
    bool actual_more_than_week = actual_time == 0;
    if (actual_more_than_week){
        return true;
    }else{

        return false;
    }
}