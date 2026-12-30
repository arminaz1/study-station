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

    /*T3-6	plan Reading 18000 and Writing 7200, sessions Reading 3600	rows in plan order: (Reading, 18000, 3600), (Writing, 7200, 0)	normal*/
bool test_T3_6() {
    std::vector<Session> list_of_sessions{};
    std::optional<Session> session_reading_1 = std::nullopt;
    std::optional<Session> session_writing_1 = std::nullopt;
    std::optional<Activity> activity_reading = Activity::create("Reading");
    if(!activity_reading.has_value()){return false;}
    std::optional<Activity> activity_writing = Activity::create("Writing");
    if(!activity_writing.has_value()){return false;}
    std::shared_ptr<Activity> activity_1_ptr = std::make_shared<Activity>(activity_reading.value());
    session_reading_1 = Session::create(activity_1_ptr, 0, 3600);
    std::shared_ptr<Activity> activity_2_ptr = std::make_shared<Activity>(activity_writing.value());
    session_writing_1 = Session::create(activity_2_ptr, 0, 0);
    
    if(session_reading_1.has_value() && session_writing_1.has_value()){
        list_of_sessions.push_back(session_reading_1.value());
        list_of_sessions.push_back(session_writing_1.value());
    }else{return false;};
    std::vector<PlanEntry> list_of_plans{};
    PlanEntry plan_reading{};
    plan_reading.plan_activity_name = session_reading_1.value().get_session_activity();
    plan_reading.plan_seconds = 18000;
    list_of_plans.push_back(plan_reading);

    PlanEntry plan_writing{};
    plan_writing.plan_activity_name = session_writing_1.value().get_session_activity();
    plan_writing.plan_seconds = 7200;
    list_of_plans.push_back(plan_writing);

    std::vector<ActivityReport> activity_report = build_report(list_of_plans, list_of_sessions, 0);

    bool reading_bool = activity_report.at(0).activity_name == "Reading" && activity_report.at(0).planned_time_seconds == 18000 && activity_report.at(0).actual_time_seconds == 3600;
    bool writing_bool = activity_report.at(1).activity_name == "Writing" && activity_report.at(1).planned_time_seconds == 7200 && activity_report.at(1).actual_time_seconds == 0;

    if (reading_bool && writing_bool){
        return true;
    }else{
        return false;
    }
}