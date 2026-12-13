# ParkVerse — console edition
GIKI CS-214, C++17. No Qt or Python required.

## Windows (MinGW g++)
Open a terminal in this folder:
```
g++ -std=c++17 -Iinclude src/main.cpp -o ParkVerse.exe
.\ParkVerse.exe
```
Alternatively use CMake: `cmake -S . -B build`, `cmake --build build`, `ctest --test-dir build -C Debug`.
Admin demo password: admin123. Sample visitor IDs 1–30, password 1234. Educational local authentication only; passwords are stored as text. Do not use real passwords.
The first run seeds sample data. Changes save to park-data-v2.txt in the working directory. Delete that file to reset the demo. Queue entries are associated with individual rides; processing selects the requested ride. Navigation uses a generated walking network. Undo is limited to registration. Revenue from current visitors excludes deleted visitors; per-ride revenue is an estimate at current price.

Files: include/DSA.h (manual structures), include/Park.h (business logic and persistence), src/main.cpp (menus), tests/test.cpp (checks), docs/ (report and viva). Both students should make genuine contributions. Windows execution is not verified; Linux build and tests are recorded.

Only iostream, string and fstream are used. The new save format is not compatible with earlier versions.

## Course-style revision
TreeNode uses left/right pointers; list nodes use next/prev. Conditional expressions were replaced with if/else, and node counters use ordinary static definitions. Private copy declarations prevent accidental shallow copying; each executable has one translation unit. The original university guidelines and template are included. Existing report still needs exact coding matrix, degree details and actual screenshots. The separate submitted proposal was not available for verification.
