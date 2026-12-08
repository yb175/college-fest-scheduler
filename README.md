# College Fest Event Scheduling and Venue Allocation System

**Design and Analysis of Algorithms | C++17**

## Aim

Assign a venue and time slot to every event while respecting room capacity, equipment requirements, and organizer availability.

## Theory

This is a **constraint satisfaction problem**. Each event is a variable, and its possible assignments are the pairs of time slots and venues. An assignment is valid when:

- The venue has enough seats for the event.
- The venue has a projector if the event needs one.
- The venue is free in the chosen slot.
- The event's organizing team is free in the chosen slot.

The program uses **backtracking**. It tries an assignment for the current event, then recursively schedules the remaining events. If a later event cannot be placed, it releases the current event's venue and team and tries the next pair. It stops when it finds a full schedule or exhausts the choices.

Each event uses one slot and has one organizing team. Slots are distinct and non-overlapping. Venue names are unique. Projectors are equipment installed in venues. The objective is to find one feasible schedule.

## Data structures

| Data structure | Purpose |
| --- | --- |
| `vector<Event>` | Stores the name, attendance, projector requirement, and team ID for each event. |
| `vector<Venue>` | Stores the name, seating capacity, and projector availability of each venue. |
| `vector<string>` | Stores the labels of the time slots in input order. |
| `venueBusy[slot][venue]` | Boolean matrix that tracks whether a venue is booked in a slot. |
| `teamBusy[slot][team]` | Boolean matrix that tracks whether a team is busy in a slot. |
| `assignedSlot` and `assignedVenue` | Integer vectors that store the chosen pair for each event. |

## Algorithm

1. Start with both occupancy matrices empty and select the first event.
2. Try every time slot in input order. Skip a slot if the team is already busy.
3. Try each venue in that slot. Skip booked venues and venues with insufficient seats or missing equipment.
4. Mark the venue and team as busy, record the assignment, and recursively schedule the next event.
5. If the recursive call fails, clear both busy flags and continue searching.
6. Return success when every event has been placed. Return failure when all choices for the current event are exhausted.

### Why it works

Every recursive call adds an assignment only after checking all four constraints, so the assignments on the current path stay valid. If a choice fails, clearing both flags restores the occupancy state so the next choice starts from the same partial schedule. Since the search tries every compatible pair, it will find a complete schedule if one exists.

## Input and output

| Input section | Format |
| --- | --- |
| First line | `E V S T` for the counts of events, venues, slots, and teams. All counts must be positive. |
| Next V lines | `venue_name capacity has_projector` |
| Next S lines | One slot label per line, such as `10:00-11:00`. |
| Next E lines | `event_name attendees needs_projector team_id` |

Names and slot labels use one token each. Use underscores for spaces. Capacity and attendance are positive integers. Both projector fields use `1` for yes and `0` for no. Team IDs run from `1` to `T`.

The program prints each event with its assigned time slot and venue, in event input order. If no complete schedule exists, it prints `No feasible schedule.`

### Sample input

```text
4 2 2 3
Hall 120 1
Lab 50 0
10:00-11:00
11:00-12:00
CodeQuiz 40 0 1
Robotics 45 1 2
Dance 100 0 3
PosterMaking 30 0 1
```

### Sample output

```text
Event | Time slot | Venue
CodeQuiz | 10:00-11:00 | Lab
Robotics | 10:00-11:00 | Hall
Dance | 11:00-12:00 | Hall
PosterMaking | 11:00-12:00 | Lab
```

### Sample dry run

The program first tries CodeQuiz in Hall at 10:00. Robotics needs Hall's projector, so it can then use Hall only at 11:00. Dance needs at least 100 seats, and Hall is the only venue large enough. Both Hall bookings leave Dance without a slot, so the search backtracks. It eventually moves CodeQuiz to Lab at 10:00, puts Robotics in Hall at 10:00 and Dance in Hall at 11:00. PosterMaking shares team 1 with CodeQuiz, so it uses Lab at 11:00.

## Complexity analysis

Let E be the number of events, V the number of venues, S the number of slots, and T the number of teams.

- **Worst-case search time** is O((S × V)^E). Each event can branch into at most S × V choices, and each candidate check takes constant time. When S × V is 1, the search takes O(E) time. Reading input and initializing the matrices also takes O(E + V + S + S × (V + T)) time when names are treated as fixed-length.
- **Auxiliary space** is O(S × (V + T) + E). The matrices store occupancy. The assignment vectors and recursive call stack each use O(E) space.

## Compile and run

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o fest_scheduler
./fest_scheduler < sample.in
```
