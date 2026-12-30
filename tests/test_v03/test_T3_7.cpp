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

    /*T3-7 empty plan*/
bool test_T3_7() {
    std::vector<Session> list_of_sessions{};
    std::optional<Session> session_reading_1 = std::nullopt;
    std::optional<Session> session_writing_1 = std::nullopt;
    std::optional<Activity> activity_reading = Activity::create("Reading");
    if(!activity_reading.has_value()){return false;};
    std::optional<Activity> activity_writing = Activity::create("Writing");
    if(!activity_writing.has_value()){return false;};
    std::shared_ptr<Activity> activity_1_ptr = std::make_shared<Activity>(activity_reading.value());
    session_reading_1 = Session::create(activity_1_ptr, 0, 3600);
    std::shared_ptr<Activity> activity_2_ptr = std::make_shared<Activity>(activity_writing.value());
    session_writing_1 = Session::create(activity_2_ptr, 0, 0);
    
    if(session_reading_1.has_value() && session_writing_1.has_value()){
        list_of_sessions.push_back(session_reading_1.value());
        list_of_sessions.push_back(session_writing_1.value());
    }else{return false;};
    std::vector<PlanEntry> list_of_plans{};

    std::vector<ActivityReport> activity_report = build_report(list_of_plans, list_of_sessions, 0);

    if (activity_report.size() == 0){
        return true;
    }else{
        return false;
    }
}