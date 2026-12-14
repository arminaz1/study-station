#include "core/presence.hpp"


/*T4-3	classify 1200 mm, state Present	| Present (leave limit is inclusive)*/
bool test_T4_3() {
    int distance_input_mm = 1200;
    PresenceState state_input = PresenceState::Present;
    bool output_state = classify_distance(distance_input_mm, state_input) == Evidence::Present;
    if(output_state){
        return true;
    }
    return false;
}