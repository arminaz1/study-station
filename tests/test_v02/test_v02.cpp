#include <string>
#include "core/session_line.hpp"
#include "platform/session_store.hpp"
#include "core/session_log.hpp"
#include <iostream>
#include "core/presence.hpp"

bool test_T2_1();
bool test_T2_2();
bool test_T2_3();
bool test_T2_4();
bool test_T2_5();
bool test_T2_6();
bool test_T2_7();
bool test_T2_8();
bool test_T2_9();
bool test_T2_10();
bool test_T2_11();
bool test_T2_12();
bool test_T2_13();
bool test_T2_14();
bool test_T2_15();
bool test_T2_16();
bool test_T2_17();  
bool test_T2_18();
bool test_T2_19();
bool test_T2_20();


int main() {
    int counter = 0;
    int failures = 0;
    
    counter+=1;
    bool t2_1 = test_T2_1();
    std::cout << "T2-1: " << (t2_1 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_1) ++failures;
    
    counter+=1;
    bool t2_2 = test_T2_2();
    std::cout << "T2-2: " << (t2_2 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_2) ++failures;

    counter+=1;
    bool t2_3 = test_T2_3();
    std::cout << "T2-3: " << (t2_3 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_3) ++failures;   

    counter+=1;
    bool t2_4 = test_T2_4();
    std::cout << "T2-4: " << (t2_4 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_4) ++failures;

    counter+=1;
    bool t2_5 = test_T2_5();
    std::cout << "T2-5: " << (t2_5 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_5) ++failures;

    counter+=1;
    bool t2_6 = test_T2_6();
    std::cout << "T2-6: " << (t2_6 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_6) ++failures;

    counter+=1;
    bool t2_7 = test_T2_7();
    std::cout << "T2-7: " << (t2_7 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_7) ++failures;

    counter+=1;
    bool t2_8 = test_T2_8();
    std::cout << "T2-8: " << (t2_8 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_8) ++failures;

    counter+=1;
    bool t2_9 = test_T2_9();
    std::cout << "T2-9: " << (t2_9 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_9) ++failures;

    counter+=1;
    bool t2_10 = test_T2_10();
    std::cout << "T2-10: " << (t2_10 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_10) ++failures;

    counter+=1;
    bool t2_11 = test_T2_11();
    std::cout << "T2-11: " << (t2_11 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_11) ++failures;
 
    counter+=1;
    bool t2_12 = test_T2_12();
    std::cout << "T2-12: " << (t2_12 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_12) ++failures;
    
    counter+=1;
    bool t2_13 = test_T2_13();
    std::cout << "T2-13: " << (t2_13 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_13) ++failures;

    counter+=1;
    bool t2_14 = test_T2_14();
    std::cout << "T2-14: " << (t2_14 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_14) ++failures;

    counter+=1;
    bool t2_15 = test_T2_15();
    std::cout << "T2-15: " << (t2_15 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_15) ++failures;

    counter+=1;
    bool t2_16 = test_T2_16();
    std::cout << "T2-16: " << (t2_16 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_16) ++failures;

    counter+=1;
    bool t2_17 = test_T2_17();
    std::cout << "T2-17: " << (t2_17 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_17) ++failures;

    counter+=1;
    bool t2_18 = test_T2_18();
    std::cout << "T2-18: " << (t2_18 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_18) ++failures;

    counter+=1;
    bool t2_19 = test_T2_19();
    std::cout << "T2-19: " << (t2_19 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_19) ++failures;
    
    counter+=1;
    bool t2_20 = test_T2_20();
    std::cout << "T2-20: " << (t2_20 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t2_20) ++failures;

    std::string pass_text = "All T2-1 to T2-" +  std::to_string(counter) + "\t\tPASSED\n";
    std::cout << (failures == 0 ? pass_text : "Some tests \t\tFAILED\n");
    return failures == 0 ? 0 : 1;
}