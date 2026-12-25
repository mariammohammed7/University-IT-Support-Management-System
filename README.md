# University IT Support Management System

A discrete-event simulation of a university IT support unit, written in **C++ without the STL**.
Tickets arrive over time, wait in the right queue, are assigned to technicians, can be cancelled,
and the program finishes by writing a full statistics report.

Built as a Data Structures course project at Zewail City 

## Features

- Three ticket types: **NR** (normal), **SR** (specialist) and **UR** (urgent, with a priority)
- Two technician types: **GT** (general) and **ST** (specialist)
- Minute-by-minute simulation with a fixed event order:
  1. complete finished services and release technicians
  2. release tickets whose request time has arrived
  3. process cancellations
  4. assign waiting tickets to free technicians
- Cancellation of waiting NR tickets and of NR tickets already in service
- Interactive mode (prints the system state every minute) and silent mode, both producing identical output files
- Output file with the completed tickets table and statistics: counts, average waiting and resolution time, technician busy time and utilisation

## Data structures (all implemented from scratch)

| Structure | Used for |
|---|---|
| `Queue<T>` (linked list) | FCFS waiting lists, finished and cancelled lists |
| `PriorityQueue<T>` (linked list with a comparison function pointer) | urgent tickets, free technicians |
| `NRQueue<T>` (derived from `Queue`) | waiting NR tickets, with removal from the middle |
| `BusyPriorityQueue<T>` (derived from `PriorityQueue`) | working technicians ordered by finish time |
| Plain array | location names and per-location counters |

Templates, inheritance, function pointers and manual memory management are used throughout.

## Build and run

```bash
g++ -std=c++11 phase2.cpp -o simulator
./simulator
```

The program asks for the mode (1 = interactive, 2 = silent), the input file name and the output file name.

## Input file format

```
L                      number of locations
name1 ... nameL        location names
K                      number of problem types
Category Duration      K lines (B = software, H = hardware)
numST numGT            number of specialist and general technicians
R                      number of requests
NR QT RID LID PC       normal request
SR QT RID LID PC       specialist request
UR QT RID LID PC PR    urgent request with priority
C                      number of cancellations
CT RID                 C lines
```

## Tests

The `tests/` folder contains six input files with their expected outputs:

| File | Scenario |
|---|---|
| `test1_sample` | the official sample |
| `test2_zero_requests` | no requests, simulation ends at minute 1 |
| `test3_cancellations` | waiting and in-service cancellations, same-minute cases, ignored cancellations |
| `test4_urgent_priorities` | urgent tickets with equal priorities, GT before ST |
| `test5_no_specialist` | no specialist technician, so an SR ticket can never be served |
| `test6_complex` | mixed scenario with an idle gap before the last cancellation |

## Team project consists of 4
