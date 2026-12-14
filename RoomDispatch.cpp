#include "RoomDispatch.h"
#include <cstddef>
#include <utility>

namespace
{
    bool higherPriority(const RoomLoad& a, const RoomLoad& b)
    {
        if (a.openRequests != b.openRequests)
        {
            return a.openRequests > b.openRequests;
        }

        if (a.room.location != b.room.location)
        {
            return a.room.location < b.room.location;
        }

        return a.room.id < b.room.id;
    }

    void siftDown(std::vector<RoomLoad>& rooms, std::size_t root,
                  std::size_t heapSize)
    {
        while (root < heapSize / 2)
        {
            std::size_t child = 2 * root + 1;
            std::size_t right = child + 1;

            if (right < heapSize && higherPriority(rooms[right], rooms[child]))
            {
                child = right;
            }

            if (!higherPriority(rooms[child], rooms[root]))
            {
                return;
            }

            std::swap(rooms[root], rooms[child]);
            root = child;
        }
    }
}

void buildRoomHeap(std::vector<RoomLoad>& rooms)
{
    for (std::size_t p = rooms.size() / 2; p > 0; --p)
    {
        siftDown(rooms, p - 1, rooms.size());
    }
}

std::optional<RoomLoad> takeBusiest(std::vector<RoomLoad>& heap)
{
    if (heap.empty())
    {
        return std::nullopt;
    }

    RoomLoad busiest = std::move(heap.front());

    if (heap.size() > 1)
    {
        heap.front() = std::move(heap.back());
    }

    heap.pop_back();
    siftDown(heap, 0, heap.size());

    return busiest;
}