# Mini Rapido - Ride Hailing Backend

A backend simulation of a ride-hailing system built in C++, inspired by Rapido.
Demonstrates real-world application of Data Structures and OOP concepts.

## Features

- User and driver registration
- Nearest driver matching using Min-Heap (Priority Queue)
- Ride lifecycle management: `ACCEPTED → COMPLETED`
- Fare calculation based on Euclidean distance
- Ride history per user
- Edge case handling (unregistered users, no drivers available)

## How to Run
```bash
g++ main.cpp -o rapido
./rapido
```

## Data Structures Used

| Structure | Where |
|---|---|
| `unordered_map` | O(1) user and driver lookups |
| `priority_queue` (Min-Heap) | O(log n) nearest driver selection |
| `vector` | Ride history storage |
| `pair<int,int>` | 2D coordinate system for locations |
| `enum` | Ride status state machine |

## Design Decisions

- **Driver location updates after each ride** — driver's position moves to the
  drop location, affecting future matching
- **Distance calculation lives in `ride_manager`** — keeps `ride` class focused
  on state, avoids duplicating logic
- **Min-Heap for driver matching** — efficiently finds nearest available driver
  without sorting all drivers

## Concepts Demonstrated

- Object-Oriented Programming (encapsulation, class design)
- STL containers (`unordered_map`, `priority_queue`, `vector`)
- Greedy algorithm (nearest driver selection)
- State machine (ride lifecycle)
- Euclidean distance for spatial matching

## Future Improvements

- Full ride lifecycle with `REQUESTED` state before driver acceptance
- OTP verification before trip starts
- Driver ratings and reviews
- Multiple vehicle types with different fare rates
- Persistent storage using file I/O or SQLite
- REST API layer using a C++ web framework
