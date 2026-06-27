# K-Nearest Neighbour Search using Balanced K-D Trees (Detailed Notes)

## Overview

This project implements a **Balanced K-Dimensional Tree (K-D Tree)** to support efficient spatial queries such as:

1. Point Search
2. Nearest Neighbour Search (NN)
3. K-Nearest Neighbour Search (KNN)

A K-D Tree is a multidimensional extension of a Binary Search Tree (BST) where each level partitions the space using one coordinate axis.

The primary objective is to avoid brute-force scanning of all points for every query.

---

## Motivation

Suppose a user opens **Zomato** or **Swiggy**.

The system needs to quickly answer questions like:

* Which restaurants are closest to the user?
* Which delivery partners are nearest to the pickup location?
* Which stores fall within a nearby region?

Scanning millions of locations linearly would be inefficient.

K-D Trees organize points spatially so that only relevant regions of the search space need to be explored.

---

## K-D Tree Construction

At every depth:

```cpp
axis = depth % dimensions;
```

The current axis determines which coordinate is used for partitioning.

Example in 2D:

Depth 0:

```text
Split using x-coordinate
```

Depth 1:

```text
Split using y-coordinate
```

Depth 2:

```text
Split using x-coordinate again
```

and so on.

---

## Balanced Construction

Instead of inserting points one by one, the tree is constructed using median partitioning.

Algorithm:

1. Select current axis.
2. Find median point along that axis.
3. Make median the root.
4. Recursively build left and right subtrees.

Median selection is performed using:

```cpp
std::nth_element()
```

which places the median in its correct position without fully sorting the range.

---

## Why use `nth_element`?

Sorting every recursive call:

```text
T(n) = 2T(n/2) + O(n log n)
```

Result:

```text
O(n log² n)
```

Using `nth_element`:

```text
T(n) = 2T(n/2) + O(n)
```

Result:

```text
O(n log n)
```

Thus, `nth_element` avoids an extra logarithmic factor.

---

## Build Complexity

Recurrence:

```text
T(n) = 2T(n/2) + O(n)
```

By Master Theorem:

```text
Build Complexity = O(n log n)
```

Space complexity:

```text
O(n)
```

---

## Point Search

Point search behaves similarly to a Binary Search Tree.

At every node:

1. Compare only one coordinate.
2. Decide the next subtree.
3. Continue recursively.

Average complexity:

```text
O(log n)
```

Worst case:

```text
O(n)
```

---

## Nearest Neighbour Search (NN)

The algorithm proceeds in three stages:

### Step 1

Move towards the subtree that contains the query point.

### Step 2

Backtrack recursively while maintaining the current nearest point.

### Step 3

Explore the opposite subtree only when necessary.

The algorithm avoids searching large portions of the tree through recursive pruning.

---

## Nearest Neighbour Complexity

Average:

```text
O(log n)
```

Worst:

```text
O(n)
```

Worst cases occur when:

* Data is highly clustered.
* Tree loses balance.
* Dimensionality becomes very high.

---

## K-Nearest Neighbour Search (KNN)

Instead of maintaining one best point, maintain the best `k` points.

A bounded max-heap stores:

```text
(distance, point)
```

Algorithm:

1. Visit a node.
2. Compute its distance from query.
3. If heap size < k:

```text
Insert point
```

4. Otherwise:

```text
Replace the farthest neighbour if current point is closer.
```

5. Continue recursively and apply pruning whenever possible.

---

## Why a Max-Heap?

The farthest among the current `k` neighbours determines whether a newly visited point is useful.

Operations:

```text
Insertion      : O(log k)
Deletion       : O(log k)
Peek farthest  : O(1)
```

Thus, heap operations remain efficient even for large datasets.

---

## KNN Complexity

Expected:

```text
O(√n + k)
```

Reason:

Only a small fraction of regions around the query point need to be explored.

Heap maintenance contributes:

```text
O(log k)
```

per update.

For small values of `k`, which is the common practical case:

```text
O(√n + k)
```

is generally quoted.

Worst case:

```text
O(n)
```

---

## Complexity Summary

| Operation           | Average            | Worst      |
| ------------------- | ------------------ | ---------- |
| Build Balanced Tree | O(n log n)         | O(n log n) |
| Point Search        | O(log n)           | O(n)       |
| Nearest Neighbour   | O(log n)           | O(n)       |
| K-Nearest Neighbour | O(√n + k) expected | O(n)       |
| Space Complexity    | O(n)               | O(n)       |

---

## Comparison with Brute Force

| Operation         | Brute Force | K-D Tree           |
| ----------------- | ----------- | ------------------ |
| Point Search      | O(n)        | O(log n) average   |
| Nearest Neighbour | O(n)        | O(log n) average   |
| KNN Query         | O(n log k)  | O(√n + k) expected |
| Space             | O(n)        | O(n)               |

---

## Applications

* Food delivery and location services (Zomato, Swiggy)
* Recommendation Systems
* Similarity Search Engines
* Machine Learning (KNN Classification and Regression)
* Image Retrieval Systems
* Geographical Information Systems (GIS)

---

## Concepts Demonstrated

* Divide and Conquer
* Binary Space Partitioning
* Balanced Tree Construction
* Median Selection (`std::nth_element`)
* Recursive Search
* Recursive Pruning
* Priority Queues and Bounded Max-Heaps
* Geometric Search Algorithms
* Generic Programming using STL
* Multidimensional Data Structures

---

## Key Takeaways

* K-D Trees are multidimensional analogues of Binary Search Trees.
* Balanced construction using `nth_element` reduces build complexity from `O(n log² n)` to `O(n log n)`.
* Spatial partitioning enables efficient nearest-neighbour queries.
* KNN queries combine tree traversal with a bounded max-heap to maintain the current best candidates.
* K-D Trees work exceptionally well for low-dimensional proximity search problems encountered in many real-world systems.
