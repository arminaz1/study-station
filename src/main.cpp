#include <deque>
#include <iostream>
#include <string>
#include <vector>
#include <charconv>
#include <optional>
#include "core/activity.hpp"
#include "core/session.hpp"
#include "platform/session_store.hpp"

int main(){
    std::vector<Session> list_of_sessions{};
    std::deque<Activity> list_of_activities;
    const std::string session_csv_path = "sessions.csv";
    // LoadResult loaded_csv_file = open_file(session_csv_path, list_of_activities, list_of_sessions);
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

   
    std::string activity_name;
    std::cout<< "Enter Activity Name: \t";
    getline(std::cin, activity_name);
    if(!Activity::create(activity_name).has_value()){
      std::cerr << "Error: activity name cannot create " << activity_name << ".\n";
      return 1;
    }
    std::string start_time_string;
    
    std::cout<< "Enter Start Time: \t";
    getline(std::cin, start_time_string);
    long long start_time;
    auto [ptr1, ec1] = std::from_chars(
								start_time_string.data(),
								start_time_string.data() + start_time_string.size(),
								start_time
						);

    if (ec1 != std::errc() || ptr1 != start_time_string.data() + start_time_string.size() || start_time < 0 ) {
            std::cerr << "Error: start time input malformed. " << start_time_string << ".\n";
						return 1;
				}
    
    std::optional<Activity> reading_activity = Activity::create(activity_name);
    SaveStatus create_active_session_file = create_active_session(active_session_csv_path, activity_name, start_time);

    switch (create_active_session_file){
      case SaveStatus::OK:
        std::cout << "Saved: " << activity_name<< ", " << start_time << " in " << active_session_csv_path << ".\n";
        break;
      case SaveStatus::CannotCreateTemp:
        std::cerr << "Error: cannot create " << active_session_csv_path << ".tmp.\n";
        return 1;
      case SaveStatus::RenameFailed:
        std::cerr << "Error: writing " << active_session_csv_path << ".tmp failed. " << active_session_csv_path<< " is unchanged.\n";
        return 1;
      case SaveStatus::WriteFailed:
        std::cerr << "Error: cannot replace " << active_session_csv_path << " with " << active_session_csv_path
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

		for(const Activity& activity_iter : list_of_activities)  {
      std::cout << "Before:"<< activity_iter.get_activity_name() << "\n";
			if(activity_iter.get_activity_name() == activity_name){
				 activity_ptr = &activity_iter;
					//  break;
								}
		}
    if(activity_ptr == nullptr){
       new_activity_added = true;
       list_of_activities.push_back(reading_activity.value());
       activity_ptr = &list_of_activities.back();}

    std::optional<Session> reading_session = Session::create(activity_ptr,start_time, end_time);
		if(reading_session.has_value()){
			list_of_sessions.push_back(reading_session.value());
    }else if(new_activity_added == true){
			list_of_activities.pop_back();
			std::cerr << "Cannot Create the Session" << "\n";
      return 1;
		}else{
			std::cerr << "Cannot Create the Session" << "\n";
			return 1;        
		}
   
    for(const Activity& activity_iter : list_of_activities)  {
      std::cout << "After:"<< activity_iter.get_activity_name() << "\n";
		}
    
    if(reading_session.has_value()){
      
    }else{
      std::cerr << "Error: Session cannot created" << ".\n";
      return 1;
    }

    SaveStatus save_csv_file = write_in_file(list_of_sessions, session_csv_path);

    switch (save_csv_file){
      case SaveStatus::OK:
        std::cout << "Saved " << list_of_sessions.size() << " session(s) to " << session_csv_path << ".\n";
        break;
      case SaveStatus::CannotCreateTemp:
        std::cerr << "Error: cannot create " << session_csv_path << ".tmp.\n";
        return 1;
      case SaveStatus::RenameFailed:
        std::cerr << "Error: writing " << session_csv_path << ".tmp failed. " << session_csv_path << " is unchanged.\n";
        return 1;
      case SaveStatus::WriteFailed:
        std::cerr << "Error: cannot replace " << session_csv_path << " with " << session_csv_path
                  << ".tmp. " << session_csv_path << " is unchanged.\n";
        return 1;
    }

  if(!remove_active_session(active_session_csv_path)){
    std::cerr << "Error: cannot remove " << active_session_csv_path << ".\n";
    return 1;}

  return 0;
}



