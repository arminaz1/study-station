
#include <optional>
#include "session.hpp"
#include "activity.hpp"
#include <utility>
#include <memory>


Session::Session(std::shared_ptr<const Activity> activity, long long start_time, long long end_time) 
: m_activity{std::move(activity)}, m_start_time{start_time}, m_end_time{end_time} {}

const std::string& Session::get_session_activity() const{
  return m_activity ->get_activity_name();
}

long long Session:: duration_seconds() const{
  return m_end_time - m_start_time;
}

long long Session::get_start_time_seconds() const{
  return m_start_time;
}

long long Session::get_end_time_seconds() const{
  return m_end_time;
}

std::optional<Session> Session::create(std::shared_ptr<const Activity> activity, long long start_time, long long end_time){
  if(start_time > end_time || start_time < 0 || !activity){
    return std::nullopt;
  }
  return Session(std::move(activity), start_time, end_time);
}