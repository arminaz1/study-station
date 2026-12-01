

#include <deque>
#include <filesystem>
#include <fstream>
#include <charconv>
#include <optional>
#include <vector>
#include <system_error>
#include "core/activity.hpp"
#include "core/session.hpp"
#include "core/session_line.hpp"
#include "platform/session_store.hpp"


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


ActiveSessionResult open_active_session(const std::string& path){
    ActiveSessionResult active_session_result;
    bool path_check = std::filesystem::exists(path);
    std::ifstream file;
    std::string line;
    size_t first_comma{};
    if(!path_check){
        active_session_result.active_session_st  = ActiveSessionStatus::NoFile;
        return active_session_result;
    }

    if(path_check){
        file.open(path);
        if(file.is_open()){ 
            if(std::getline(file, line) && line.find(',') != std::string::npos){
		        first_comma = line.find(',');
	        }
            else{
                active_session_result.active_session_st  = ActiveSessionStatus::CannotReadLine;
			    return active_session_result;
	        }            
        }else{
            active_session_result.active_session_st  = ActiveSessionStatus::CannotReadLine;
            return active_session_result;
        }
    }

    active_session_result.activity_name = line.substr(0, first_comma);
	std::string start_time_string = line.substr(first_comma + 1);

    auto [ptr1, ec1] = std::from_chars(
		start_time_string.data(),
		start_time_string.data() + start_time_string.size(),
		active_session_result.start_time
	);

	if ((ec1 != std::errc() || ptr1 != start_time_string.data() + start_time_string.size())) {
			active_session_result.active_session_st  = ActiveSessionStatus::CannotReadLine;
			return active_session_result;
	}

    if (active_session_result.activity_name == "" || active_session_result.activity_name.find_first_of(",\n\r") != std::string::npos) {
			active_session_result.active_session_st  = ActiveSessionStatus::CannotReadLine;
			return active_session_result;
	}

    if (active_session_result.start_time < 0) {
			active_session_result.active_session_st  = ActiveSessionStatus::CannotReadLine;
			return active_session_result;
	}
    active_session_result.active_session_st  = ActiveSessionStatus::Unfinished;        
    return active_session_result;            
}


SaveStatus create_active_session(const std::string& path, const std::string& activity_name, long long start_time){
    std::string tmp_path = path + ".tmp";
    std::ofstream write_file(tmp_path);
    if(!write_file){
        return SaveStatus::CannotCreateTemp;
    }

    if(write_file){
        write_file << activity_name << "," << start_time << "\n";
        if (!write_file.flush()) {
            return SaveStatus::WriteFailed;
        }
    }

    write_file.close();

    std::error_code ec;
    std::filesystem::rename(tmp_path,path, ec);

    if (ec) {
        return SaveStatus::RenameFailed;
    }

    return SaveStatus::OK;
}

bool remove_active_session(const std::string& path){
    std::error_code ec;
    std::filesystem::remove(path, ec);
    if (ec) {
        return false;
    } 
    return true;

}