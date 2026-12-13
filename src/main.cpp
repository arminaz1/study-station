#include <deque>
#include <iostream>
#include <string>
#include <vector>
#include <charconv>
#include <optional>
#include <iomanip>
#include "core/activity.hpp"
#include "core/session.hpp"
#include "platform/session_store.hpp"
#include "core/plan.hpp"

constexpr int kNameWidth = 12;
constexpr int kNumberWidth = 10;


int main(){
    std::vector<Session> list_of_sessions{};
    std::deque<Activity> list_of_activities;
    const std::string session_csv_path = "sessions.csv";
    
    const std::string active_session_csv_path = "active_session.csv";

    ActiveSessionResult loaded_active_csv_file = open_active_session(active_session_csv_path);

    switch(loaded_active_csv_file.active_session_st){
      case ActiveSessionStatus:: NoFile:
        std::cout << "No unfinished session found.\n";
        break;
      case ActiveSessionStatus:: CannotReadLine:
        std::cout << "Warning: " << active_session_csv_path << " could not be read and is ignored.\n";
        break;
      case ActiveSessionStatus:: Unfinished:
        std::cout << "Unfinished session found: " << loaded_active_csv_file.activity_name
                  << ", started at " << loaded_active_csv_file.start_time << " s. It is discarded.\n";
        break;
    
    }

    
    LoadResult loaded_csv_file = open_file(session_csv_path, list_of_activities, list_of_sessions);
    switch (loaded_csv_file.status){
      case LoadStatus::OK:
        std::cout << "Loaded " << list_of_sessions.size() << " session(s) from " << session_csv_path << ".\n";
        break;
      case LoadStatus::CannotOpen:
        std::cerr << "Error: cannot open " << session_csv_path << ".\n";
        return 1;
      case LoadStatus::MalformedLine:
        std::cerr << "Error: malformed line " << loaded_csv_file.line_number << " in "
                  << session_csv_path << ": " << loaded_csv_file.line << "\n";
        return 1;
      case LoadStatus::CutOffLine:
        std::cout << "Warning: last line " << loaded_csv_file.line_number << " of " << session_csv_path
                  << " is cut off and was ignored: " << loaded_csv_file.line << "\n";
        break;
    }
    
    std::vector<PlanEntry> list_of_plan_entry{};
    std::string answer{};
    std::cout << "Add a plan entry? (y/n): ";
    getline(std::cin, answer);
    while(answer == "y"){
      std::string planned_activity_name{};
      std::cout << "Enter Planned Activity: \t";
      getline(std::cin, planned_activity_name);
      if(!Activity::create(planned_activity_name).has_value()){
        std::cerr << "Error: planned activity name cannot create " << planned_activity_name << ".\n";
        return 1;
      }
      for(size_t i = 0; i < list_of_plan_entry.size(); ++i){
        if(list_of_plan_entry.at(i).plan_activity_name == planned_activity_name){
          std::cerr << "Error: " << planned_activity_name << " is already in the plan.\n";
          return 1;
        }
      }

      std::string planned_string_time_seconds{};
      long long planned_time_seconds{};
      std::cout << "Enter Planned time: \t";
      getline(std::cin, planned_string_time_seconds);
      auto [ptr3, ec3] = std::from_chars(
        planned_string_time_seconds.data(),
        planned_string_time_seconds.data() + planned_string_time_seconds.size(),
        planned_time_seconds
      );
      if(ec3 != std::errc() || ptr3 != planned_string_time_seconds.data() + planned_string_time_seconds.size() || planned_time_seconds < 0){
        std::cerr << "Error: planned time input malformed. " << planned_string_time_seconds << ".\n";
        return 1;
      }

      PlanEntry entry_plan{};
      entry_plan.plan_activity_name = planned_activity_name;
      entry_plan.plan_seconds = planned_time_seconds;
      list_of_plan_entry.push_back(entry_plan);

      std::cout << "Add another plan entry? (y/n): ";
      getline(std::cin, answer);
    }
   
    
    std::string activity_name;
    std::cout<< "Enter Activity Name: \t";
    getline(std::cin, activity_name);
    std::optional<Activity> new_activity = Activity::create(activity_name);
    if(!new_activity.has_value()){
      std::cerr << "Error: activity name cannot create " << activity_name << ".\n";
      return 1;
    }
    std::string start_time_string;
    
    std::cout<< "Enter Start Time: \t";
    getline(std::cin, start_time_string);
    long long start_time{};
    auto [ptr1, ec1] = std::from_chars(
								start_time_string.data(),
								start_time_string.data() + start_time_string.size(),
								start_time
						);

    if (ec1 != std::errc() || ptr1 != start_time_string.data() + start_time_string.size() || start_time < 0 ) {
            std::cerr << "Error: start time input malformed. " << start_time_string << ".\n";
						return 1;
				}
    
    // std::optional<Activity> new_activity = Activity::create(activity_name);
    SaveStatus create_active_session_file = create_active_session(active_session_csv_path, activity_name, start_time);

    switch (create_active_session_file){
      case SaveStatus::OK:
        std::cout << "Saved: " << activity_name<< ", " << start_time << " in " << active_session_csv_path << ".\n";
        break;
      case SaveStatus::CannotCreateTemp:
        std::cerr << "Error: cannot create " << active_session_csv_path << ".tmp.\n";
        return 1;
      case SaveStatus::RenameFailed:
        std::cerr << "Error: writing " << active_session_csv_path << " failed. " << active_session_csv_path<< " is unchanged.\n";
        return 1;
      case SaveStatus::WriteFailed:
        std::cerr << "Error: cannot replace " << active_session_csv_path << ".tmp with " << active_session_csv_path
                  << ".tmp. " << active_session_csv_path << " is unchanged.\n";
        return 1;
    }


    std::cout << "Enter End Time: \t";
    std::string end_time_string;
    getline(std::cin, end_time_string);
    long long end_time{};
    auto [end_ptr, end_ec] = std::from_chars(
      end_time_string.data(),
      end_time_string.data() + end_time_string.size(),
      end_time
    );

    
    if (end_ec != std::errc()
        || end_ptr != end_time_string.data() + end_time_string.size()
        || end_time < start_time) {
      std::cerr << "Error: end time input malformed or before the start time: " << end_time_string << ".\n";
      return 1;
    }


    const Activity* activity_ptr = nullptr;
		bool new_activity_added = false;


    if(activity_ptr == nullptr){
       new_activity_added = true;
       list_of_activities.push_back(new_activity.value());
       activity_ptr = &list_of_activities.back();}

    std::optional<Session> new_session = Session::create(activity_ptr,start_time, end_time);
		if(new_session.has_value()){
			list_of_sessions.push_back(new_session.value());
    }else if(new_activity_added == true){
			list_of_activities.pop_back();
			std::cerr << "Cannot Create the Session" << "\n";
      return 1;
		}else{
			std::cerr << "Cannot Create the Session" << "\n";
			return 1;        
		}



    std::vector<ActivityReport> activity_report = build_report(list_of_plan_entry, list_of_sessions, 0);
    long long unplanned = unplanned_duration_seconds(list_of_plan_entry, list_of_sessions, 0);

    Totals total_planned = compute_totals(activity_report, unplanned);
    StudyStatus study_status = report_study_status(total_planned);

    std::cout << std::left  << std::setw(kNameWidth) << "Activity"
              << std::right << std::setw(kNumberWidth) << "Planned"
              << std::setw(kNumberWidth) << "Actual" << "\n";

    for(size_t i = 0; i < activity_report.size(); ++i){
      std::cout << std::left  << std::setw(kNameWidth) << activity_report.at(i).activity_name
                << std::right << std::setw(kNumberWidth) << activity_report.at(i).planned_time_seconds
                << std::setw(kNumberWidth) << activity_report.at(i).actual_time_seconds << "\n";
    }

    std::cout << std::left  << std::setw(kNameWidth) << "Total"
              << std::right << std::setw(kNumberWidth) << total_planned.total_planned_seconds
              << std::setw(kNumberWidth) << total_planned.total_actual_seconds << "\n";

    std::cout << std::left  << std::setw(kNameWidth) << "Unplanned"
              << std::right << std::setw(kNumberWidth) << ""
              << std::setw(kNumberWidth) << total_planned.unplanned_actual_seconds << "\n";

    std::cout << "Status: ";
    switch (study_status) {
      case StudyStatus::Red:
        std::cout << "RED";
        break;
      case StudyStatus::Green:
        std::cout << "Green";
        break;
      case StudyStatus::Yellow:
        std::cout << "Yellow";
        break;
      case StudyStatus::NoPlan:
        std::cout << "NoPlan";
        break;
    }    
    std::cout<<std::endl;


    SaveStatus save_csv_file = write_in_file(list_of_sessions, session_csv_path);

    switch (save_csv_file){
      case SaveStatus::OK:
        std::cout << "Saved " << list_of_sessions.size() << " session(s) to " << session_csv_path << ".\n";
        break;
      case SaveStatus::CannotCreateTemp:
        std::cerr << "Error: cannot create " << session_csv_path << ".tmp.\n";
        return 1;
      case SaveStatus::RenameFailed:
        std::cerr << "Error: writing " << session_csv_path << " failed. " << session_csv_path << " is unchanged.\n";
        return 1;
      case SaveStatus::WriteFailed:
        std::cerr << "Error: cannot replace " << session_csv_path << ".tmp with " << session_csv_path
                  << ".tmp. " << session_csv_path << " is unchanged.\n";
        return 1;
    }

  if(!remove_active_session(active_session_csv_path)){
    std::cerr << "Error: cannot remove " << active_session_csv_path << ".\n";
    return 1;}

  return 0;
}



