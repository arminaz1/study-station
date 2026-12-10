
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