# AquaFarm: Smart Bore Water Checking and Irrigation Scheduler

AquaFarm is a C++ project that manages underground bore (tube-well) water for irrigation. It checks the salt level of every bore, decides which farm should get water first, builds a Warabandi (fixed rotation) timetable, and can undo mistakes.

It was built for the course **CS-250: Data Structures and Algorithms** (NUST Balochistan Campus). The project has two parts that share the same data structure code:

- **Console program** (C++): a menu-driven version.
- **Qt dashboard** (C++ and Qt): a graphical version with charts, tables and an Algorithm Lab.

## Screenshots

| Dashboard | Farms |
|---|---|
| ![Dashboard](docs/screenshots/dashboard.png) | ![Farms](docs/screenshots/farms.png) |

| Warabandi timetable | Water distribution |
|---|---|
| ![Warabandi](docs/screenshots/warabandi.png) | ![Water distribution](docs/screenshots/water-distribution.png) |

## Features

- **Bores:** add, search, delete and recharge bores. Water is classified as Drinkable, Irrigation Only or Not Usable from its salt level (TDS).
- **Farms:** register farms with crop, acres, soil moisture and their own bore.
- **Warabandi timetable:** every farm gets a fixed time slot (1 acre = 20 minutes). After the last farm, the turn goes back to the first.
- **Priority and alerts:** the driest and most delicate crop is served first. Salt and drought alerts are shown.
- **Water mixing:** if a farm's own bore is too salty, it is mixed with the freshest bore. The mixing ratio is calculated.
- **Bore health:** a bore below 20% water becomes Inactive and leaves the distribution queue.
- **Undo and history:** the last allocation can be cancelled and the water returns to the bores.

## Data structures and algorithms

| Concept | Used for | Files |
|---|---|---|
| Binary Search Tree | Store and search bores by ID | `BoreTree.*` |
| Circular linked list | Farms and Warabandi rotation | `FarmList.*` |
| Max-Heap (priority queue) | Most urgent farm first | `FarmHeap.*` |
| Queue | Bores take turns (FIFO) | `BoreQueue.*` |
| Stack | Undo and allocation history | `UndoStack.*` |
| Insertion sort, Selection sort | Order bores by salt level and by water left | `Sorting.*` |

## Project structure

```
AquaFarm/
├── Bore.h / Bore.cpp            Bore data, water quality, mixing formula
├── BoreTree.h / BoreTree.cpp    Binary Search Tree of bores
├── Farm.h / Farm.cpp            Farm and crop data, priority score, time text
├── FarmList.h / FarmList.cpp    Circular linked list (Warabandi)
├── FarmHeap.h / FarmHeap.cpp    Max-Heap priority queue
├── BoreQueue.h / BoreQueue.cpp  Queue of active bores
├── UndoStack.h / UndoStack.cpp  Stack for undo
├── Sorting.h / Sorting.cpp      Insertion sort and selection sort
├── console/main_console.cpp     Console program (menu)
├── gui/                         Qt dashboard
├── docs/screenshots/            Screenshots used in this README
└── CMakeLists.txt               Build file
```

The eight core modules in the main folder have no Qt code. Both the console program and the Qt dashboard use them.

## How to build and run

### Console program (needs only a C++17 compiler)

```
g++ -std=c++17 -I. Bore.cpp BoreQueue.cpp BoreTree.cpp Farm.cpp FarmHeap.cpp FarmList.cpp Sorting.cpp UndoStack.cpp console/main_console.cpp -o aquafarm_console
./aquafarm_console
```

In Visual Studio, create an empty C++ project, add the eight core `.cpp` and `.h` files, and add `console/main_console.cpp` as the main file.

### Qt dashboard (needs Qt 6 or Qt 5.15 and CMake)

```
cmake -S . -B build
cmake --build build --config Release
```

You can also open `CMakeLists.txt` in Qt Creator, choose a kit and press Run. On Windows, the Qt runtime files are copied next to the program automatically after the build.

Press **Load sample data** on the dashboard to see the system with 5 bores and 5 farms.

## Assumed values

The values below were chosen by the project team for this academic project. They are not official standards. Real field data and official guidelines should be used before any real use.

| Item | Value used in AquaFarm |
|---|---|
| Water quality (TDS) | Below 500: Drinkable. 500 to 1500: Irrigation Only. Above 1500: Not Usable |
| Crop salt limit (max TDS) | Wheat 1400, Cotton 1500, Vegetables 800, Orchard 1000 |
| Days a crop can wait without water | Wheat 7, Cotton 10, Vegetables 2, Orchard 3 |
| Water needed | 500 liters per acre |
| Warabandi time | 1 acre = 20 minutes, day starts at 8:00 AM |
| Bore danger level | Below 20% water: bore becomes Inactive |
| Soil moisture after watering | 90% |
| Priority score | (100 - soil moisture) + 100 / days the crop can wait |
| Urgency | 100 or more: CRITICAL, 60 to 99: HIGH, below 60: NORMAL |
| System limits | 100 bores and 100 farms |

## Team

| Name | Role |
|---|---|
| Hira | Ideas, C++ code, design and testing |
| Alvina Shah | C++ code , design and Qt dashboard |

## Course

CS-250 Data Structures and Algorithms, Department of Computer Science (AI). Instructor: Mr. Ubaid Ullah. Lab instructor: Mr. Safder Ali.
