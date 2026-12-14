#include <iostream>
#include "core/presence.hpp"

bool test_T4_1();
bool test_T4_2();
bool test_T4_3();
bool test_T4_4();
bool test_T4_5();
bool test_T4_6();
bool test_T4_7();
// bool test_T4_8();
// bool test_T4_9();
// bool test_T4_10();
// bool test_T4_11();
// bool test_T4_12();
// bool test_T4_13();
// bool test_T4_15();
// bool test_T4_16();
// bool test_T4_17();  


int main() {
    int counter = 0;
    int failures = 0;
    




    /*







T4-8	new tracker, no reading	state Absent	normal
T4-9	(0, 500)	state Absent (debounce not finished)	normal
T4-10	(0, 500), (1999, 500)	state Absent	boundary
T4-11	(0, 500), (2000, 500)	state Present (exactly the debounce time)	boundary
T4-12	(0, 500), (1000, 2000), (1500, 500), (3400, 500)	state Absent (opposite evidence at 1000 reset the timer, new start 1500, 1900 ms is too short)	normal
T4-13	(0, 500), (2000, 500), (3000, 1500), (12999, 1500)	state Present (9999 ms is too short to leave)	boundary
T4-14	(0, 500), (2000, 500), (3000, 1500), (13000, 1500)	state Absent (exactly 10000 ms)	boundary
T4-15	(0, 500), (2000, 500), (3000, 1100), (20000, 1100)	state Present (dead band never starts a change)	normal
T4-16	(0, 500), (1000, -5), (2000, 500)	state Present (Unknown kept the timer: 2000 ms)	normal
T4-17	(0, -5), (5000, 9999)	state Absent (Unknown alone changes nothing)	normal
T4-18	(1000, 500), then (500, 500) rejected, then (3000, 500)	second call returns OutOfOrder; after the third reading state Present (timer still started at 1000)	boundary
T4-19	(1000, 500), (1000, 500)	both calls return Accepted (equal timestamp is accepted)	boundary
T4-20	all rows of this table under the sanitizer build	failures: 0, no sanitizer output	safety
    */
    /*     T4-1	classify 1000 mm, state Absent	| Present (enter limit is inclusive)	 */
    counter+=1;
    bool t4_1 = test_T4_1();
    std::cout << "T4-1: " << (t4_1 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t4_1) ++failures;
    
    /*T4-2	classify 1001 mm, state Absent |	Absent	boundary*/
    counter+=1;
    bool t4_2 = test_T4_2();
    std::cout << "T4-2: " << (t4_2 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t4_2) ++failures;

    /*T4-3	classify 1200 mm, state Present | 	Present (leave limit is inclusive)	*/
    counter+=1;
    bool t4_3 = test_T4_3();
    std::cout << "T4-3: " << (t4_3 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t4_3) ++failures;
   

    /*T4-4	classify 1201 mm, state Present	| Absent	boundary*/
    counter+=1;
    bool t4_4 = test_T4_4();
    std::cout << "T4-4: " << (t4_4 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t4_4) ++failures;

    /*T4-5	classify 1100 mm in state Absent, then 1100 mm in state Present |	Absent, then Present (dead band follows the state)*/
    counter+=1;
    bool t4_5 = test_T4_5();
    std::cout << "T4-5: " << (t4_5 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t4_5) ++failures;


    /*T4-6	classify -1 mm and 4001 mm, state Absent	| Unknown for botH*/
    counter+=1;
    bool t4_6 = test_T4_6();
    std::cout << "T4-6: " << (t4_6 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t4_6) ++failures;

    /*T4-7 T4-7	classify 0 mm in state Absent, then 4000 mm in state Present |	Present, then Absent (both limits of the range are valid)*/
    counter+=1;
    bool t4_7 = test_T4_7();
    std::cout << "T4-7: " << (t4_7 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    if (!t4_7) ++failures;

    // /*T4-8 actual equals planned*/
    // counter+=1;
    // bool t4_8 = test_T4_8();
    // std::cout << "T4-8: " << (t4_8 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    // if (!t4_8) ++failures;

    // /*T4-9 actual equals planned*/
    // counter+=1;
    // bool t4_9 = test_T4_9();
    // std::cout << "T4-9: " << (t4_9 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    // if (!t4_9) ++failures;

    // /*T4-10 actual planned = 0 */
    // counter+=1;
    // bool t4_10 = test_T4_10();
    // std::cout << "T4-10: " << (t4_10 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    // if (!t4_10) ++failures;

    // /*T4-11 actual more than 0 planned equal to 0*/
    // counter+=1;
    // bool t4_11 = test_T4_11();
    // std::cout << "T4-11: " << (t4_11 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    // if (!t4_11) ++failures;

    
    // /*T4-12 exactly on the YELLOW threshold*/
    // counter+=1;
    // bool t4_12 = test_T4_12();
    // std::cout << "T4-12: " << (t4_12 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    // if (!t4_12) ++failures;
    
    // /*T4-13 a session of an activity that is not in the plan*/
    // counter+=1;
    // bool t4_13 = test_T4_13();
    // std::cout << "T4-13: " << (t4_13 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    // if (!t4_13) ++failures;

    // /*T4-15 session 700000 to 710000 (entirely after the window)*/
    // counter+=2;
    // bool t4_15 = test_T4_15();
    // std::cout << "T4-15: " << (t4_15 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    // if (!t4_15) ++failures;

    
    // /*T4-16 week start 604800, session 0 to 3600 (entirely before the window)	actual 0*/
    // counter+=1;
    // bool t4_16 = test_T4_16();
    // std::cout << "T4-16: " << (t4_16 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    // if (!t4_16) ++failures;

    // /*T4-17 session 100 to 100 (length 0)*/
    // counter+=1;
    // bool t4_17 = test_T4_17();
    // std::cout << "T4-17: " << (t4_17 ? "\t\tPASS" : "\t\tFAIL") << "\n";
    // if (!t4_17) ++failures;

    std::string pass_text = "All T4-1 to T4-" +  std::to_string(counter) + "\t\tPASSED\n";
    std::cout << (failures == 0 ? pass_text : "Some tests \t\tFAILED\n");
    return failures == 0 ? 0 : 1;
}