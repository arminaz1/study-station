#include "core/presence.hpp"

bool test_T4_14() {
    PresenceTracker tracker;
    DistanceReading distance_reading {0, 500};
    tracker.update(distance_reading);

    
    distance_reading.timestamp_ms = 2000;
    distance_reading.distance_mm = 500;
    
    tracker.update(distance_reading);

    distance_reading.timestamp_ms = 3000;
    distance_reading.distance_mm = 1500;
    
    tracker.update(distance_reading);
    
    distance_reading.timestamp_ms = 13000;
    distance_reading.distance_mm = 1500;
    
    tracker.update(distance_reading);

    bool check = tracker.state() == PresenceState::Absent;
    return check;
}



