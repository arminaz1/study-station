
#include <string>
#include "core/session_line.hpp"
#include "core/session_log.hpp"

bool test_T2_12() {
    SessionLog log;
    log.find_or_create("Reading");
    std::string line = "Reading,900,600";
    bool check_1 = line_to_session(line, log);
    bool check_2 = log.activity_count() == 1;
    return !check_1 && check_2;
}