#include <iostream>
#include <string>
#include "core/session_line.hpp"
#include "core/session_log.hpp"

bool test_T2_5() {
    SessionLog log;
    const std::string& line = ",0,10";

    return !line_to_session(line, log);;
}