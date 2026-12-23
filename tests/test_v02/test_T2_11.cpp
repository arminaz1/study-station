#include <string>
#include "core/session_line.hpp"

bool test_T2_11() {
    SessionLog log;
    std::string line = "Reading,900,600";
    bool check_1 = line_to_session(line, log);
    bool check_2 = log.activity_count() == 0;
    return !check_1 && check_2;
}