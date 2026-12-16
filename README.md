# Emergency Traffic Simulator (Data Structures Project)

C++ + SFML 2.x. All data structures are written by us. No STL containers
(no vector, map, queue, list...). Only `std::string` and file streams are used.

## How to run

Always run the program from the project folder (it reads `data/` and `assets/`).

**Linux / Mac (g++):**

    make
    ./TrafficSimulator

or without make:

    g++ -std=c++11 src/*.cpp -o TrafficSimulator -lsfml-graphics -lsfml-window -lsfml-system

**CMake (CLion / VS Code / Visual Studio):** open the folder, build the target
`TrafficSimulator`, and set the working directory to the project folder.

**Visual Studio (without CMake):** create an empty C++ project, add all files
from `src/`, link SFML (graphics, window, system), and set
Debug > Working Directory to the project folder.

Needs SFML 2.5 or 2.6. If your SFML is 3.x, only App.cpp, Button.cpp,
TextBox.cpp and MapView.cpp need small changes (event syntax, sf::Text
constructor). The logic files do not use SFML at all.

## How to use it (all with the mouse)

1. Set time of day with - / +, tap Weather and Event, then press **Update Traffic**.
2. Click a place on the map (first click fills From, second fills To),
   or type the names. Press **Find Route** (or Enter).
3. Click a road on the map, then **Block / Open Selected Road**.
4. Fill From / To, press Ambulance / Fire / Police to add a request,
   then **Dispatch Next Request** to send the oldest one.
5. The right panel shows waiting requests and the 5 most congested roads.
6. Everything is saved automatically and loaded again next run.

## Folder layout

    src/        all code
    data/       roads.txt, decision_tree.txt, traffic_log.txt,
                emergency_queue.txt, dispatch_history.txt
    assets/     font.ttf
    tests/      test_logic.cpp (console test, no SFML needed)
    screenshots/ demo pictures

## Code layout (one job per file)

| Files | Job |
| --- | --- |
| HashTable | place name -> node number lookup (chaining) |
| Graph | intersections, roads, Dijkstra |
| DecisionTree | yes/no tree, loaded from file, predicts congestion |
| AVLTree | traffic records, most congested first |
| Queue | emergency requests, first come first served |
| FileManager | reads and writes all text files |
| Simulator | the "brain": connects all structures. No SFML inside |
| MapView, Button, TextBox, App | SFML drawing and mouse/keyboard |
| TextUtils | small helpers (clean names, format time) |

Rule used everywhere: the logic never draws, the drawing never decides.

## Data structures

| Structure | Used for | Complexity |
| --- | --- | --- |
| Graph (adjacency lists of road ids) | map, blocked roads, route | Dijkstra O(V^2) |
| Hash table (31 buckets, chaining) | place name -> node | average O(1) |
| AVL tree (key = score, then road id) | congestion report | insert O(log n), top-N O(log n + N) |
| Binary decision tree (recursive) | congestion prediction | O(h), h = 4 |
| Queue (linked list) | emergency requests | enqueue / dequeue O(1) |

## Rules used in the simulation

- Rush hour = 07:00-09:59 and 16:00-18:59.
- Travel time = base time x factor (Free x1, Busy x1.5, Jammed x2.5).
- Congestion score = extra minutes lost x 10 (base x (factor - 1) x 10).
  This gives different scores to different roads, so the AVL ranking is useful.
- The tree asks: rush hour? raining? event near this road? main road?

## What we improved over the proposal

1. Roads have a type (main / side) and an "near event" flag. Without this the
   tree gives the same answer for every road and nothing interesting happens.
   Main roads are faster when empty but suffer more in rush hour and rain,
   so the route really changes (this is the example run in the proposal).
2. AVL tree is rebuilt on every update, so each road appears once and the
   report is never full of old duplicates. The log file keeps the latest record.
3. Place names ignore capital letters and extra spaces ("city  hospital" works).
4. If the route is blocked, a dispatch does not delete the request. It stays
   in the queue and a message is shown.
5. Settings (time, weather, event) are saved too, so the screen matches the
   colours after restart.
6. Every file loader checks its input (counts, names, numbers, words) and shows
   a message instead of crashing. Missing queue/log files are treated as empty.
7. Roads show their current travel time on the map, so the total is easy to check.

## Demo (see screenshots/)

1. 12:00, clear weather -> Sector A to City Hospital goes through the main
   roads and the Bridge: 13.0 min.
2. Block Bridge - City Hospital, press Find Route -> new route through Park: 15.0 min.
3. 08:00, rain -> main roads turn red (x2.5), side roads yellow (x1.5):
   the route moves to the side roads: 24.0 min.
4. Add Ambulance, Fire requests -> they wait in the list; Dispatch sends the oldest first.
5. Empty or unknown names show a red message and nothing crashes.
