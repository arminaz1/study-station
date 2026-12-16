#include "core/presence.hpp"


/*T4-2	classify 1001 mm, state Absent	| Absent*/
bool test_T4_2() {
    int distance_input_mm = 1001;
    PresenceState state_input = PresenceState::Absent;
    bool output_state = classify_distance(distance_input_mm, state_input) == Evidence::Absent;
    if(output_state){
        return true;
    }
    return false;
}