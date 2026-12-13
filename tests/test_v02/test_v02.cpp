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