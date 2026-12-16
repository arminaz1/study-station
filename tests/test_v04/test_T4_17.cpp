#include "core/presence.hpp"

bool test_T4_17() {
    PresenceTracker tracker;
    DistanceReading distance_reading {0, -5};
    tracker.update(distance_reading);

    
    distance_reading.timestamp_ms = 5000;
    distance_reading.distance_mm = 9999;
    
    tracker.update(distance_reading);


    bool check = tracker.state() == PresenceState::Absent;
    return check;
}