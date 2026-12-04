#include <deque>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include "core/activity.hpp"
#include "core/session.hpp"
#include "platform/session_store.hpp"

static LoadResult load_from_text(const std::string& text,
                                 std::deque<Activity>& activities,
                                 std::vector<Session>& sessions) {
    const std::string path = "test_tmp_load.csv";
    {
        std::ofstream out(path, std::ios::binary);
        out << text;
    }   // the file is closed here, before it is read
    LoadResult result = open_file(path, activities, sessions);
    std::filesystem::remove(path);
    return result;
}

// T2-16: a successful save leaves no .tmp file
bool test_T2_16() {
    const std::string path = "test_tmp_t2_16.csv";
    std::deque<Activity> activities;
    activities.push_back(Activity::create("Reading").value());
    std::vector<Session> sessions;
    sessions.push_back(Session::create(&activities[0], 0, 1500).value());

    bool ok = write_in_file(sessions, path) == SaveStatus::OK
              && std::filesystem::exists(path)
              && !std::filesystem::exists(path + ".tmp");
    std::filesystem::remove(path);
    std::filesystem::remove(path + ".tmp");
    return ok;
}

// T2-17: cut-off last line: 2 sessions kept, cut-off reported
bool test_T2_17() {
    std::deque<Activity> activities;
    std::vector<Session> sessions;
    LoadResult result = load_from_text("Reading,0,1500\nWriting,100,200\nReading,3", activities, sessions);
    return result.status == LoadStatus::CutOffLine
        && sessions.size() == 2
        && result.line_number == 3
        && result.line == "Reading,3";
}

// T2-18: bad line in the middle: stops, reports its number and text
bool test_T2_18() {
    std::deque<Activity> activities;
    std::vector<Session> sessions;
    LoadResult result = load_from_text("Reading,0,1500\nWriting,abc,200\nReading,300,400\n", activities, sessions);
    return result.status == LoadStatus::MalformedLine
        && sessions.size() == 1
        && result.line_number == 2
        && result.line == "Writing,abc,200";
}

// T2-19: unfinished-session record: write, read, remove, read again
bool test_T2_19() {
    const std::string path = "test_tmp_t2_19.csv";
    bool ok = create_active_session(path, "Reading Math", 100) == SaveStatus::OK;
    ActiveSessionResult found = open_active_session(path);
    ok = ok && found.active_session_st == ActiveSessionStatus::Unfinished
            && found.activity_name == "Reading Math"
            && found.start_time == 100;
    ok = ok && remove_active_session(path);
    ActiveSessionResult gone = open_active_session(path);
    ok = ok && gone.active_session_st == ActiveSessionStatus::NoFile;
    std::filesystem::remove(path);
    std::filesystem::remove(path + ".tmp");
    return ok;
}

// T2-20: a complete-looking last line without a newline is ignored and reported (R2-4)
bool test_T2_20() {
    std::deque<Activity> activities;
    std::vector<Session> sessions;
    LoadResult result = load_from_text("Reading,0,1500\nWriting,100,200\nReading,300,400", activities, sessions);
    return result.status == LoadStatus::CutOffLine
        && sessions.size() == 2
        && result.line_number == 3
        && result.line == "Reading,300,400";
}