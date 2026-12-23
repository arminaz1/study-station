#include <string>
#include "core/session_line.hpp"
#include "platform/session_store.hpp"
#include "core/session_log.hpp"

bool test_T2_13() {
    LoadResult file{};
    SessionLog log;
    std::string path = "core1/test_tmp_missing.csv";
    file = open_file(path, log);
    bool check_1 = file.status == LoadStatus::OK;
    bool check_2 = log.activity_count() == 0;
    bool check_3 = log.session_count() == 0;


    return check_1 && check_2 && check_3;
}