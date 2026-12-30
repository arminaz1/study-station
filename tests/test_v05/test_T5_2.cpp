#include "core/session_log.hpp"
/*T5-2 new log; find_or_create("Reading") twice	| both calls return the same pointer, activity count 11*/
bool test_T5_2() {
    SessionLog new_log;
    std::shared_ptr<const Activity> ptr_activity = new_log.find_or_create("Reading");
    std::shared_ptr<const Activity> ptr_activity_2 = new_log.find_or_create("Reading");
    
    bool check_1  = ptr_activity != nullptr;
    bool check_4 = ptr_activity_2 != nullptr;
    bool check_5 = ptr_activity == ptr_activity_2;

    bool check_3  = ptr_activity -> get_activity_name() == "Reading"; 
    bool check_2 = new_log.activity_count() == 1; 

    return check_4 && check_5 && check_1 && check_2 && check_3;
}