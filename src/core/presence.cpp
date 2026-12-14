
#include "presence.hpp"

constexpr int kMaxRangeMm = 4000;
constexpr int kEnterMm = 1000;
constexpr int kLeaveMm = 1200;
// constexpr int kPresentDebounceMs = 2000;
// constexpr int kAbsentDebounceMs = 10000;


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

