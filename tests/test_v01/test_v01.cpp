#include <iostream>
#include <optional>
#include "core/activity.hpp"
#include "core/session.hpp"
#include <memory>

bool test_T1_1();
bool test_T1_2();
bool test_T1_3();
bool test_T1_4();
bool test_T1_5();
bool test_T1_6();
bool test_T1_7();
bool test_T1_8();
bool test_T1_9();

int main() {
    
    int counter = 0;
    int failures = 0;
    
    // T1: create("Reading") stores the name
    counter+=1;
    bool t1_1 = test_T1_1();
    std::cout << "T1-1: " << (t1_1 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t1_1) ++failures;
    
    // T1: create("") is rejected    
    counter+=1;
    bool t1_2 = test_T1_2();
    std::cout << "T1-2: " << (t1_2 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t1_2) ++failures;

    // T3: a session from 0 to 1500 has the activity name and duration 1500
    // reading is valid (T1 checks it), so taking its address is safe here
    counter+=1;
    bool t1_3 = test_T1_3();
    std::cout << "T1-3: " << (t1_3 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t1_3) ++failures;   

      // T4: start equal to end is accepted, duration is 0
    counter+=1;
    bool t1_4 = test_T1_4();
    std::cout << "T1-4: " << (t1_4 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t1_4) ++failures;
        // T5: start after end is rejected
    counter+=1;
    bool t1_5 = test_T1_5();
    std::cout << "T1-5: " << (t1_5 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t1_5) ++failures;
    //T6	Session start -1, end 10	rejected
    counter+=1;
    bool t1_6 = test_T1_6();
    std::cout << "T1-6: " << (t1_6 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t1_6) ++failures;
    // T7 Session start 0, end 0	accepted, duration is 0
    counter+=1;
    bool t1_7 = test_T1_7();
    std::cout << "T1-7: " << (t1_7 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t1_7) ++failures;
// T8	Session for "Reading", 0 to 1500	activity name is "Reading"
    counter+=1;
    bool t1_8 = test_T1_8();
    std::cout << "T1-8: " << (t1_8 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t1_8) ++failures;
// T9	Session start 0, end 86400	duration is 86400 (one day)	
    counter+=1;
    bool t1_9 = test_T1_9();
    std::cout << "T1-9: " << (t1_9 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t1_9) ++failures;

    std::string pass_text = "All T-1 to T1-" +  std::to_string(counter) + "\t\tPASSED\n";
    std::cout << (failures == 0 ? pass_text : "Some tests \t\tFAILED\n");
    return failures == 0 ? 0 : 1;
}