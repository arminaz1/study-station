#include "core/presence.hpp"
/*T4-4	classify 1201 mm, state Present	| Absent*/
bool test_T4_4() {
    int distance_input_mm = 1201;
    PresenceState state_input = PresenceState::Present;
    bool output_state = classify_distance(distance_input_mm, state_input) == Evidence::Absent;
    if(output_state){
        return true;
    }
    return false;
}