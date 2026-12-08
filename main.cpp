#include <iostream>
#include <string>
#include <vector>

struct Venue {
    std::string name;
    int capacity;
    int projector;
};

struct Event {
    std::string name;
    int attendees;
    int needsProjector;
    int team;  // Teams are numbered from 1 to the team count.
};

bool schedule(int index, const std::vector<Event>& events,
              const std::vector<Venue>& venues,
              std::vector<std::vector<bool>>& venueBusy,
              std::vector<std::vector<bool>>& teamBusy,
              std::vector<int>& assignedSlot, std::vector<int>& assignedVenue) {
    if (index == static_cast<int>(events.size())) {
        return true;
    }

    const Event& event = events[index];
    for (int slot = 0; slot < static_cast<int>(venueBusy.size()); ++slot) {
        if (teamBusy[slot][event.team - 1]) {
            continue;
        }

        for (int room = 0; room < static_cast<int>(venues.size()); ++room) {
            const Venue& venue = venues[room];
            if (venueBusy[slot][room] || event.attendees > venue.capacity ||
                (event.needsProjector && !venue.projector)) {
                continue;
            }

            venueBusy[slot][room] = true;
            teamBusy[slot][event.team - 1] = true;
            assignedSlot[index] = slot;
            assignedVenue[index] = room;

            if (schedule(index + 1, events, venues, venueBusy, teamBusy,
                         assignedSlot, assignedVenue)) {
                return true;
            }

            venueBusy[slot][room] = false;
            teamBusy[slot][event.team - 1] = false;
        }
    }

    return false;
}

int main() {
    int eventCount, venueCount, slotCount, teamCount;
    if (!(std::cin >> eventCount >> venueCount >> slotCount >> teamCount) ||
        eventCount < 1 || venueCount < 1 || slotCount < 1 || teamCount < 1) {
        std::cerr << "Invalid event, venue, slot, or team count.\n";
        return 1;
    }

    std::vector<Venue> venues(venueCount);
    for (Venue& venue : venues) {
        if (!(std::cin >> venue.name >> venue.capacity >> venue.projector) ||
            venue.capacity < 1 || (venue.projector != 0 && venue.projector != 1)) {
            std::cerr << "Invalid venue.\n";
            return 1;
        }
    }

    std::vector<std::string> slots(slotCount);
    for (std::string& slot : slots) {
        if (!(std::cin >> slot)) {
            std::cerr << "Missing time slot.\n";
            return 1;
        }
    }

    std::vector<Event> events(eventCount);
    for (Event& event : events) {
        if (!(std::cin >> event.name >> event.attendees >> event.needsProjector >> event.team) ||
            event.attendees < 1 || event.team < 1 || event.team > teamCount ||
            (event.needsProjector != 0 && event.needsProjector != 1)) {
            std::cerr << "Invalid event.\n";
            return 1;
        }
    }

    std::vector<std::vector<bool>> venueBusy(slotCount, std::vector<bool>(venueCount));
    std::vector<std::vector<bool>> teamBusy(slotCount, std::vector<bool>(teamCount));
    std::vector<int> assignedSlot(eventCount);
    std::vector<int> assignedVenue(eventCount);

    if (!schedule(0, events, venues, venueBusy, teamBusy, assignedSlot, assignedVenue)) {
        std::cout << "No feasible schedule.\n";
        return 0;
    }

    std::cout << "Event | Time slot | Venue\n";
    for (int i = 0; i < eventCount; ++i) {
        std::cout << events[i].name << " | " << slots[assignedSlot[i]]
                  << " | " << venues[assignedVenue[i]].name << '\n';
    }
}
