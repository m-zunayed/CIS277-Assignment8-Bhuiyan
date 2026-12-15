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