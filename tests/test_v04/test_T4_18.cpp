#include "core/presence.hpp"

bool test_T4_18() {

    PresenceTracker tracker;
    DistanceReading distance_reading {1000, 500};
    tracker.update(distance_reading);

    
    distance_reading.timestamp_ms = 500;
    distance_reading.distance_mm = 500;
    
    bool check_1 = tracker.update(distance_reading) == UpdateStatus::OutOfOrder;

    distance_reading.timestamp_ms = 3000;
    distance_reading.distance_mm = 500;
    
    tracker.update(distance_reading);


    bool check_2 = tracker.state() == PresenceState::Present;
    bool check = check_1 && check_2;
    return check;
}