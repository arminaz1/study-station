
#include <string>
#include <filesystem>
#include <fstream>
#include "core/session_line.hpp"
#include "platform/session_store.hpp"
#include "core/session_log.hpp"

bool test_T2_15() {
    const std::string path = "test_tmp_t2_15.csv";
    SessionLog log_A;
    log_A.add_session("Reading", 0, 0);
    log_A.add_session("Writing",100, 100);
    log_A.add_session("Reading Writing", 200, 500);
    if (write_in_file(log_A, path) != SaveStatus::OK) {
        std::filesystem::remove(path);
        return false;
    }
    size_t save_size_session = log_A.session_count();

    std::string save_activity_1 = log_A.sessions().at(0).get_session_activity();
    std::string save_activity_2 = log_A.sessions().at(1).get_session_activity();
    std::string save_activity_3 = log_A.sessions().at(2).get_session_activity();
    long long save_session_start_1 = log_A.sessions().at(0).get_start_time_seconds();
    long long save_session_start_2 = log_A.sessions().at(1).get_start_time_seconds();
    long long save_session_start_3 = log_A.sessions().at(2).get_start_time_seconds();

    long long save_session_end_1 = log_A.sessions().at(0).get_end_time_seconds();
    long long save_session_end_2 = log_A.sessions().at(1).get_end_time_seconds();
    long long save_session_end_3 = log_A.sessions().at(2).get_end_time_seconds();

    SessionLog log_B;
    LoadResult result = open_file(path, log_B);
    std::filesystem::remove(path);

    bool check_1 = result.status == LoadStatus::OK;
    bool check_2 = save_size_session == log_B.session_count();
    bool check_3 = log_B.sessions().at(0).get_session_activity() == save_activity_1;
    bool check_4 = log_B.sessions().at(1).get_session_activity() == save_activity_2;
    bool check_5 = log_B.sessions().at(2).get_session_activity() == save_activity_3;
    bool check_6 = log_B.sessions().at(0).get_start_time_seconds() == save_session_start_1;
    bool check_7 = log_B.sessions().at(1).get_start_time_seconds() == save_session_start_2;
    bool check_8 = log_B.sessions().at(2).get_start_time_seconds() == save_session_start_3;
    bool check_9 = log_B.sessions().at(0).get_end_time_seconds() == save_session_end_1;
    bool check_10 = log_B.sessions().at(1).get_end_time_seconds() == save_session_end_2;
    bool check_11 = log_B.sessions().at(2).get_end_time_seconds() == save_session_end_3;

    return check_1 && check_2 && check_3 && check_4 && check_5 && check_6 && check_7 && check_8 && check_9 && check_10 && check_11;
}