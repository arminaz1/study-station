#pragma once
#include <deque>
#include <string>
#include <optional>
#include "activity.hpp"
#include "session.hpp"
#include "session_log.hpp"

std::string session_to_line(const Session& session);
bool line_to_session(const std::string& line, SessionLog& log);