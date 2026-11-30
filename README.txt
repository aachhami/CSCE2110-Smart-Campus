Smart Campus Navigation and Facility Analytics System
CSCE 2110 — Milestone 2

PURPOSE
This C++ console program loads campus data, searches facilities, explores
building connections, and maintains a department hierarchy in memory.
Reports summarize facility categories, graph connectivity, and departments.

BUILD AND RUN
Run these commands from the project root in Linux, WSL, or UNT CELL:

    g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp -o campus
    ./campus

An optional argument selects the directory containing all four input files:

    ./campus testdata/validation

The default directory is data. Files load in this order:
buildings.txt, connections.txt, facilities.txt, departments.txt.

To test missing-file handling:
    ./campus testdata/missing

That directory is deliberately absent. Missing files are reported, and the
program continues with empty structures.

MENU
1. View all facilities
2. Search facility by ID
3. Search facility by name
4. Search facility by category
5. View campus graph
6. Display graph counts and degrees
7. Find reachable buildings (BFS)
8. Find shortest path (BFS)
9. Add department
10. Search department
11. Display department hierarchy
12. Preorder traversal
13. Postorder traversal
14. Level-order traversal
15. Department statistics
16. Facility category report
17. Graph connectivity report
18. Exit

Option 0 also exits. Names support spaces. Searches ignore case and outer
whitespace. Facility name and category searches require a complete match.
Departments added through the menu exist only until the program exits.

PROJECT LAYOUT
src/main.cpp         Startup, file loading, and menu coordination.
include/Input.h           Text normalization, parsing, warnings, and load summaries.
include/Facilities.h      Facility records, searches, and category report.
include/HashTable.h       Custom facility ID hash index and collision diagnostic.
include/CampusGraph.h     Undirected graph, BFS, shortest paths, and graph report.
include/DepartmentTree.h  General tree, searches, traversals, and statistics.
data/                Default input files.
testdata/            Separate validation inputs.
design_document.txt  Data structures, algorithms, and design choices.
test_results.txt     Test inputs, expected results, actual results, and status.
CONTRIBUTIONS.txt    Member contributions and reflections.

DESIGN OVERVIEW
Hash formula: Start with h = 0. For each character c in the trimmed,
uppercase facility ID, compute h = (31 * h + c) % 17.
The table uses 17 buckets with separate chaining.
Facility IDs use a custom string hash with separate chaining. Accepted
records remain in file order. The graph uses dynamic adjacency lists and
BFS with a queue. The department tree supports any number of children and
preserves child insertion order.

LIVE DEMONSTRATION
- Option 2: search f004, 004, and F999 to show found, invalid, and absent IDs.
- Option 3: search room 101 to show multiple name matches.
- Option 4: search classroom.
- Option 8: find a path from Library to Engineering Building.
- Option 8: try Library to Observatory to show an unreachable destination.
- Options 11–15: show the hierarchy, traversals, and department statistics.
- Options 16–17: show facility categories and graph connectivity.
- Option 9: add Design under University; option 10 searches for Design.
- Enter text or a blank line at the menu to demonstrate input recovery.
- Run with testdata/validation to demonstrate rejections and a hash collision.
- Run with testdata/missing to demonstrate empty structures and root creation.

TESTING
See test_results.txt for recorded results.
The final source layout at commit 566970e compiled and passed the CELL
checks recorded in test 32. Earlier functional and clean Valgrind results
at commit 9172bb8 are recorded in tests 23–24.