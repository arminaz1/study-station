#include "core/session_log.hpp"
#include <type_traits>
/*T5-9	compile-time check: static_assert that SessionLog is neither copy-constructible nor copy-assignable,
 and that it is nothrow move-constructible and nothrow move-assignable 
    |	the file compiles. A copy, or a move that can throw, would stop the build, 
    which is the test (R5-7, R5-8)*/
bool test_T5_9() {
    bool check_0 = false;
    static_assert(!std::is_copy_constructible_v<SessionLog>, "SessionLog must not be copyable");
    static_assert(!std::is_copy_assignable_v<SessionLog>, "SessiongLog must not be copyable");
    static_assert(std::is_nothrow_move_constructible_v<SessionLog>, "SessionLog move must be noexcept");
    static_assert(std::is_nothrow_move_assignable_v<SessionLog>, "SessionLog move must be noexcept");
    check_0 = true;
    return check_0;
}