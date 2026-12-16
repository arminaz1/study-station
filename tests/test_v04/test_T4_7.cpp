#include "core/presence.hpp"

/*T4-7	classify 0 mm in state Absent, then 4000 mm in state Present |	Present, then Absent (both limits of the range are valid)*/
bool test_T4_7() {
    int distance_input_mm = 0;
    PresenceState state_input = PresenceState::Absent;
    bool output_state_1 = classify_distance(distance_input_mm, state_input) == Evidence::Present;

    distance_input_mm = 4000;
    state_input = PresenceState::Present;
    bool output_state_2 = classify_distance(distance_input_mm, state_input) == Evidence::Absent;

    
    if(output_state_1 && output_state_2){
        return true;
    }

    return false;
}