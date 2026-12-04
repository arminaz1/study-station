// #include <iostream>
// #include <string>
// #include <optional>
// #include "core/activity.hpp"
// #include "core/session.hpp"
// #include "core/session_line.hpp"

// bool test_T2_1(const std::string& line, std::deque<Activity>& activities);
// bool test_T2_2(const Session& session);
// bool test_T2_3_7(const std::string& line, std::deque<Activity>& activities);

// int main(){

//   std::deque<Activity> list_activities;
//   std::deque<Activity>& list_of_activities = list_activities;
//   std::optional<Activity> reading = Activity::create("Reading");

//   list_of_activities.push_back(reading.value());
  
//   std::cout << "\n\t\t\t{Action} Activity created:Activity: -> "<< list_of_activities.back().get_activity_name() << "\n\n";
  
//   const std::string& line_sample = "Reading,0,1500";
 
 
//   // #Test T2-1: line_to_session() with existing activity
//   std::cout << "\t\t\tTest T2-1-1: line_to_session() with existing activity\n";
//   bool t2_1_1 = (test_T2_1(line_sample, list_of_activities));
  
  
//   // #Test T2-1: line_to_session() with new activity
//   if(list_of_activities.size() != 0){
//     std::cout << "\n\t\t\t{Action} Delete Activity created: Activity: -> "<< list_of_activities.back().get_activity_name() << "\n\n";
//     list_of_activities.pop_back();
//   }
//   if(list_of_activities.size() == 0){
//     std::cout << "\n\t\t\t{Check}: No Activity in the list of activities size: -> "<< list_of_activities.size() << "\n\n";
//   }
//   std::cout << "\t\t\tTest T2-1-2: line_to_session() with new activity\n";
//   bool t2_1_2 = (test_T2_1(line_sample,list_of_activities));


//   // #Test T2-2: session_to_line()
//   if(list_of_activities.size() != 0){
//     for (const auto& activity_iter : list_of_activities) {
//         std::cout << "\n\t\t\t list of activities names: -> " << activity_iter.get_activity_name() << "\n";
//     }
//     std::cout << "\n\t\t\t{Action} Delete Activity created: Activity: -> "<< list_of_activities.back().get_activity_name() << "\n\n";
//     list_of_activities.pop_back();
//   }
//   bool t2_2_1 = false;
//   if(list_of_activities.size() == 0){
//     std::cout << "\n\t\t\t{Check}: No Activity in the list of activities size: -> "<< list_of_activities.size() << "\n\n";
//     reading = Activity::create("Reading");
//     list_of_activities.push_back(reading.value());
//     std::cout << "\n\t\t\t{Action} Activity created:Activity: -> "<< list_of_activities.back().get_activity_name() << "\n\n";
//     std::optional<Session> test_session = Session::create(&reading.value(), 0, 1500);
//     std::cout << "\n\t\t\t{Action} Session created: -> "<< "\""<< test_session.value().get_session_activity() << "\"," << test_session.value().get_start_time_seconds() << "," << test_session.value().get_end_time_seconds() << "\"" << "\n\n";
//     std::cout << "\t\t\tTest T2-2-1: session_to_line()\n";
//     t2_2_1 = test_T2_2(test_session.value());
//   }
  

//   //Test T2-3: line_to_session() with missing field (invalid line)
//   if(list_of_activities.size() != 0){
//     std::cout << "\n\t\t\t{Action} Delete Activity created: Activity: -> "<< list_of_activities.back().get_activity_name() << "\n\n";
//     list_of_activities.pop_back();
//   }
//   if(list_of_activities.size() == 0){
//     std::cout << "\n\t\t\t{Check}: No Activity in the list of activities size: -> "<< list_of_activities.size() << "\n\n";}

//   const std::string& line_sample_3 = "Reading,0,";
//   std::cout << "\t\t\tTest T2-3: line_to_session() with missing field (invalid line)\n";
//   bool t2_3_1 = (test_T2_3_7(line_sample_3, list_of_activities));
  
//   if(list_of_activities.size() == 0){
//     std::cout << "\n\t\t\t{Check}: No Activity created list of activities size: -> "<< list_of_activities.size() << "\n\n";
  
//   } else {
//     t2_3_1 = false;
//   }

//   //Test T2-4: line_to_session() with wrong format (invalid line)
//   const std::string& line_sample_4 = "Reading,abc,10";
//   std::cout << "\t\t\tTest T2-4: line_to_session() with wrong format (invalid line)\n";
//   bool t2_4_1 = (test_T2_3_7(line_sample_4, list_of_activities));

//   if(list_of_activities.size() == 0){
//     std::cout << "\n\t\t\t{Check}: No Activity created list of activities size: -> "<< list_of_activities.size() << "\n\n";
//   }else {
//     t2_4_1 = false;
//   }
//   //Test T2-5: line_to_session() with missing field (invalid line)
//   const std::string& line_sample_5 = ",0,10";
//   std::cout << "\t\t\tTest T2-5: line_to_session() with missing field (invalid line)\n";
//   bool t2_5_1 = (test_T2_3_7(line_sample_5, list_of_activities));
//     if(list_of_activities.size() == 0){
//     std::cout << "\n\t\t\t{Check}: No Activity created list of activities size: -> "<< list_of_activities.size() << "\n\n";
//   }else {
//     t2_5_1 = false;
//   }
//   //Test T2-6: line_to_session() with end time before start time (invalid line)
//   const std::string& line_sample_6 = "Reading,900,600";
//   std::cout << "\t\t\tTest T2-6: line_to_session() with end time before start time (invalid line)\n";
//   bool t2_6_1 = (test_T2_3_7(line_sample_6, list_of_activities));
//       if(list_of_activities.size() == 0){
//     std::cout << "\n\t\t\t{Check}: No Activity created list of activities size: -> "<< list_of_activities.size() << "\n\n";
//   }else {
//     t2_6_1 = false;
//   }
//   //Test T2-7: line_to_session() with negative time values (invalid line)
//   const std::string& line_sample_7 = "Reading,-1,10";
//   std::cout << "\t\t\tTest T2-7: line_to_session() with negative time values (invalid line)\n";
//   bool t2_7_1 = (test_T2_3_7(line_sample_7, list_of_activities));
//       if(list_of_activities.size() == 0){
//     std::cout << "\n\t\t\t{Check}: No Activity created list of activities size: -> "<< list_of_activities.size() << "\n\n";
//   }else {
//     t2_7_1 = false;
//   }
/////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//     std::cout <<  "\t\t\t|----------------------------------------|\n"
//               <<  "\t\t\t|              TEST SUMMARY              |\n"
//               <<  "\t\t\t|----------------------------------------|\n"
//               <<  "\n\t\t\tTEST RESULT: ->  " << std::boolalpha << ((t2_1_1 && t2_1_2 && t2_2_1 && t2_3_1 && t2_4_1 && t2_5_1 && t2_6_1 && t2_7_1) ? "Passed" : "Failed");

//     std::cout <<  "\n\t\t\ttest_T2_1_1: ->  " << std::boolalpha << (t2_1_1 ? "Passed" : "Failed") 
//               <<  "\n\t\t\ttest_T2_1_2: ->  " << std::boolalpha << (t2_1_2 ? "Passed" : "Failed")
//               <<  "\n\t\t\ttest_T2_2_1: ->  " << std::boolalpha << (t2_2_1 ? "Passed" : "Failed")
//               <<  "\n\t\t\ttest_T2_3_1: ->  " << std::boolalpha << (t2_3_1 ? "Passed" : "Failed")
//               <<  "\n\t\t\ttest_T2_4_1: ->  " << std::boolalpha << (t2_4_1 ? "Passed" : "Failed")
//               <<  "\n\t\t\ttest_T2_5_1: ->  " << std::boolalpha << (t2_5_1 ? "Passed" : "Failed")
//               <<  "\n\t\t\ttest_T2_6_1: ->  " << std::boolalpha << (t2_6_1 ? "Passed" : "Failed")
//               <<  "\n\t\t\ttest_T2_7_1: ->  " << std::boolalpha << (t2_7_1 ? "Passed" : "Failed")
//               <<  "\n";
//   return 0;
// }



#include <deque>
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include "core/activity.hpp"
#include "core/session.hpp"
#include "core/session_line.hpp"
#include "platform/session_store.hpp"

bool test_T2_13(LoadResult file);
bool test_T2_1(const std::string& line, std::deque<Activity>& activities);
bool test_T2_2(const Session& session);
bool test_T2_3_7(const std::string& line, std::deque<Activity>& activities);
bool test_T2_14(LoadResult file);
bool test_T2_15();
bool test_T2_16(); 
bool test_T2_17(); 
bool test_T2_18();
bool test_T2_19(); 
bool test_T2_20();

int main() {
    int failures = 0;
    // T2-1: valid line, Activity already in the deque
    std::deque<Activity> with_activity;
    with_activity.push_back(Activity::create("Reading").value());
    bool t2_1_existing = test_T2_1("Reading,0,1500", with_activity);
    std::cout << "T2-1 (Activity exists): " << (t2_1_existing ? "\tPASS" : "\tFAIL") << "\n";
    if (!t2_1_existing) ++failures;
 
    // T2-1: valid line, no Activity in the deque yet
    std::deque<Activity> without_activity;
    bool t2_1_new = test_T2_1("Reading,0,1500", without_activity);
    std::cout << "T2-1 (Activity is new): " << (t2_1_new ? "\tPASS" : "\tFAIL") << "\n";
    if (!t2_1_new) ++failures;
    
    // T2-2: session_to_line
    std::optional<Activity> reading = Activity::create("Reading");
    std::optional<Session> session = Session::create(&reading.value(), 0, 1500);
    bool t2_2 = test_T2_2(session.value());
    std::cout << "T2-2: " << (t2_2 ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n";
    if (!t2_2) ++failures;
    
    // T2-3 to T2-8: invalid lines, each with a fresh deque
    const std::string invalid_lines[] = {"Reading,0,", "Reading,abc,10", ",0,10", "Reading,900,600", "Reading,-1,10", "Reading,12abc,10"};
    const char* invalid_ids[] = {"T2-3", "T2-4", "T2-5", "T2-6 & T2-11", "T2-7", "T2-8"};
    for (int i = 0; i < 6; ++i) {
        std::deque<Activity> activities;
        bool passed = test_T2_3_7(invalid_lines[i], activities);
        if (activities.size() != 0) {
            std::cout << "debug: activities deque is not empty after test for " << invalid_ids[i] << "\n";
            passed = false;
        } 
        std::cout << invalid_ids[i] << ": " << (passed ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n";
        if (!passed) ++failures;
    }
    //T9: Activity with a comma in its name
    std::optional<Activity> two_activities = Activity::create("Reading, Writing");
    bool t2_9 = !two_activities.has_value();
     std::cout << "T2-9: " << (t2_9 ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n";
    if (!t2_9) ++failures;

    //T10: Activity with a newline in its name

    std::optional<Activity> break_line_activities = Activity::create("Math\nAlgebra");
    bool t2_10 = !break_line_activities.has_value();
    std::cout << "T2-10: " << (t2_10 ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n"; 
    if (!t2_10) ++failures;
     
    bool t2_12= false;
    std::deque<Activity> new_list_of_activities;
    std::optional<Activity> reading_activity = Activity::create("Reading");
    new_list_of_activities.push_back(reading_activity.value());


    if (new_list_of_activities.size() != 0) {
        size_t size_deq = new_list_of_activities.size();
        if (new_list_of_activities.back().get_activity_name() == reading_activity.value().get_activity_name()) {
            const std::string& invalid_lines_12 = "Reading,900,600";
            bool t2_12_result = test_T2_3_7(invalid_lines_12, new_list_of_activities);

            bool size_unchanged = new_list_of_activities.size() == size_deq;
            bool still_reading = !new_list_of_activities.empty()
                && new_list_of_activities.back().get_activity_name() == "Reading";

            if (!size_unchanged || !still_reading) {
                std::cout << "debug: deque changed after test for T2-12\n";
                t2_12_result = false;
                ++failures;
            }
            t2_12 = t2_12_result;
        }
    }
    std::cout << "T2-12: " << (t2_12 ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n";
    //T2-13: a missing file gives an empty list and no error.
    LoadResult test_file{};
    bool t2_13_1 = test_T2_13(test_file);
    std::cout << "T2-13: " << (t2_13_1 ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n";
    if (!t2_13_1) ++failures;

    //T2-14: a missing file gives an empty list and no error.
    LoadResult test_file_2{};
    bool t2_14 = test_T2_14(test_file_2);
    std::cout << "T2-14: " << (t2_14 ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n";
    if (!t2_14) ++failures;
    int counter = 14;
    //T2-15: save 3 sessions (one name with a space), then normal
    counter+=1;
    bool t2_15 = test_T2_15();
    std::cout << "T2-15: " << (t2_15 ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n";
    if (!t2_15) ++failures;
    // T2-16: a successful save leaves no .tmp file
    counter+=1;
    bool t2_16 = test_T2_16();
    std::cout << "T2-16: " << (t2_16 ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n";
    if (!t2_16) ++failures;
    // T2-17: cut-off last line: 2 sessions kept, cut-off reported
    counter+=1;
    bool t2_17 = test_T2_17();
    std::cout << "T2-17: " << (t2_17 ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n";
    if (!t2_17) ++failures;
    // T2-18: bad line in the middle: stops, reports its number and text
    counter+=1;
    bool t2_18 = test_T2_18();
    std::cout << "T2-18: " << (t2_18 ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n";
    if (!t2_18) ++failures;
    
    // T2-19: unfinished-session record: write, read, remove, read again
    counter+=1;
    bool t2_19 = test_T2_19();
    std::cout << "T2-19: " << (t2_19 ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n";
    if (!19) ++failures;
    // T2-20: a complete-looking last line without a newline is ignored and reported (R2-4)
    counter+=1;
    bool t2_20 = test_T2_20();
    std::cout << "T2-20: " << (t2_20 ? "\t\t\t\tPASS" : "\t\t\t\tFAIL") << "\n";
    if (!t2_20) ++failures;


    // std::ofstream("test_t2_15.csv", std::ios::trunc);
    std::string pass_text = "All T2-1 to T2-" +  std::to_string(counter) + "\t\tPASSED\n";
    std::cout << (failures == 0 ? pass_text : "Some tests \t\tFAILED\n");
    return failures == 0 ? 0 : 1;
}