#include "core/presence.hpp"

bool test_T4_12() {
    PresenceTracker tracker;
    DistanceReading distance_reading {0, 500};
    tracker.update(distance_reading);

    distance_reading.distance_mm = 2000;
    distance_reading.timestamp_ms = 1000;
    tracker.update(distance_reading);

    
    distance_reading.distance_mm = 500;
    distance_reading.timestamp_ms = 1500;
    tracker.update(distance_reading);
    
    
    distance_reading.distance_mm = 500;
    distance_reading.timestamp_ms = 3400;
    tracker.update(distance_reading);

    bool check = tracker.state() == PresenceState::Absent;
    return check;
}
