#include <vector>
#include <optional>
#include <memory>
#include "activity.hpp"
#include "session.hpp"
#include "session_log.hpp"


SessionLog::SessionLog(SessionLog&& other) noexcept : m_activities(std::move(other.m_activities)), m_sessions(std::move(other.m_sessions)){
	other.m_sessions.clear(); 
	other.m_activities.clear();
}


SessionLog& SessionLog::operator=(SessionLog&& other) noexcept
{
    if (this == &other) {          
        return *this;
    }
	m_sessions.clear();
	m_sessions = std::move(other.m_sessions);
    m_activities.clear();               
    m_activities = std::move(other.m_activities);
		
	other.m_sessions.clear();
    other.m_activities.clear();
	   
    return *this;                  
}


std::shared_ptr<const Activity> SessionLog::find_or_create(const std::string& name){
    for(size_t i = 0; i < m_activities.size(); ++i){
        if(name == m_activities.at(i)->get_activity_name()){
            return m_activities.at(i);
        }
    }
    std::optional<Activity> new_activity = Activity::create(name);
    if(!new_activity.has_value()){
        return nullptr;
    }

	m_activities.push_back(std::make_shared<Activity>(std::move(new_activity.value())));
    // std::unique_ptr<Activity> temp = std::make_shared<Activity>(new_activity.value());
	// m_activities.push_back(std::move(temp));
    
	return m_activities.back();
}
    

bool SessionLog::add_session(const std::string& activity_name, long long start_time, long long end_time){
    size_t vector_activity_size = m_activities.size();
	std::shared_ptr<const Activity> activity_ptr = find_or_create(activity_name);
	if(activity_ptr == nullptr){
		return false;
	}
	bool new_activity_added = m_activities.size() != vector_activity_size;
	std::optional<Session> new_session = Session::create(std::move(activity_ptr), start_time, end_time);
	
	if(new_activity_added && !new_session.has_value()){
		m_activities.pop_back();
		return false;
	}
	if(new_session.has_value()){
			m_sessions.push_back(new_session.value());
			return true;
	}
	return false;        
}


std::size_t SessionLog::activity_count() const{return m_activities.size();};

std::size_t SessionLog::session_count() const{return m_sessions.size();};

const std::vector<Session>& SessionLog::sessions() const{ return m_sessions;}