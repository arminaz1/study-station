#pragma once 
#include <string>
#include <vector>
#include "session.hpp"

struct PlanEntry{

    std::string plan_activity_name = "";
    long long plan_seconds{};

}; 

struct ActivityReport{

    std::string activity_name;
    long long planned_time_seconds{};
    long long actual_time_seconds{};
};


struct Totals{

long long total_planned_seconds{};
long long total_actual_seconds{};
long long unplanned_actual_seconds{};


};


enum class StudyStatus{ 
    Green, 
    Yellow, 
    Red, 
    NoPlan
};

long long actual_seconds_of_activity(const std::string& activity_name, const std::vector<Session>& list_of_sessions, long long week_start_seconds);

std::vector<ActivityReport> build_report(const std::vector<PlanEntry>& plan_entry, const std::vector<Session>& list_of_sessions, long long start_week_seconds);

Totals compute_totals(const std::vector<ActivityReport>& activity_report, long long unplanned);


long long unplanned_duration_seconds(
    const std::vector<PlanEntry>& plan_entry,
    const std::vector<Session>& list_of_sessions,
    long long start_week_seconds);



StudyStatus report_study_status(const Totals& totals);    