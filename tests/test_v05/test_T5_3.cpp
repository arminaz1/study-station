#include "core/session_log.hpp"
/*T5-3 new log; find_or_create("")	| nullptr, activity count 0 */
bool test_T5_3() {
    SessionLog new_log;
    std::shared_ptr<const Activity> ptr_activity = new_log.find_or_create("");
    
    bool check_1  = ptr_activity == nullptr;

    bool check_2 = new_log.activity_count() == 0; 

    return check_1 && check_2;
}