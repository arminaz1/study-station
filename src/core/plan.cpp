
#include <vector>
#include "plan.hpp"
#include "session.hpp"



long long actual_seconds_of_activity(const std::string& activity_name, const std::vector<Session>& list_of_sessions, long long week_start_seconds){
    long long total_actual{};
    const long long week_end_seconds = week_start_seconds + 604800;
    for(size_t i = 0; i < list_of_sessions.size() ; i++){
        if(list_of_sessions.at(i).get_session_activity() == activity_name && list_of_sessions.at(i).get_start_time_seconds() >= week_start_seconds && list_of_sessions.at(i).get_start_time_seconds() < week_end_seconds){
            total_actual += list_of_sessions.at(i).duration_seconds();
        }
    }
    return total_actual;

}

std::vector<ActivityReport> build_report(const std::vector<PlanEntry>& plan_entry, const std::vector<Session>& list_of_sessions, long long start_week_seconds){
    std::vector<ActivityReport> plan_entry_list{};
    for(size_t i = 0; i < plan_entry.size(); ++i){
            ActivityReport report_entry{};
            report_entry.activity_name = plan_entry.at(i).plan_activity_name;
            report_entry.planned_time_seconds = plan_entry.at(i).plan_seconds;
            report_entry.actual_time_seconds = actual_seconds_of_activity(
            report_entry.activity_name,
            list_of_sessions,
            start_week_seconds
        );
            plan_entry_list.push_back(report_entry);
    }
    return plan_entry_list;
}


Totals compute_totals(const std::vector<ActivityReport>& activity_report , long long unplanned){
    Totals totals_result{};
    for(size_t i = 0; i < activity_report.size(); ++i){
            totals_result.total_planned_seconds += activity_report.at(i).planned_time_seconds;
            totals_result.total_actual_seconds += activity_report.at(i).actual_time_seconds;
            totals_result.unplanned_actual_seconds += activity_report.at(i).actual_time_seconds;
    }
    totals_result.unplanned_actual_seconds = unplanned;
    return totals_result;
}




long long unplanned_duration_seconds(
    const std::vector<PlanEntry>& plan_entry,
    const std::vector<Session>& list_of_sessions,
    long long start_week_seconds)
{
    long long total_unplanned_seconds = 0;
    const long long end_week_seconds = start_week_seconds + 604800;

    for (size_t j = 0; j < list_of_sessions.size(); ++j) {
        const std::string& activity_name = list_of_sessions[j].get_session_activity();
        const long long start = list_of_sessions[j].get_start_time_seconds();

        bool is_planned = false;
        for (size_t i = 0; i < plan_entry.size(); ++i) {
            if (plan_entry[i].plan_activity_name == activity_name) {
                is_planned = true;
                break;
            }
        }

        bool in_week = start >= start_week_seconds && start < end_week_seconds;
        if (!is_planned && in_week) {
            total_unplanned_seconds += list_of_sessions[j].duration_seconds();
        }
    }

    return total_unplanned_seconds;
}

constexpr int kGreenPercent = 80;
constexpr int kYellowPercent = 50;

StudyStatus report_study_status(const Totals& totals){
    if(totals.total_planned_seconds == 0){
        return StudyStatus::NoPlan;
    }

    bool green_status =  totals.total_actual_seconds * 100 >= totals.total_planned_seconds * kGreenPercent;
    bool yellow_status =  totals.total_actual_seconds * 100 >= totals.total_planned_seconds * kYellowPercent;

    if(green_status){
        return StudyStatus::Green; 
    }else if(yellow_status){
         return StudyStatus::Yellow; 
    }else{
    return StudyStatus::Red;}

}
    
