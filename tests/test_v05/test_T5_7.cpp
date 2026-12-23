#include "core/session_log.hpp"

/*T5-7	log A with one session of "Reading"; B = SessionLog(std::move(A)) (move construction) |	B has 1 session named "Reading" through its pointer; A has 0 activities and 0 sessions; then A.add_session("Writing", 0, 3600) returns true and A has 1 activity and 1 session (the moved-from log is reusable)*/
bool test_T5_7() {
    SessionLog log_A;
    SessionLog log_B;
    bool check_0 = log_A.add_session("Reading", 0, 3600);
    log_B = SessionLog(std::move(log_A));
    
    bool check_1 = log_B.session_count() == 1;
    bool check_2 = log_B.sessions().at(0).get_session_activity() == "Reading";
    bool check_3 = log_A.activity_count() == 0; 
    bool check_4 = log_A.session_count() == 0;
    bool check_5 = log_A.add_session("Writing", 0, 3600);
    bool check_6 = log_A.activity_count() == 1; 
    bool check_7 = log_A.session_count() == 1;

    return check_0 && check_1 && check_2 && check_3 && check_4 && check_5 && check_6 && check_7;
}