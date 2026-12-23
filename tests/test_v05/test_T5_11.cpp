#include "core/session_log.hpp"

/*T5-11	log with one session of "Reading"; move-assign 
        it to itself through a reference (SessionLog& same = log; log = std::move(same);) C has 
            | activity count 1 and session count 1, named "Reading" (the old "Writing" is released); A is empty*/
bool test_T5_11() {
    SessionLog log_A;
    bool check_1 = log_A.add_session("Reading", 0, 3600);
    SessionLog& same = log_A;
    log_A = std::move(same);

    bool check_2 = log_A.activity_count() == 1;
    bool check_3 = log_A.session_count() == 1;
    bool check_4 = log_A.sessions().at(0).get_session_activity() == "Reading";
    

    return check_1 && check_2 && check_3 && check_4;
}