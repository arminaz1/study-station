#include "core/presence.hpp"


/*T4-1	classify 1000 mm, state Absent	| Present (enter limit is inclusive)	boundary*/
bool test_T4_1() {
    int distance_input_mm = 1000;
    PresenceState state_input = PresenceState::Absent;
    bool output_state = classify_distance(distance_input_mm, state_input) == Evidence::Present;
    if(output_state){
        return true;
    }
    return false;
}