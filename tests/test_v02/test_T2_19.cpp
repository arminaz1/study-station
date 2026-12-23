#include <filesystem>
#include <fstream>
#include <string>
#include "platform/session_store.hpp"
#include "core/session_log.hpp"





// T2-19: unfinished-session record: write, read, remove, read again
bool test_T2_19() {
    const std::string path = "test_tmp_t2_19.csv";
    bool check_1 = create_active_session(path, "Reading Math", 100) == SaveStatus::OK;
    ActiveSessionResult found = open_active_session(path);
    bool check_2 = found.active_session_st == ActiveSessionStatus::Unfinished
            && found.activity_name == "Reading Math"
            && found.start_time == 100;
    bool check_3 = remove_active_session(path);
    ActiveSessionResult gone = open_active_session(path);
    bool check_4 = gone.active_session_st == ActiveSessionStatus::NoFile;
    std::filesystem::remove(path);
    std::filesystem::remove(path + ".tmp");
    return check_1 && check_2 && check_3 && check_4;
}