## v0.3: Weekly plan vs actual, totals, study status

**What it does**
- Compares a weekly plan (seconds planned per activity) with the actual time from the sessions of one week, and shows one table: activity, planned, actual, a total line, an unplanned line.
- Gives one study status: Green (actual is at least 80% of planned), Yellow (at least 50%), Red (below 50%), or NoPlan (nothing planned).
- main() asks for the plan entries at start, validates them, builds the report and prints the table and the status.

**Design decisions**
- A session belongs entirely to the week in which it starts. The week is the window from the week start up to, but not including, week start + 604800 seconds. Sessions are never split.
- One status rule: total actual time on planned activities against total planned time. Unplanned time is shown on its own line and does not change the status.
- The thresholds are named integer constants, and the comparison is done in integers (actual * 100 against planned * percent), so no floating-point rounding. Exactly 80% is Green and exactly 50% is Yellow.
- A total planned time of 0 gives NoPlan, so the status function never divides by zero.
- A planned activity with no sessions still gets a row, with actual 0.
- The plan logic is in src/core and takes values and returns values. All console input and output is in main().
- The core trusts the plan. main() rejects empty or invalid names, negative planned time and duplicate names.

**What it does not do yet**
- The plan is not saved. It is typed in at every start.
- No menu: the plan entries and the sessions are entered in a fixed order.
- No presence detection, no hardware.

**Known limits**
- The status compares against the full-week plan, so early in the week it is Red until enough time is done.
- The thresholds are fixed constants.
- A session that crosses a week boundary counts in the week where it starts.
- Times above 10^12 seconds and more than 10 000 sessions are not supported and not checked.
- The exactly-80% boundary has no test of its own.

**What I learned**
- Splitting data (plan entries, report rows, totals) into small structs, and keeping the functions free of printing.
- Integer arithmetic for percentages, and why the order of the operations matters for overflow.
- A switch over an enum without default, so the compiler warns about a missing case.
- Formatting a console table with setw, left and right.
- Reviewing my own code: debug prints, dead code, calling the same function twice.

## v0.2: CSV save/load, power-loss-safe save, unfinished-session record

**What it does**
- Loads `sessions.csv` at startup. A missing or empty file gives an empty list, not an error.
- One session is one line: `name,start,end`. Every loaded line goes through `Activity::create` and `Session::create`, so the v0.1 rules apply to files too.
- Saves all sessions by writing `sessions.csv.tmp` first and renaming it over `sessions.csv`, so the file is never half written.
- Writes `active_session.csv` (`name,start`) when a session starts and removes it after a successful save. At startup, an existing record is reported and discarded.
- A last line without a newline is ignored and reported. A bad line in the middle stops the load and reports its line number and text.
- main() reads name, start and end from the console. Sessions with the same activity name share one Activity.
- Errors go to `std::cerr`, and the program exits with code 1.
- `tests/test_v02` has 20 checks (T2-1 to T2-20). All pass under the sanitizer build.

**Design decisions**
- A file cannot hold a pointer, so each line stores the activity name. Activities live in a `std::deque` (element addresses stay stable when it grows), Sessions live in a `std::vector`, and main() owns both. The deque is declared first, so it is destroyed last.
- Sessions with the same name share one Activity: find it by name, or add it. If the new Session is rejected, the Activity that was just added is removed again.
- Names may not contain a comma, CR or LF. The rule lives in `Activity::create`, in core. Spaces are allowed.
- Load and save return status values (`LoadResult`, `SaveStatus`, `ActiveSessionStatus`) instead of a bare bool, so main() can tell the failures apart. main() uses a `switch` without `default`, so the compiler warns about a missing case.
- A bad line in the middle stops the load with an error. It is never accepted silently.
- Rename errors are returned through `std::error_code`, not exceptions.
- All file code is in `src/platform`. The line-to-session conversion in core only takes and returns plain strings.
- File paths are passed as parameters, not global variables.
- An unfinished session is discarded at startup, because its end time is unknown.
- Numbers are read strictly with `std::from_chars`. `12abc` is now rejected, which was a known limit in v0.1.

**What it does not do yet**
- No weekly plan or study status (v0.3).
- No presence detection, no hardware.
- No test framework yet (Catch2 arrives in v0.9) and no fixed-capacity storage (v0.8).
- No quoting for commas in names.

**Known limits**
- Flush and rename do not guarantee that the data reached the disk after a real power cut. The flash version in v1.4 deals with this.
- A last line without a newline is dropped even if its text looks complete.
- Names are not trimmed, and they are case-sensitive: "Reading" and "reading" are different Activities.
- A bad line is reported but not repaired or kept.
- A failed save can leave `sessions.csv.tmp` behind.

**What I learned**
- Reading and writing files with `std::ifstream` and `std::ofstream`, and how the end-of-file flag shows a cut-off last line.
- The temp-file-then-rename pattern, and `std::filesystem::rename` with `std::error_code`.
- Status enums with `enum class`, and `switch` without `default`.
- `std::deque` versus `std::vector`: which one keeps element addresses stable.
- Validating input before writing it, and reusing one rule instead of copying it.
- Writing round-trip tests, and using a helper that writes test files.
- GDB basics: `break`, `run`, `print`, `bt`, `finish`, `info locals`, and why uninitialized values look random.


## v0.1: Activity and Session, console only

**What it does**
- Creates an Activity with a non-empty name.
- Creates a Session for an Activity from a start time to an end time, in whole seconds, and reports its duration.
- main() reads the activity name, start and end from the console, prints the activity name and duration, and exits with code 1 on any invalid input.
- Invalid input is rejected: empty name, negative start, end before start, and a start or end that is not a number.

**Design decisions**
- Objects are built through a static create() function that returns std::optional, not through the constructor, because a constructor cannot report failure. The constructors are private.
- A Session keeps a non-owning pointer to its Activity. The Activity must outlive every Session that points to it, and Session never deletes it.
- Times are long long. A negative value can be detected and rejected, which an unsigned type would hide.
- Core classes do no printing. All console input and output is in main().

**What it does not do yet**
- No saving or loading (v0.2).
- No weekly plan or study status (v0.3).
- No presence detection, no hardware.

**Known limits**
- Names are not trimmed: "Reading " keeps its trailing space.
- Input such as 12abc is read as 12, and the rest of the line is ignored.

**What I learned**
- Pointers and references: when each is needed, how const protects data, and the lifetime rule for pointers.
- create() with std::optional instead of constructors for error handling.
- Testing with assert and a non-fatal check, and proving a test can fail.
- Keeping core logic separate from console code