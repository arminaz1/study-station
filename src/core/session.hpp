

#pragma once 
#include <optional>
#include "activity.hpp"
#include <string> 
#include <utility>
#include <memory>

class Session{
  public:
    static std::optional<Session> create(std::shared_ptr<const Activity> activity, long long start_time, long long end_time);
    long long duration_seconds() const;
    const std::string& get_session_activity() const;
    long long get_start_time_seconds() const;
    long long get_end_time_seconds() const;
  private:
    Session(std::shared_ptr<const Activity> activity, long long start_time, long long end_time);
    std::shared_ptr<const Activity> m_activity;
    long long m_start_time;
    long long m_end_time;
};

