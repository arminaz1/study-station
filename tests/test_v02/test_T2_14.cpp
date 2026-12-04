#include <iostream>
#include <deque>
#include <optional>
#include <string>
#include "core/activity.hpp"
#include "core/session.hpp"
#include "core/session_line.hpp"
#include "platform/session_store.hpp"

bool test_T2_14(LoadResult file) {
    std::vector<Session> list_of_sessions{};
    std::deque<Activity> list_of_activies{};
    std::string path = "test_t2_14_emty_file.csv";
    file = open_file(path, list_of_activies, list_of_sessions);
    if(file.status != LoadStatus::OK || list_of_activies.size() != 0 || list_of_sessions.size() != 0){
        return false;
        }

    return true;
}