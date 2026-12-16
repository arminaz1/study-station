#include "core/presence.hpp"

bool test_T4_19() {
            PresenceTracker tracker;
    DistanceReading distance_reading {1000, 500};
    bool check_1 = tracker.update(distance_reading) == UpdateStatus::Accepted;

    
    distance_reading.timestamp_ms = 1000;
    distance_reading.distance_mm = 500;
    
    bool check_2 = tracker.update(distance_reading) == UpdateStatus::Accepted;



    bool check = check_1 && check_2;
    return check;
}