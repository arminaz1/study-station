#include "core/session_log.hpp"
/*T5-1 new log; find_or_create("Reading")	| non-null pointer, name "Reading", activity count 1*/
bool test_T5_1() {
    SessionLog new_log;
    std::shared_ptr<const Activity> ptr_activity = new_log.find_or_create("Reading");
    // const Activity* ptr_activity = new_log.find_or_create("Reading");
    bool check_1  = ptr_activity != nullptr;
    bool check_3  = ptr_activity -> get_activity_name() == "Reading"; 
    bool check_2 = new_log.activity_count() == 1; 

    return check_1 && check_2 && check_3;
}