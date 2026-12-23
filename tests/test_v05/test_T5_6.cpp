#include "core/session_log.hpp"

/*T5-6	new log; add_session("Reading", 0, 3600); then add_session("Writing", 3600, 0) | new log; add_session("Reading", 0, 3600); then add_session("Writing", 3600, 0) */
bool test_T5_6() {
    SessionLog new_log;
    bool new_session = new_log.add_session("Reading", 0, 3600);
    bool new_session_2 = new_log.add_session("Writing", 3600, 0);


    bool check_1 = new_session;
    bool check_4 = !new_session_2;
    bool check_3 = new_log.activity_count() == 1;
    bool check_2 = new_log.session_count() == 1;
    
    return check_1 && check_2 && check_3 && check_4;
}