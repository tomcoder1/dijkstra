# Shortest Path with Departure Cycles

This C++ solution to a Data Structures and Algorithms course exercise finds the earliest arrival time from `A` to `G` in a weighted, undirected graph. It uses Dijkstra’s algorithm with an adjacency list and a custom binary min-heap.

Travel starts at time `0`. If you reach a vertex at or before time `30`, you can leave immediately. After time `30`, you can leave only at a multiple of that vertex’s cycle time. A cycle time of `0` or less allows immediate departure at any time. Waiting applies only when leaving a vertex, so reaching `G` ends the trip.


## Input format

The first line gives the number of test cases. Each test case contains:

1. A line with the number of vertices.
2. One `name,cycle_time` line per vertex.
3. One `from,to,travel_time` line per undirected edge. Travel times must be nonnegative for Dijkstra’s algorithm.

There is no edge count. The next line containing only an integer starts the next test case. The final case ends at the end of the file. Blank lines are ignored.

## Example

Input:

```text
1
3
A,0
B,10
G,0
A,B,32
B,G,5
A,G,50
```

Output:

```text
45
A B G
```

The route reaches `B` at time `32`, waits until time `40`, and reaches `G` at time `45`. The direct edge takes `50`.

If either endpoint is missing or no path exists, the program prints:

```text
-1
No path
```
