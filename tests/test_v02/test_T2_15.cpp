#include <iostream>
#include <deque>
#include <optional>
#include <string>
#include <filesystem>
#include <fstream>
#include "core/activity.hpp"
#include "core/session.hpp"
#include "core/session_line.hpp"
#include "platform/session_store.hpp"

bool test_T2_15() {
    const std::string path = "test_tmp_t2_15.csv";

    std::deque<Activity> activities;
    activities.push_back(Activity::create("Reading").value());
    activities.push_back(Activity::create("Writing").value());
    activities.push_back(Activity::create("Reading Writing").value());

    std::vector<Session> saved;
    saved.push_back(Session::create(&activities[0], 0, 0).value());
    saved.push_back(Session::create(&activities[1], 100, 100).value());
    saved.push_back(Session::create(&activities[2], 200, 500).value());

    if (write_in_file(saved, path) != SaveStatus::OK) {
        std::filesystem::remove(path);
        return false;
    }

    std::deque<Activity> loaded_activities;
    std::vector<Session> loaded;
    LoadResult result = open_file(path, loaded_activities, loaded);
    std::filesystem::remove(path);

    if (result.status != LoadStatus::OK || loaded.size() != saved.size()) {
        return false;
    }
    for (size_t i = 0; i < saved.size(); ++i) {
        if (loaded[i].get_session_activity() != saved[i].get_session_activity()
            || loaded[i].get_start_time_seconds() != saved[i].get_start_time_seconds()
            || loaded[i].get_end_time_seconds() != saved[i].get_end_time_seconds()) {
            return false;
        }
    }
    
    return true;
}