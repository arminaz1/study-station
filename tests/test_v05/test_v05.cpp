#include <iostream>
#include "core/session_log.hpp"

bool test_T5_1();
bool test_T5_2();
bool test_T5_3();
bool test_T5_4();
bool test_T5_5();
bool test_T5_6();
bool test_T5_7();
bool test_T5_8();
bool test_T5_9();
bool test_T5_11();



int main() {
    int counter = 0;
    int failures = 0;
    
    /*     T5-1 new log; find_or_create("Reading") | non-null pointer, name "Reading", activity count 1	 */
    counter+=1;
    bool t5_1 = test_T5_1();
    std::cout << "T5-1: " << (t5_1 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t5_1) ++failures;
    
    /*T5-2	new log; find_or_create("Reading") twice | both calls return the same pointer, activity count 1 */
    counter+=1;
    bool t5_2 = test_T5_2();
    std::cout << "T5-2: " << (t5_2 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t5_2) ++failures;

    /*T5-3 new log; find_or_create("")	| nullptr, activity count 0 */
    counter+=1;
    bool t5_3 = test_T5_3();
    std::cout << "T5-3: " << (t5_3 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t5_3) ++failures;
   

    /*T5-4	new log; keep the pointer p of "Reading"; then find_or_create 1000 other names	| p still points to an activity named "Reading" (address is stable) */
    counter+=1;
    bool t5_4 = test_T5_4();
    std::cout << "T5-4: " << (t5_4 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t5_4) ++failures;

    /*T5-5	new log; add_session("Reading", 0, 3600) |	returns true, session count 1, its duration is 3600*/
    counter+=1;
    bool t5_5 = test_T5_5();
    std::cout << "T5-5: " << (t5_5 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t5_5) ++failures;


    /*T5-6	new log; add_session("Reading", 0, 3600); then add_session("Writing", 3600, 0) | second call returns false, activity count 1 (Writing removed again), session count 1*/
    counter+=1;
    bool t5_6 = test_T5_6();
    std::cout << "T5-6: " << (t5_6 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t5_6) ++failures;

    /*T5-7 log A with one session of "Reading"; B = SessionLog(std::move(A)) (move construction) |	B has 1 session named "Reading" through its pointer; A has 0 activities and 0 sessions; then A.add_session("Writing", 0, 3600) returns true and A has 1 activity and 1 session (the moved-from log is reusable)*/
    counter+=1;
    bool t5_7 = test_T5_7();
    std::cout << "T5-7: " << (t5_7 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t5_7) ++failures;

    /*T5-8 log C holds one session of "Writing"; log A holds one session of "Reading"; C = std::move(A) |	C has activity count 1 and session count 1, named "Reading" (the old "Writing" is released); A is empty*/
    counter+=1;
    bool t5_8 = test_T5_8();
    std::cout << "T5-8: " << (t5_8 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t5_8) ++failures;

    /*T5-9	compile-time check: static_assert that SessionLog is neither copy-constructible nor copy-assignable,
        and that it is nothrow move-constructible and nothrow move-assignable 
        |  	the file compiles. A copy, or a move that can throw, would stop the build, 
            which is the test (R5-7, R5-8)*/
    counter+=1;
    bool t5_9 = test_T5_9();
    std::cout << "T5-9: " << (t5_9 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t5_9) ++failures;



    /*T5-11	log with one session of "Reading"; move-assign 
        it to itself through a reference (SessionLog& same = log; log = std::move(same);) C has 
            | activity count 1 and session count 1, named "Reading" (the old "Writing" is released); A is empty*/
    counter+=2;
    bool t5_11 = test_T5_11();
    std::cout << "T5-11: " << (t5_11 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t5_11) ++failures;


    std::string pass_text = "All T5-1 to T5-" +  std::to_string(counter) + "\t\tPASSED\n";
    std::cout << (failures == 0 ? pass_text : "Some tests \t\tFAILED\n");
    return failures == 0 ? 0 : 1;
}