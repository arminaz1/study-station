#include "core/presence.hpp"

bool test_T4_11() {
    PresenceTracker tracker;
    DistanceReading distance_reading {0, 500};
    tracker.update(distance_reading);
    distance_reading.distance_mm = 500;
    distance_reading.timestamp_ms = 2000;
    tracker.update(distance_reading);
    bool check = tracker.state() == PresenceState::Present;
    return check;
}