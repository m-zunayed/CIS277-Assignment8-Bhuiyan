# CIS-277 Assignment 8: Campus Help Desk Dispatch with a Max-Heap

## Student

Md Zunayed Bhuiyan

## Design

I will use a max-heap to dispatch the three rooms with the highest priority. Higher request counts will go first. If the counts are equal, the earlier location name in case-sensitive order will go first. If both are equal, the smaller numeric room ID will go first.

I will build the heap from the last parent back to the root using the iterative sift-down approach shown in the Heap Sort with Seven Numbers lesson.

To dispatch a room, I will save the root record, move the last record into the root position, shrink the vector, and repair the remaining heap using sift-down. The complete records will stay together.

An empty heap should return `std::nullopt`, and taking the only room should leave an empty vector.

I expect building the heap to require O(n) record comparisons and each removal to require O(log n) comparisons, with O(1) extra record storage for both operations.

### Initial Predictions

Expected heap after construction:

[9, 7, 6, 5, 2, 3, 4]

Expected dispatch order:

| Room ID | Location | Open Requests |
|---|---|---|
| 10 | Library | 9 |
| 11 | Cafeteria | 7 |
| 52 | Media Center | 6 |

The remaining four rooms should still form a valid max-heap.

## How to Compile

Compile the supplied demonstration program:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDispatch.cpp -o dispatch
```

Compile the student test:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDispatch.cpp -o student_tests
```

## How to Run

Run the demonstration:

```bash
./dispatch
```

Run the student test:

```bash
./student_tests
```

Run the supplied public validator:

```bash
python3 validate.py
```

## Tests and Results

### Campus Help Desk Demonstration

Expected and actual output:

```
10 | Library | 9
11 | Cafeteria | 7
52 | Media Center | 6
```

The actual output matched my initial prediction.

### Student Test

For my own test, I will use the following input with tied request counts:

| Room ID | Location | Open Requests |
|---|---|---|
| 12 | Science Lab | 4 |
| 3 | science lab | 4 |
| 2 | Science Lab | 4 |
| 40 | Office | 6 |
| 7 | Advising | 4 |

Expected dispatch order: 40, 7, 2, 12, 3.

I expect Office to go first because it has the highest request count. For the rooms with four requests, Advising should come first, followed by Science Lab with ID 2 and then ID 12. The lowercase science lab should come last because the comparison is case-sensitive.

Actual output:

```
40 | Office | 6
7 | Advising | 4
2 | Science Lab | 4
12 | Science Lab | 4
3 | science lab | 4
PASS: Tied request counts
```

The actual dispatch order matched my prediction. All five records were returned with their original IDs, location names, and request counts. The heap was empty after the final dispatch, and another removal returned `std::nullopt`.

### Public Validator

I ran the supplied public validator with:

`python3 validate.py`

Result:

```
PASS empty
PASS one room, zero requests
PASS two rooms
PASS lecture example, stop after three
PASS lecture example, drain the heap
PASS ties by location and numeric ID
PASS left child only during repair
PASS already heap ordered, build only
PASS unsigned boundary values
9/9 checks passed
```

All 9 public checks passed.

## Heap Trace and Cost

The original request counts are:

[2, 5, 3, 9, 7, 6, 4]

After building the max-heap:

[9, 7, 6, 5, 2, 3, 4]

The built tree is:

```
        9
      /   \
     7     6
    / \   / \
   5   2 3   4
```

### First Dispatch

| Step | Request Counts |
|---|---|
| Remove 9 and move 4 to the root | [4, 7, 6, 5, 2, 3] |
| Swap 4 and 7 | [7, 4, 6, 5, 2, 3] |
| Swap 4 and 5 | [7, 5, 6, 4, 2, 3] |

The new root represents room ID 11, Cafeteria, with 7 open requests.

The removed record was room ID 10, Library, with 9 open requests. The record was saved for return, and the vector was shortened using `pop_back()`. Unlike heapsort, the dispatched record is not kept at the end of the vector.

Building the heap requires O(n) record comparisons, each removal requires O(log n) comparisons, and both operations use O(1) extra record storage.

Dispatching only three rooms can require fewer operations than sorting the entire directory because building the heap and performing three removals costs O(n + 3 log n), rather than O(n log n) for a full heapsort.

## AI Use

I wrote `RoomDispatch.cpp` and `tests/student_tests.cpp` myself. I used ChatGPT after completing and saving my initial design plan, mainly to review my work and double-check the assignment requirements.

I adapted the bottom-up heap construction and iterative sift-down logic from the Heap Sort with Seven Numbers lesson. I changed the comparison to work with room records and their three priority rules. Instead of keeping the removed record at the end of the vector, I removed it from the vector.

I used `higherPriority()` so that both building the heap and removing a room follow the same comparison rules. My tied-count test checked these rules by placing Science Lab before science lab and ID 2 before ID 12.

I verified my work by compiling and running the supplied demonstration, my student test, and the public validator. The results matched my predictions, and all 9 public checks passed.

This assignment helped me understand how a max-heap can be used to dispatch the busiest rooms without sorting the entire vector.