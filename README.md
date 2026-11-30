<a id="top"></a>

<div align="center">

# 🤖 Warehouse Robot System

### Intelligent Warehouse Robot & Automated Order Fulfillment

**Plan routes. Reserve inventory. Assign robots. Deliver orders.**

A console-based C++ semester project that brings warehouse operations together through manually implemented data structures and deterministic algorithms.

<p>
  <img src="https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&amp;logo=cplusplus&amp;logoColor=white" alt="Language: C++20" />
  <img src="https://img.shields.io/badge/IDE-Visual%20Studio-7B4BB7?style=for-the-badge" alt="IDE: Visual Studio" />
  <img src="https://img.shields.io/badge/Interface-Console-16324F?style=for-the-badge&amp;logo=gnometerminal&amp;logoColor=white" alt="Interface: Console" />
</p>
<p>
  <img src="https://img.shields.io/badge/Modules-8-14866D?style=flat-square" alt="Eight functional modules" />
  <img src="https://img.shields.io/badge/Team-3%20Members-2188FF?style=flat-square" alt="Three team members" />
  <img src="https://img.shields.io/badge/Core%20Structures-Manually%20Implemented-E5A33D?style=flat-square" alt="Manually implemented core data structures" />
  <img src="https://img.shields.io/badge/Course-CL2001-52677E?style=flat-square" alt="Course: CL2001 Data Structures" />
  <img src="https://img.shields.io/badge/Section-BCS--3B-52677E?style=flat-square" alt="Section: BCS-3B" />
</p>

[Overview](#overview) · [Demo](#demo) · [Features](#features) · [Getting Started](#getting-started) · [Architecture](#architecture) · [Team](#team) · [Documentation](#documentation)

---

<img src="docs/assets/warehouse-demo.gif" width="1000" alt="Animated console walkthrough: display the fleet, preview order O101, confirm its assignment, execute its trip, and verify completion." />

<sub>Animated walkthrough rendered from actual program output using the included sample data.</sub>

</div>

## Overview

This project models an automated warehouse where robots collect products from storage racks and deliver them to packing stations. It addresses route selection, inventory reservations, order processing, robot capacity, battery consumption, blocked pathways, charging queues, and reversible administrative changes.

The application implements the eight modules defined in the **CL2001 Data Structures, Fall 2026** [semester project specification](docs/CL2001-DS-Fall-26-Project.pdf). Operations run sequentially through a menu-driven console interface.

<table>
<tr>
<td width="33%" valign="top">
<h3>🗺️ Route intelligently</h3>
<p>Use an adjacency-list graph, BFS, and Dijkstra to navigate the warehouse while ignoring blocked pathways.</p>
</td>
<td width="33%" valign="top">
<h3>📦 Protect inventory</h3>
<p>Index products in an AVL tree and track rack-level stock, reservations, shortages, and deliveries.</p>
</td>
<td width="33%" valign="top">
<h3>⚡ Coordinate the fleet</h3>
<p>Select eligible robots, split loads into trips, estimate battery use, and manage limited charging slots.</p>
</td>
</tr>
</table>

### Project scope

| Included | Application boundary |
|---|---|
| Warehouse layout, inventory, orders, robots, planning, execution, charging, and undo | A local, sequential console simulation |
| Initial records loaded from eight text files | Runtime changes remain in memory; there is no save-back feature |
| Deterministic rules for rack allocation and robot selection | Picking uses a documented heuristic, not a globally optimal routing solver |
| Custom structures, manual allocation, and object-oriented robot types | No database, web interface, physical robot control, or concurrent execution |

## Demo

Starting with an unchanged sample dataset:

1. Choose **4 → 1** to display the fleet, then **0** to return.
2. Choose **5 → 1** to preview the oldest feasible order.
3. Enter **`yes`** to reserve inventory and assign the displayed robot; return with **0**.
4. Choose **6**, then enter **`1 O101`** to inspect the assigned plan.
5. Enter **`2 O101`** to execute its next trip.
6. Return and choose **3**, then enter **`3 O101`** to inspect the delivered order.

<details>
<summary><strong>View sample plan and delivery output</strong></summary>

```text
Order: O101 | Robot: RB01
Trip 1 (pending) | Start: L01
  Visit RK01 at L02: collect P101 x 5
L01 -> L02  (distance 3)
  Deliver to PACKING L01
L02 -> L01  (distance 3)
  Distance: 6 | Weight: 2.5 kg | Battery: 1.3%
Total: 1 trips, 6 distance units, 1.3% battery (+10% reserve).

Execution> 2 O101
OK. Trip delivered. Order Completed; robot released.

Orders> 3 O101
O101 | CU01 | Completed
  P101 | required 5 | delivered 5
```

A repeated attempt to execute the completed order is rejected. The robot returns to Available with its updated battery level.

</details>

## Features

| Module | Functionality | Main implementation files |
|---|---|---|
| **1 · Warehouse Layout** | Load, display, add, and search locations; add, remove, block, and reopen pathways; BFS connectivity; shortest routes with distance and location sequence | `Graph`, `Location`, `BFS`, `Dijkstra`, `Route`, `RackMap`, `GraphMenu` |
| **2 · Product Inventory** | Balanced product insertion/deletion/search; per-product rack lists; physical/reserved/available stock; reorder alerts; deterministic rack allocation; order-specific reservation records | `AVLTree`, `Product`, `RackEntry`, `InventoryManager`, `RackDistances` |
| **3 · Customer Orders** | File loading; order/item creation; duplicate-item merging; search; pending FIFO queue; peek/size; cancellation; delivered quantities and completion status | `Order`, `OrderList`, `OrderQueue`, `OrderManager`, `InventoryOrderMenus` |
| **4 · Robot Fleet** | File loading; registration; robot lookup/display; battery updates; maintenance; eligibility checks; single active assignment and release | `robot`, `picker`, `carrier`, `heavy-duty`, `RobotList` |
| **5 · Picking Plans** | Oldest feasible order selection; shortage reporting; candidate robot evaluation; nearest-rack visits; whole-unit multi-trip splitting; distance/battery estimates; confirmed atomic reservations | `PickingPlan`, `PlanGenerator` |
| **6 · Picking & Delivery** | Plan display; route revalidation/recalculation; capacity/battery/stock checks before execution; collection, delivery, cancellation/replanning, and final robot release | `Executor`, `PickingPlan` |
| **7 · Charging** | Station display; low-battery detection; read-only station lookup and slot checks; nearest feasible station selection; per-station FIFO queues; start/complete/remove operations | `ChargingStation`, `ChargingQueue`, `ChargingNetwork`, `FleetSupport` |
| **8 · Undo History** | Record manual stock adjustments, pathway blocks, and maintenance changes; inspect, validate, restore, or discard the latest operation | `UndoStack`, `FleetSupport`, `GraphMenu` |

`RobotMenus.cpp` exposes the integrated fleet, planning, execution, charging, and undo menus. `main.cpp` connects these to the graph, inventory, and order modules.

### Rules that keep records consistent

- **Reservations require confirmation.** Previewing a plan changes no stock, queue position, or robot assignment.
- **Inventory reservation is all-or-nothing.** A stale or infeasible proposal cannot reserve only some of its selected products.
- **Skipped orders keep their queue positions.** A shortage leaves an order Pending while the planner considers subsequent orders. Partial-stock planning is an explicit option.
- **A robot holds one active task.** Assigned, charging, waiting, and maintenance states prevent conflicting assignments.
- **Execution validates before applying changes.** Routes, battery reserve, capacity, stock, and the order's own reservations are checked before collecting a trip.
- **Collection cannot run twice.** Collected and executed flags prevent repeated deductions; physical stock and reserved stock decrease together.
- **Delivery determines completion.** An order becomes Completed only after every requested item has been delivered.
- **Replanning preserves deliveries.** Cancel Assignment releases uncollected reservations and returns outstanding demand to the queue front. Ordinary order cancellation is prohibited after delivery begins.
- **Undo covers administrative actions.** Executed trips and deliveries are never placed on the undo stack; rejected undo records remain available for inspection or discard.

## Getting Started

### Clone the repository

```bash
git clone https://github.com/hashimnagi/Warehouse-Robot-System.git
cd Warehouse-Robot-System
```

### Visual Studio

1. Install the **Desktop development with C++** workload, with the toolset and Windows SDK required by the project.
2. Open [`WarehouseRobot/WarehouseRobot.slnx`](WarehouseRobot/WarehouseRobot.slnx).
3. Select the `WarehouseRobot` project and a configuration such as **Debug / x64**.
4. In **Project Properties → Debugging**, set **Working Directory** to **`$(ProjectDir)`** so `data/` resolves correctly.
5. Build and run the application.

The checked-in project selects **C++20**, platform toolset **`v145`**, and Windows SDK **`10.0`**. Use a compatible Visual Studio installation or retarget the project to the toolset installed on your machine.

### GCC / Linux

A direct build needs a C++20-capable compiler; no third-party application libraries are required.

```bash
cd WarehouseRobot
g++ -std=c++20 *.cpp -o /tmp/warehouse_robot
/tmp/warehouse_robot
```

Run the executable **from `WarehouseRobot/`**: the main application reads files using relative paths such as `data/locations.txt`.

> [!NOTE]
> The normal application uses `main.cpp`. Leave `PERSON_B_DEMO_MAIN` and `WAREHOUSE_PERSON_C_APP` undefined when compiling all source files: these macros enable alternative demo entry points and would create multiple `main()` definitions alongside the normal controller.

### Main menu

```text
========================================
 INTELLIGENT WAREHOUSE ROBOT SYSTEM
========================================
1. Warehouse Layout
2. Product Inventory
3. Customer Orders
4. Robot Fleet
5. Process Order
6. Execute Order
7. Charging Management
8. Undo History
0. Exit
```

The layout menu asks for each input in turn. Inventory, order, fleet, execution, and support menus print their line-based command formats. Enter **0** to leave a submenu.

<details>
<summary><strong>Useful commands after entering the matching menu</strong></summary>

| Menu | Command | Action |
|---|---|---|
| Inventory | `3 P101` | Display a product's racks and stock totals |
| Orders | `4` / `5` | Display the pending queue / inspect its front and size |
| Orders | `1 O111 CU11 P102 3` | Create an order |
| Orders | `2 O111 P107 2` | Add a second product |
| Fleet | `3 RB01` | Inspect a robot |
| Fleet | `5 RB01 19.5` | Update its battery level |
| Fleet | `6 RB01 1` / `6 RB01 0` | Enter / leave maintenance when permitted |
| Process Order | `1` / `2` | Preview a full-stock / partial-stock plan |
| Execute Order | `1 O101` / `2 O101` | Display the assigned plan / execute its next trip |
| Execute Order | `3 O101` / `4 O101` | Recalculate routes / cancel assignment and requeue |
| Charging | `6 RB01` | Find a reachable station without changing records |
| Charging | `7 C01` | Check whether a station has a free slot |
| Charging | `3 RB01` / `4 RB01` | Request / complete charging |
| Charging | `5 RB01` | Leave the charging queue |
| Undo | `1` / `2` / `3` | Inspect / undo / discard the top record |

Commands depend on the current record state. For example, an active robot cannot request charging and a completed order has no remaining trip to execute.

</details>

## Architecture

```mermaid
flowchart TD
    UI["main.cpp · Console Menus"] --> G["Module 1 · Warehouse Graph"]
    UI --> I["Module 2 · AVL Inventory"]
    UI --> O["Module 3 · Order List + FIFO"]
    UI --> R["Module 4 · Robot Fleet"]
    O --> P["Module 5 · Plan Generator"]
    I -->|"stock + reservations"| P
    G -->|"shortest routes"| P
    R -->|"eligibility + capacity"| P
    P -->|"confirmed picking plan"| E["Module 6 · Executor"]
    E -->|"collection + delivery"| I
    E -->|"fulfilled quantities"| O
    E -->|"battery + location + release"| R
    C["Module 7 · Charging Network"] <-->|"FleetSupport"| R
    G -->|"station routes"| C
    U["Module 8 · Undo Stack"] -->|"restore administrative changes"| I
    U -->|"restore pathways"| G
    U -->|"restore maintenance"| R
```

### Data structures and algorithms

| Structure / algorithm | Application |
|---|---|
| **AVL tree** | Index products by ProductID; rebalance insertion/deletion with LL, RR, LR, and RL rotations |
| **Linked lists** | Store racks, reservation records, orders, items, robots, picking plans, trips, and stops |
| **Undirected adjacency-list graph** | Represent locations and positive-distance pathways with OPEN/BLOCKED status |
| **BFS with a manual queue** | Test connectivity through open pathways |
| **Dijkstra with linear minimum selection** | Find shortest weighted routes without `priority_queue` |
| **FIFO queues** | Preserve pending-order arrival order and per-station charging order |
| **LIFO stack** | Store reversible administrative operations |
| **Inheritance and polymorphism** | Share robot attributes while applying type-specific eligibility and battery rates |

Core structures use manual `new`/`delete` ownership and destructors. STL containers such as `vector`, `map`, `set`, `queue`, `stack`, and `priority_queue` are not used to replace the required implementations. Standard utilities such as `string`, streams, formatting, and math functions are used.

### Picking and selection strategy

1. **Allocate stock.** Consider only reachable racks with available stock. Prefer a rack that can satisfy the remaining quantity; compare distance, available stock, then RackID. Otherwise take the nearest rack's available quantity and continue from that rack.
2. **Sequence pickups.** Visit the nearest rack with planned collection; break distance ties by smaller RackID. Products sharing a rack use deterministic ProductID ordering.
3. **Build trips.** Add whole units until the next unit would exceed capacity, then unload at the nearest packing station. Continue from that station until all planned pickups are delivered.
4. **Check battery.** Sum consumption across every leg and trip, with a 10-percentage-point safety reserve.
5. **Choose a robot.** Prefer **fewest trips → smallest total distance → smallest RobotID** among feasible candidates.

Dijkstra breaks equal-distance ties by fewer hops, then deterministic location/predecessor IDs. Blocked pathways are ignored. Rack/robot string-ID comparisons are lexical; charging station ties use shorter ID length followed by lexical order.

### Robot capabilities and battery model

| Type | Valid capacity | Battery rate per distance unit | Eligibility |
|---|---|---|---|
| **Picker** | Greater than 0, up to 15 kg | 0.20 percentage points | Cannot carry a product whose unit weight exceeds 5 kg |
| **Carrier** | 15–30 kg | 0.25 percentage points | No additional type restriction |
| **Heavy-duty** | Greater than 0, up to 60 kg | 0.35 percentage points | Order weight above 15 kg, or a product unit above 10 kg |

Every candidate must be able to carry the heaviest required unit, even when the overall order is split into multiple trips.

```text
Leg consumption = distance × rate × (1 + 0.5 × carriedWeight / maxCapacity)
Plan consumption = sum of the consumption of all legs in all trips
Start condition  = battery ≥ plan consumption + 10
Needs charging   = battery < 20%
Charge completed = battery becomes 100%
```

The first leg is empty; each pickup increases the load carried on subsequent legs. Delivery unloads the robot. Battery is stored as a `double` and displayed to one decimal place.

Charging chooses the nearest reachable station with a free slot that the robot has enough battery to reach. If none has a free slot, it joins the nearest feasible station's FIFO queue. Completing a charge frees the slot, restores the robot to Available at 100%, and starts the next eligible queued robot. Robots unable to reach a station are marked Unavailable for manual handling. Manual battery adjustment is available through the Fleet menu.

## Sample Data

All initial warehouse records come from [`WarehouseRobot/data/`](WarehouseRobot/data/).

| File | Record format | Included records |
|---|---|---|
| `locations.txt` | `LocationID Type Name` | 15 locations: 9 RACK, 3 PACKING, 3 CHARGING |
| `pathways.txt` | `FromLocation ToLocation Distance OPEN\|BLOCKED` | 24 undirected pathways |
| `racks.txt` | `RackID LocationID` | 9 rack mappings |
| `products.txt` | `ProductID Name UnitWeight ReorderLevel` | 10 products |
| `inventory.txt` | `ProductID RackID TotalQuantity` | 16 product/rack stock entries |
| `robots.txt` | `RobotID Type LocationID Battery Capacity` | 5 robots covering all 3 types |
| `chargers.txt` | `StationID LocationID SlotCount` | 3 charging stations |
| `orders.txt` | `OrderID CustomerID ProductID Quantity [ProductID Quantity ...]` | 10 orders in arrival order |

Use underscores in single-token names. Initial reservations and delivered quantities start at zero; initial robots are Available. Supported robot file type labels include `Picker`, `Carrier`, and `Heavy-duty`.

<details>
<summary><strong>Sample records and scenarios</strong></summary>

```text
# locations.txt record
L01 PACKING Packing_North

# robots.txt record
RB01 Picker L01 85 10

# products.txt record
P101 Packing_Tape 0.5 12

# inventory.txt record
P101 RK01 7

# orders.txt record
O102 CU02 P103 4 P108 2
```

The `#` lines above label the examples; **do not copy those labels into data files**, whose loaders expect records rather than comment lines.

| Scenario | Included example |
|---|---|
| FIFO arrival order | `O101 → O102 → O103 → O104` |
| Product stored across several racks | `P101` in `RK01`, `RK04`, and `RK07` |
| Stock shortage | `O106` requests 9 units of `P106`; initial stock is 3 |
| Order heavier than every sample robot's capacity | `O105`: five 15 kg motors = **75 kg**, requiring multiple trips |
| Duplicate order-item merging | `O110` lists `P102` twice; its quantities combine to 5 |
| Blocked-route handling | Block a pathway through menu 1, then request or recalculate a route |

</details>

Identifier conventions: **`L`** locations · **`RK`** racks · **`P`** products · **`RB`** robots · **`C`** charging stations · **`O`** orders · **`CU`** customers, each followed by digits. A packing station is identified by its location ID.

## Team

**Section: BCS-3B · Course: CL2001 Data Structures · Semester: Fall 2026**

Responsibilities follow the [team project plan](docs/ProjectPlan.md).

| Teammate | Roll Number | Ownership | Contribution |
|---|---|---|---|
| **[Hashim Nagi](https://github.com/hashimnagi)** · Person A | **25F-0685** | **Modules 1, 7, 8** | Warehouse graph, BFS/Dijkstra, route/rack mapping, charging stations and queues, undo stack, graph menus, and main-controller integration |
| **Muhammad Ishaq Khalid** · Person B | **25F-0653** | **Modules 2, 3** | AVL product index, rack/reservation lists, inventory operations and allocation, order/item lists, pending FIFO queue, and inventory/order menus |
| **[Muhammad Taha](https://github.com/TahaDevHub)** · Person C | **25F-0755** | **Modules 4, 5, 6** | Robot inheritance and fleet list, eligibility and battery rules, picking-plan generation, robot selection, multi-trip execution, and robot menu/support adapters |

### How the modules collaborate

- **A → C:** the graph exposes shortest routes and distances for planning, execution, and charging.
- **B → C:** inventory exposes allocation, reservation, collection, and release operations; orders expose queue/status/delivery operations.
- **C → A/B:** fleet support keeps robot state aligned with charging; the order-release callback frees assignments during cancellation and replanning.
- **Shared contracts:** `Common.h` holds common enums, module headers define interfaces, and `main.cpp` owns application wiring.
- **Ownership at memory boundaries:** the fleet owns robots, orders own their item lists, and confirmed plans own trip/stop routes. Declined previews are deleted without changing warehouse records.

The plan recommends module feature branches, daily integration, ownership of implementation files, agreed changes to shared headers, and commits such as **`[Module 5] Add nearest-rack picking plans`**. See the plan for the full workflow and report division.

## Repository Guide

```text
Warehouse-Robot-System/
├── README.md
├── docs/
│   ├── CL2001-DS-Fall-26-Project.pdf   # Assignment requirements
│   ├── ProjectPlan.md                # Ownership and integration plan
│   └── assets/warehouse-demo.gif     # Animated console walkthrough
└── WarehouseRobot/
    ├── WarehouseRobot.slnx           # Visual Studio solution
    ├── WarehouseRobot.vcxproj        # C++20 project
    ├── main.cpp                     # Integrated application entry point
    ├── Common.h                     # Shared enums
    ├── Graph*, Location*, BFS*, Dijkstra.cpp, Route*, RackMap*
    ├── AVLTree*, Product*, RackEntry*, InventoryManager*, RackDistances*
    ├── Order*, OrderList*, OrderQueue*, OrderManager*
    ├── robot*, picker*, carrier*, heavy-duty*, RobotList*
    ├── PickingPlan*, PlanGenerator*, Executor*
    ├── ChargingStation*, ChargingQueue*, ChargingNetwork*
    ├── UndoStack*, FleetSupport*, RobotMenus*, GraphMenu*
    ├── InventoryOrderMenus.cpp, WarehouseInput.h
    ├── Demo.cpp, PersonCMain.cpp      # Optional standalone entry points
    └── data/                        # Eight initial-data text files
```

`*` groups matching headers and source files. Earlier `ChargingMenu` and `UndoMenu` files are also retained; the integrated controller calls the fleet-aware menus in `RobotMenus.cpp` instead.

## Verification

The integrated `main.cpp` was compiled with GCC using C++20 and run against the checked-in dataset while preparing this README. The recorded walkthrough confirms loading, fleet display, plan preview and confirmation, one-trip execution, order completion, and robot release.

For a broader manual demonstration, use a fresh run for each independent scenario:

| Check | Expected behaviour |
|---|---|
| Preview a plan and answer `no` | No reservations or assignments are created |
| Process and execute `O101` | Product quantities are delivered and the robot is released |
| Execute an already completed trip | Request is rejected without another deduction |
| Process `O105` after earlier eligible orders | Its 75 kg load is split into capacity-safe trips |
| Reach `O106` in the pending queue | Shortage is reported; it retains its position unless partial planning is explicitly chosen |
| Change a pathway before execution | Routes are recalculated; an unreachable trip is rejected without stock changes |
| Find a station with `6 RB01` in Charging | A station/distance/slot result is shown without changing records |
| Request and complete charging for an idle robot | Battery and location update; completion restores 100% and advances the station queue |
| Attempt maintenance for an assigned robot | Change is rejected |
| Undo a stock update that would invalidate reservations | Undo is rejected and the history entry remains |

The repository currently has no committed automated test suite or CI workflow. The checks above describe verification scenarios, not a claim of automated coverage.

## Documentation

| Resource | Purpose |
|---|---|
| [Semester project specification](docs/CL2001-DS-Fall-26-Project.pdf) | Required modules, deterministic rules, formulas, constraints, and submission instructions |
| [Team project plan](docs/ProjectPlan.md) | Work allocation, shared interfaces, file ownership, branching strategy, and report responsibilities |
| [Source and sample data](WarehouseRobot/) | Implementation and reproducible initial warehouse records |

**Academic submission:** the specification requires a Word report containing the repository link, introduction, explanations, source code, and output screenshots, with each student's work identified. Submission is through GitHub and GCR. The stated deadline is **1 December 2026**; this README accompanies the report and does not replace it.

---

<div align="center">

**CL2001 · Data Structures · BCS-3B · Fall 2026**

<sub>Graphs for movement. Trees for inventory. Queues for fairness. A stack for recovery.</sub>

[↑ Back to top](#top)

</div>
