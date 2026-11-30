#include "platform/session_store.hpp"
#include <deque>
#include <filesystem>
#include <fstream>

#include <optional>
#include <vector>
#include <system_error>
#include "core/activity.hpp"
#include "core/session.hpp"
#include "core/session_line.hpp"


LoadResult open_file(const std::string& path, std::deque<Activity>& list_of_activities, std::vector<Session>& list_of_sessions){
    LoadResult file_read_result;
    file_read_result.status = LoadStatus::OK;
    bool path_check = std::filesystem::exists(path);
    std::ifstream file;

    if (path_check) {
        file.open(path);
        if (file.is_open()) {
           file_read_result.status = LoadStatus::OK;
        } else {
            file_read_result.status = LoadStatus::CannotOpen;
        }
    } else {
        file_read_result.status = LoadStatus::OK;
    }
    if(file_read_result.status == LoadStatus::OK){

        std::optional<Session> load_session_line{};
        while(std::getline(file, file_read_result.line)){
            file_read_result.line_number += 1;
            load_session_line = line_to_session(file_read_result.line, list_of_activities);
            if(file.eof())
                {
                    file_read_result.status = LoadStatus::CutOffLine;
                    return file_read_result;
                }
            if(load_session_line.has_value()){
                    list_of_sessions.push_back(load_session_line.value());
            }
            else if(!load_session_line.has_value() ){
                    file_read_result.status = LoadStatus::MalformedLine;
                    return file_read_result;
            }
            

        }
    }


    return file_read_result;
}

SaveStatus write_in_file(const std::vector<Session>& list_of_sessions, const std::string& path){
    std::string tmp_path = path + ".tmp";
    std::ofstream write_file(tmp_path);

    
    if(write_file){
        for(size_t i = 0; i < list_of_sessions.size() ; i++){
            write_file << session_to_line(list_of_sessions.at(i)) << "\n";

        }
        if (!write_file.flush()) {

            return SaveStatus::WriteFailed;

        }
        write_file.close();
        std::error_code ec;
        std::filesystem::rename(tmp_path,path, ec);
        if (ec) {

        return SaveStatus::RenameFailed;
        }
    }else if (!write_file){

        return SaveStatus::CannotCreateTemp;    
    }

    return SaveStatus::OK;
}