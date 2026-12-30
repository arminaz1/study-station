#include "core/session_log.hpp"

/*T5-4 new log; keep the pointer p of "Reading"; then find_or_create 1000 other names	| p still points to an activity named "Reading" (address is stable)*/
bool test_T5_4() {
    SessionLog new_log;
    std::shared_ptr<const Activity> p = new_log.find_or_create("Reading");
    for(size_t i = 1; i < 1001; i++){
        new_log.find_or_create("new_activity_" +  std::to_string(i));
    }
    bool check_1 = p -> get_activity_name() == "Reading";
    bool check_2 = new_log.activity_count() == 1001; 

    return check_1 && check_2;
}