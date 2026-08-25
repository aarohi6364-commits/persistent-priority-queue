# Persistent Priority Queue

A C++ implementation of a persistent priority queue using min heap and max heap.

## Features

- insert
- extract_min
- extract_max
- peek
- update
- delete
- is_empty

## Implementation

The priority queue maintains two heaps:

- Min heap for retrieving the minimum priority.
- Max heap for retrieving the maximum priority.
- Hash maps maintain the position of each element in both heaps.

The queue is persisted using a local `data.txt` file. Data is loaded when the program starts and saved after every modifying operation.

`delete` is implemented as `delete_element` because `delete` is a C++ keyword.

## Complexity

| Operation | Complexity |
|---|---|
| insert | O(log n) |
| extract_min | O(log n) |
| extract_max | O(log n) |
| peek | O(1) |
| update | O(log n) |
| delete | O(log n) |
| is_empty | O(1) |

Space complexity: O(n)

## Compile and Run

```bash
g++ -std=c++17 module.cpp -o run
./run```

## Real-World Use Cases

CPU and job scheduling
Emergency room patient prioritization
Network packet scheduling
Task management systems# persistent-priority-queue
