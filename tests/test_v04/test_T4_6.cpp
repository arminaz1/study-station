#include "core/presence.hpp"


/*T4-6	classify -1 mm and 4001 mm, state Absent | Unknown for both*/
bool test_T4_6() {
    int distance_input_mm = -1;
    PresenceState state_input = PresenceState::Absent;
    bool output_state_1 = classify_distance(distance_input_mm, state_input) == Evidence::Unknown;

    distance_input_mm = 4001;
    state_input = PresenceState::Absent;
    bool output_state_2 = classify_distance(distance_input_mm, state_input) == Evidence::Unknown;

    distance_input_mm = -1;
    state_input = PresenceState::Present;
    bool output_state_3 = classify_distance(distance_input_mm, state_input) == Evidence::Unknown;

    distance_input_mm = 4001;
    state_input = PresenceState::Present;
    bool output_state_4 = classify_distance(distance_input_mm, state_input) == Evidence::Unknown;

    if(output_state_1 && output_state_2 && output_state_3 && output_state_4){
        return true;
    }
    return false;}