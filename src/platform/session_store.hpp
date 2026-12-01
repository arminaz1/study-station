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

enum class ActiveSessionStatus{
    NoFile,
    Unfinished,
    CannotReadLine,
};

struct ActiveSessionResult{
    ActiveSessionStatus  active_session_st;
    std::string activity_name;
    long long start_time;
};

ActiveSessionResult open_active_session(const std::string& path);


SaveStatus create_active_session(const std::string& path, const std::string& activity_name, long long start_time);

bool remove_active_session(const std::string& path);