#include "core/session_log.hpp"

/*T5-5	new log; add_session("Reading", 0, 3600) |	returns true, session count 1, its duration is 3600*/
bool test_T5_5() {
    SessionLog new_log;
    bool new_session = new_log.add_session("Reading", 0, 3600);


    bool check_1 = new_session;

    bool check_2 = new_log.session_count() == 1;
    
    bool check_3 = new_log.sessions().at(0).duration_seconds() == 3600;

    return check_1 && check_2 && check_3;
}