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

    /*T3-13 a session of an activity that is not in the plan*/
bool test_T3_13() {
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
    session_writing_1 = Session::create(activity_2_ptr, 0, 2400);

    if(session_reading_1.has_value() && session_writing_1.has_value()){
        list_of_sessions.push_back(session_reading_1.value());
        list_of_sessions.push_back(session_writing_1.value());
    }else{return false;};
    std::vector<PlanEntry> list_of_plans{};
    PlanEntry plan_reading{};
    plan_reading.plan_activity_name = session_reading_1.value().get_session_activity();
    plan_reading.plan_seconds = 18000;
    list_of_plans.push_back(plan_reading);


    std::vector<ActivityReport> activity_report = build_report(list_of_plans, list_of_sessions, 0);
    long long unplanned = unplanned_duration_seconds(list_of_plans, list_of_sessions, 0);
    bool reading_bool = activity_report.at(0).activity_name == "Reading" && activity_report.at(0).planned_time_seconds == 18000 && activity_report.at(0).actual_time_seconds == 3600;
    bool no_second_row = activity_report.size() == 1 ;
    Totals total_planned = compute_totals(activity_report, unplanned);
    
    bool unplanned_activity = total_planned.unplanned_actual_seconds == 2400;
    
    if (reading_bool && no_second_row && unplanned_activity){
        return true;
    }else{
        return false;
    }
}