
#include "presence.hpp"
#include <optional>

constexpr int kMaxRangeMm = 4000;
constexpr int kEnterMm = 1000;
constexpr int kLeaveMm = 1200;
constexpr int kPresentDebounceMs = 2000;
constexpr int kAbsentDebounceMs = 10000;


Evidence classify_distance(int distance_mm, PresenceState state)
{
    
    /*Absent State*/
    
    if(state == PresenceState::Absent && distance_mm  >= 0  && distance_mm <= kEnterMm)
    {
        return Evidence::Present;
    }
    if(state == PresenceState::Absent && distance_mm > kEnterMm && distance_mm <= kMaxRangeMm)
    {
        return Evidence::Absent;
    }

    /*Present State*/
    
    if(state == PresenceState::Present && distance_mm > kLeaveMm && distance_mm <= kMaxRangeMm )
    {
        return Evidence::Absent;
    }
    if(state == PresenceState::Present && distance_mm >= 0 && distance_mm <= kLeaveMm)
    {
        return Evidence::Present;
    }

    return Evidence::Unknown;


}



PresenceState PresenceTracker::state() const{
    return m_presence_state;
}


UpdateStatus PresenceTracker::update(const DistanceReading& reading){

    if(m_last_timestamp.has_value() && reading.timestamp_ms < m_last_timestamp.value()){
        
        return UpdateStatus::OutOfOrder;

    }
    m_last_timestamp = reading.timestamp_ms;
    
    Evidence new_state = classify_distance(reading.distance_mm, state());
    
    if(new_state == Evidence::Unknown){
        return UpdateStatus::Accepted;
    }
    
    if((new_state == Evidence::Present && state() == PresenceState::Present )
        || (new_state == Evidence::Absent && state() == PresenceState::Absent)){
        m_pending_start = std::nullopt;
        return UpdateStatus::Accepted;
    }

    if(!m_pending_start.has_value()){
        m_pending_start = reading.timestamp_ms;
        return UpdateStatus::Accepted;
    }
   

    if(state() == PresenceState::Absent && (reading.timestamp_ms - m_pending_start.value()) >= kPresentDebounceMs)
    {   
        m_pending_start = std::nullopt;
        m_presence_state = PresenceState::Present;
        return UpdateStatus::Accepted;
    }

    if(state() == PresenceState::Present && (reading.timestamp_ms - m_pending_start.value()) >= kAbsentDebounceMs)
    {
        m_pending_start = std::nullopt;
        m_presence_state = PresenceState::Absent;
        return UpdateStatus::Accepted;
    }

    return UpdateStatus::Accepted;

}