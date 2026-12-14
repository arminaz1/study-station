#include "core/presence.hpp"


/*T4-5	classify 1100 mm in state Absent, then 1100 mm in state Present | Absent, then Present (dead band follows the state)*/
bool test_T4_5() {
    int distance_input_mm = 1100;
    PresenceState state_input = PresenceState::Absent;
    bool output_state_1 = classify_distance(distance_input_mm, state_input) == Evidence::Absent;

    state_input = PresenceState::Present;
    bool output_state_2 = classify_distance(distance_input_mm, state_input) == Evidence::Present;

    if(output_state_1 && output_state_2){
        return true;
    }
    return false;
}