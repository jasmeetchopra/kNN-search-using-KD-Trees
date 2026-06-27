# kNN Search using Balanced KD Trees

Efficient implementation of **Nearest Neighbour (NN)** and **K-Nearest Neighbour (KNN)** search using a **Balanced K-D Tree** and a **bounded max-heap (priority queue)**.

K-D Trees are widely used in real-world applications that require finding nearby points efficiently. For example, food delivery applications like **Zomato** and **Swiggy** need to quickly identify restaurants or delivery partners nearest to a user's location. Similar proximity queries also arise in recommendation systems, search engines, and machine learning.

## Features

* Supports points in arbitrary dimensions (`d`)
* Balanced K-D Tree construction using median partitioning (`std::nth_element`)
* Exact point search
* Nearest Neighbour (NN) search
* K-Nearest Neighbour (KNN) search
* Recursive branch pruning for efficient queries
* Bounded max-heap for maintaining the current `k` nearest points
* Generic implementation using STL containers (`vector`, `priority_queue`)

---

## Project Structure

```text
KDTree/
├── main.cpp
├── input.txt
└── README.md
```

---

## Input Format

1. Number of dimensions (`d`)
2. Number of points (`n`)
3. Number of nearest neighbours to find (`k`)
4. `n` points of dimension `d`
5. Query point

---

## Complexity Analysis

| Operation               | Average Complexity | Worst Case |
| ----------------------- | ------------------ | ---------- |
| Build Balanced K-D Tree | O(n log n)         | O(n log n) |
| Point Search            | O(log n)           | O(n)       |
| Nearest Neighbour       | O(log n)           | O(n)       |
| K-Nearest Neighbour     | O(√n + k) expected | O(n)       |
| Space Complexity        | O(n)               | O(n)       |

---

## Applications

* Food delivery and location-based services (Zomato, Swiggy)
* Recommendation Systems
* Similarity Search Engines
* Machine Learning (KNN Classification and Regression)
* Image Retrieval Systems
* Geographical Information Systems (GIS)

---

## Technologies Used

* C++17
* Standard Template Library (STL)
* `std::vector`
* `std::priority_queue`
* `std::nth_element`
* Recursion and Divide & Conquer
