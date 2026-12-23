#include <iostream>
#include <string>
#include "core/session_line.hpp"
#include "core/session_log.hpp"

bool test_T2_7() {
    SessionLog log;
    const std::string& line = "Reading,-1,10";

    return !line_to_session(line, log);;
}