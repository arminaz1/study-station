#include <deque>
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include "core/activity.hpp"
#include "core/session.hpp"
// #include "core/session_line.hpp"
// #include "platform/session_store.hpp"
#include "core/plan.hpp"

bool test_T3_1();
bool test_T3_2();
bool test_T3_3();
bool test_T3_4();
bool test_T3_5();
bool test_T3_6();
bool test_T3_7();
bool test_T3_8();
bool test_T3_9();
bool test_T3_10();
bool test_T3_11();
bool test_T3_12();
bool test_T3_13();
bool test_T3_15();
bool test_T3_16();
bool test_T3_17();  


int main() {
    int counter = 0;
    int failures = 0;

    /*| T3-1  | sessions 0 to 3600 and 7200 to 10800, ask "Reading" | actual 7200      */
    counter+=1;
    bool t3_1 = test_T3_1();
    std::cout << "T3-1: " << (t3_1 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_1) ++failures;
    
    /*| T3-2 | only a "Writing" session 0 to 3600, ask "Reading"| actual 0|*/
    counter+=1;
    bool t3_2 = test_T3_2();
    std::cout << "T3-2: " << (t3_2 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_2) ++failures;

    /*| T3-3  | "Reading" 0 to 3600 and "Writing" 0 to 1800, ask "Reading" | actual 3600 |*/
    counter+=1;
    bool t3_3 = test_T3_3();
    std::cout << "T3-3: " << (t3_3 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_3) ++failures;


    /*| T3-4  | session 604800 to 608400 (starts at the window end) | actual 0|*/
    counter+=1;
    bool t3_4 = test_T3_4();
    std::cout << "T3-4: " << (t3_4 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_4) ++failures;
    /*T3-5	session 0 to 3600 (starts at the window start)	actual 3600*/
    counter+=1;
    bool t3_5 = test_T3_5();
    std::cout << "T3-5: " << (t3_5 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_5) ++failures;


    /*T3-6	plan Reading 18000 and Writing 7200, sessions Reading 3600	rows in plan order: (Reading, 18000, 3600), (Writing, 7200, 0)*/
    counter+=1;
    bool t3_6 = test_T3_6();
    std::cout << "T3-6: " << (t3_6 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_6) ++failures;

    /*T3-7 empty plan*/
    counter+=1;
    bool t3_7 = test_T3_7();
    std::cout << "T3-7: " << (t3_7 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_7) ++failures;

    /*T3-8 actual equals planned*/
    counter+=1;
    bool t3_8 = test_T3_8();
    std::cout << "T3-8: " << (t3_8 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_8) ++failures;

    /*T3-9 actual equals planned*/
    counter+=1;
    bool t3_9 = test_T3_9();
    std::cout << "T3-9: " << (t3_9 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_9) ++failures;

    /*T3-10 actual planned = 0 */
    counter+=1;
    bool t3_10 = test_T3_10();
    std::cout << "T3-10: " << (t3_10 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_10) ++failures;

    /*T3-11 actual more than 0 planned equal to 0*/
    counter+=1;
    bool t3_11 = test_T3_11();
    std::cout << "T3-11: " << (t3_11 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_11) ++failures;

    
    /*T3-12 exactly on the YELLOW threshold*/
    counter+=1;
    bool t3_12 = test_T3_12();
    std::cout << "T3-12: " << (t3_12 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_12) ++failures;
    
    /*T3-13 a session of an activity that is not in the plan*/
    counter+=1;
    bool t3_13 = test_T3_13();
    std::cout << "T3-13: " << (t3_13 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_13) ++failures;

    /*T3-15 session 700000 to 710000 (entirely after the window)*/
    counter+=2;
    bool t3_15 = test_T3_15();
    std::cout << "T3-15: " << (t3_15 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_15) ++failures;

    
    /*T3-16 week start 604800, session 0 to 3600 (entirely before the window)	actual 0*/
    counter+=1;
    bool t3_16 = test_T3_16();
    std::cout << "T3-16: " << (t3_16 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_16) ++failures;

    /*T3-17 session 100 to 100 (length 0)*/
    counter+=1;
    bool t3_17 = test_T3_17();
    std::cout << "T3-17: " << (t3_17 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t3_17) ++failures;

    std::string pass_text = "All T3-1 to T3-" +  std::to_string(counter) + "\t\tPASSED\n";
    std::cout << (failures == 0 ? pass_text : "Some tests \t\tFAILED\n");
    return failures == 0 ? 0 : 1;
}