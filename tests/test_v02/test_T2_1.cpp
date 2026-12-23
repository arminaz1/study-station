#include <string>
#include "core/session_line.hpp"
#include "core/session_log.hpp"

bool test_T2_1() {
    const std::string& line = "Reading,0,1500";
    SessionLog log;
    bool check_1 = line_to_session(line, log);
    bool check_2 = log.sessions().at(0).get_session_activity() == "Reading";
    bool check_3 = log.sessions().at(0).get_start_time_seconds() == 0;
    bool check_4 = log.sessions().at(0).get_end_time_seconds() == 1500;

    return check_1 && check_2 && check_3 && check_4;
}