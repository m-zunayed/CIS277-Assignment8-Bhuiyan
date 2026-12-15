#include "RoomDispatch.h"
#include <iostream>

int main()
{
    std::vector<RoomLoad> rooms = {
        {{12, "Science Lab"}, 4},
        {{3, "science lab"}, 4},
        {{2, "Science Lab"}, 4},
        {{40, "Office"}, 6},
        {{7, "Advising"}, 4}
    };

    const std::vector<RoomLoad> expected = {
        {{40, "Office"}, 6},
        {{7, "Advising"}, 4},
        {{2, "Science Lab"}, 4},
        {{12, "Science Lab"}, 4},
        {{3, "science lab"}, 4}
    };

    buildRoomHeap(rooms);

    for (const auto& record : expected)
    {
        const auto next = takeBusiest(rooms);

        if (!next ||
            next->room.id != record.room.id ||
            next->room.location != record.room.location ||
            next->openRequests != record.openRequests)
        {
            std::cout << "FAIL: Tied request counts\n";
            return 1;
        }

        std::cout << next->room.id << " | "
                  << next->room.location << " | "
                  << next->openRequests << '\n';
    }

    if (!rooms.empty() || takeBusiest(rooms).has_value())
    {
        std::cout << "FAIL: Heap should be empty\n";
        return 1;
    }

    std::cout << "PASS: Tied request counts\n";

    return 0;
}