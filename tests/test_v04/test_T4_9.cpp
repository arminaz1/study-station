#include "core/presence.hpp"

bool test_T4_9() {
    PresenceTracker tracker;
    DistanceReading distance_reading {0, 500};
    tracker.update(distance_reading);
    bool check = tracker.state() == PresenceState::Absent;
    return check;
}