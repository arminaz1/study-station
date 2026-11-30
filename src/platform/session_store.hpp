#pragma once
#include <deque>
#include <string>
#include <vector>
#include "core/activity.hpp"
#include "core/session.hpp"
enum class LoadStatus {
    OK,
    CannotOpen,
    MalformedLine,
    CutOffLine
};

enum class SaveStatus {
    OK,
    WriteFailed,
    RenameFailed,
    CannotCreateTemp
};


struct LoadResult {
    LoadStatus status= LoadStatus::OK;  // the enum
    size_t line_number{};  // which line failed
    std::string line{};    // the text of that line
};


LoadResult open_file(const std::string& path, std::deque<Activity>& list_of_activities, std::vector<Session>& list_of_sessions);

SaveStatus write_in_file(const std::vector<Session>& list_of_sessions, const std::string& path);