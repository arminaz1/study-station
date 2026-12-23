set -e
F="-std=c++20 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined -Isrc"
C=src/core

clang++ $F tests/test_v01/test_v01.cpp $C/activity.cpp $C/session.cpp -o test_v01
./test_v01.exe

clang++ $F tests/test_v02/*.cpp $C/activity.cpp $C/session.cpp $C/session_line.cpp $C/session_log.cpp src/platform/session_store.cpp -o test_v02
./test_v02.exe

clang++ $F tests/test_v03/*.cpp $C/activity.cpp $C/session.cpp $C/plan.cpp -o test_v03
./test_v03.exe

clang++ $F tests/test_v04/*.cpp $C/presence.cpp -o test_v04
./test_v04.exe

clang++ $F tests/test_v05/*.cpp $C/activity.cpp $C/session.cpp $C/session_log.cpp -o test_v05
./test_v05.exe

clang++ $F src/main.cpp $C/activity.cpp $C/session.cpp $C/session_line.cpp $C/session_log.cpp $C/plan.cpp src/platform/session_store.cpp -o study_app
echo "main builds"

if grep -rnE "\bnew\b|\bdelete\b|malloc|free\(" src/ | grep -v "= delete"; then
    echo "A5-3 FAILED: new/delete/malloc/free found above"
    exit 1
fi
echo "A5-3 OK"

echo "ALL SUITES OK"