# Laboratory work 11 — Functional Programming in C++

Course: TPP · Student: Дучінський Владислав Станіславович · Group: FIT-3-17

This is a standalone C++23 / CMake project for Microsoft Visual Studio.
No vcpkg, SFML, Qt or additional libraries are needed.

## Executable targets

- `Lab11_Vlad_Main`: obligatory parts 1–4, comparison of STL and ranges.
- `Lab11_Vlad_Errors`: obligatory part 5, all four errors analyzed and fixed.
- `Lab11_Vlad_Tests`: automated tests of parts 1–4.
- `Lab11_Vlad_Bonus`: optional part 6 (аналіз результативності гравців). Instructor approval required.

`docs/original_errors` contains four original reproductions. Samples 3 and 4
are deliberately non-buildable and deliberately excluded from CMake;
use them to capture compiler diagnostics if the report requires them.

The following documents give detailed Ukrainian instructions:
- `docs/RUN_UA.md`
- `docs/REPORT_NOTES_UA.md`

CMake presets: `default` (Ninja), language level: C++23.
Build: `cmake --preset default` followed by `cmake --build --preset default`.
CTest: `ctest --test-dir out/build/default --output-on-failure`.

The calculation functions do not print or mutate input collections. Output is in main().
