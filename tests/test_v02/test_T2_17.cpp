#include <filesystem>
#include <fstream>
#include <string>
#include "platform/session_store.hpp"
#include "core/session_log.hpp"

static LoadResult load_from_text(const std::string& text,
                                 SessionLog& log) {
    const std::string path = "test_tmp_load.csv";
    {
        std::ofstream out(path, std::ios::binary);
        out << text;
    }   // the file is closed here, before it is read
    LoadResult result = open_file(path,log);
    std::filesystem::remove(path);
    return result;
}



// T2-17: cut-off last line: 2 sessions kept, cut-off reported
bool test_T2_17() {
    SessionLog log;
    LoadResult result = load_from_text("Reading,0,1500\nWriting,100,200\nReading,3", log);
    return result.status == LoadStatus::CutOffLine
        && log.activity_count() == 2
        && log.session_count() == 2
        && result.line_number == 3
        && result.line == "Reading,3";
}