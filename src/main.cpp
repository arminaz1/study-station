#include <deque>
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include "core/activity.hpp"
#include "core/session.hpp"
#include "platform/session_store.hpp"

int main(){
    std::vector<Session> list_of_sessions{};
    std::deque<Activity> list_of_activities;
    const std::string& path = "sessions.csv";
    LoadResult loaded_csv_file = open_file(path, list_of_activities, list_of_sessions);
    if(loaded_csv_file.status == LoadStatus::MalformedLine){
      std::cerr << "there is malformed line in the file: ";
    }
    switch (loaded_csv_file.status){
      case LoadStatus::OK:
        std::cout << "File Open Successfully" << "\n";
        break;
      case LoadStatus::CannotOpen:
        std::cerr << "Error | Opening path:  -> \t" << path <<  "\n";
        return 1;
      case LoadStatus::MalformedLine:
        std::cerr << "Error | Malformed Line -> \t" << "Line Number: " << loaded_csv_file.line_number << " | " << loaded_csv_file.line << "\n";
        return 1;
      case LoadStatus::CutOffLine:
        std::cout << "Warning | Cutoff Line -> \t" << "Line Number: " << loaded_csv_file.line_number << " | " << loaded_csv_file.line << "\n";
        break;
    }


    
    SaveStatus save_csv_file = write_in_file(list_of_sessions, path);

    switch (save_csv_file){
      case SaveStatus::OK:
        std::cout << "File Written Successfully" << "\n";
        break;
      case SaveStatus::CannotCreateTemp:
        std::cerr << "Error | Cannot Create Temp file:  -> \t" << path << ".tmp" <<  "\n";
        return 1;
      case SaveStatus::RenameFailed:
        std::cerr << "Error | Cannot Rename " << path << ".tmp to -> " << path << "\n";
        return 1;
      case SaveStatus::WriteFailed:
        std::cerr << "Error | Cannot write in to the file" << "\n";
        return 1;
    }



  return 0;
}



