#include "core/presence.hpp"

bool test_T4_10() {
    PresenceTracker tracker;
    DistanceReading distance_reading {0, 500};
    tracker.update(distance_reading);


    distance_reading.timestamp_ms = 1999;
    distance_reading.distance_mm = 500;
   
    tracker.update(distance_reading);
    bool check = tracker.state() == PresenceState::Absent;
    return check;
}