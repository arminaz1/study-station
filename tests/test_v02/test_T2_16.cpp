#include <filesystem>
#include <fstream>
#include <string>
#include "platform/session_store.hpp"
#include "core/session_log.hpp"

// T2-16: a successful save leaves no .tmp file
bool test_T2_16() {
    const std::string path = "test_tmp_t2_16.csv";
    SessionLog log;
    log.add_session("Reading", 0, 3200);
    bool check_1 = write_in_file(log, path) == SaveStatus::OK
              && std::filesystem::exists(path)
              && !std::filesystem::exists(path + ".tmp");
    std::filesystem::remove(path);
    std::filesystem::remove(path + ".tmp");
    return check_1;
}
