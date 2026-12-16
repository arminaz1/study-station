#include "core/presence.hpp"

bool test_T4_8() {
    PresenceTracker tracker;
    bool check = tracker.state() == PresenceState::Absent;
    return check;
}