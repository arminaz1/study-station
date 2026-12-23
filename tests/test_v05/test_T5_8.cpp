#include "core/session_log.hpp"

/*T5-8	log C holds one session of "Writing"; log A holds one session of "Reading"; C = std::move(A) |	C has activity count 1 and session count 1, named "Reading" (the old "Writing" is released); A is empty*/
bool test_T5_8() {
    SessionLog log_A;
    SessionLog log_C;
    bool check_0 = log_A.add_session("Reading", 0, 3600);
    bool check_1 = log_C.add_session("Writing", 0, 3600);
    log_C = std::move(log_A);
    
    bool check_2 = log_C.activity_count() == 1;
    bool check_3 = log_C.session_count() == 1;
    bool check_4 = log_C.sessions().at(0).get_session_activity() == "Reading";
    
    bool check_5 = log_A.activity_count() == 0;
    bool check_6 = log_A.session_count() == 0;

    return check_0 && check_1 && check_2 && check_3 && check_4 && check_5 && check_6;
}