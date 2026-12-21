# CIS277-AppliedProject-Sapunxhiu

# Blog Feed Optimizer & LRU Cache (C++17)

## Project Overview and Chosen Pathway
Content-heavy websites—such as online blogs, forums, and news outlets—often suffer from **database bloat and slow feed loading**. Every time a user requests a popular article or loads a "Trending" page, querying a massive database from scratch and sorting tens of thousands of entries creates severe performance bottlenecks.

This project takes the **applied engineering pathway** by building a local, self-contained C++17 simulation of a blog feed backend (`BlogFeedEngine`). It replaces repeated slow database lookups and unnecessary full-dataset sorts with three core data structures and algorithms implemented from scratch:
- An **LRU (Least Recently Used) Cache** for instant repeat article reads.
- A **Min-Heap (Priority Queue)** to extract only the Top-K trending articles without sorting the entire database.
- A **Stable Merge Sort** for multi-criteria feed sorting (by views, then by timestamp).

No external libraries, subscriptions, or private credentials are required; a built-in `MockDatabase` safely generates 10,000 deterministic sample articles locally.

## Initial Plan and Success Criteria
**Plan:**
1. Build a `MockDatabase` that generates 10,000 sample articles and simulates a 10 ms query delay per database fetch.
2. Implement an in-memory `LRUCache` with fixed capacity and automatic eviction of the least recently used entry.
3. Implement a custom `MinHeap` for Top-K trending retrieval and a custom stable `merge_sort` for full multi-criteria sorting.
4. Combine all components in `BlogFeedEngine` and benchmark cache hits/misses and sorting speed in `main.cpp`.
5. Validate correctness and edge cases with an automated test suite in `tests.cpp`.

**Success Criteria:**
- Repeat requests for cached articles return in $O(1)$ time and avoid the simulated 10 ms database delay.
- Under an 80/20 traffic spike (200 reads where 80% target 10 viral articles), total read time is drastically lower than the ~2.00 s uncached baseline.
- `get_top_k_trending` returns the exact Top-K articles in descending view order faster than a full `merge_sort`.
- All 6 automated test cases in `tests.cpp` pass, including boundary, invalid-input, and regression checks.

## Data Structures, Algorithms, and Design Decisions
- **Doubly Linked List + Hash Map (`lru_cache.hpp`):** Used together to guarantee **$O(1)$** time complexity for both `get()` and `put()`. The `std::unordered_map` provides instant pointer lookup by `article_id`, while the doubly linked list (with dummy `head` and `tail` sentinel nodes) moves accessed items to the front and evicts the oldest item from the back without shifting arrays. A custom destructor frees all dynamically allocated nodes to prevent memory leaks.
- **Min-Heap / Priority Queue (`feed_sorters.hpp`):** Rather than sorting all $N$ articles just to display the top $K = 10$, a Min-Heap of fixed size $K$ tracks the current Top-K articles. Each new article is compared against the smallest element in the heap (`peek()`), giving **$O(N \log K)$** runtime and **$O(K)$** extra space.
- **Merge Sort (`feed_sorters.hpp`):** Chosen for full feed sorting because it guarantees **$O(N \log N)$** worst-case performance and is **stable**. Sorting by `timestamp` first and then by `views` preserves the newer-first order whenever two articles are tied in views.
- **Project Structure:**
  - `models.hpp` — `Article` struct and `MockDatabase` generator (fixed RNG seed `42`).
  - `lru_cache.hpp` — Custom Doubly Linked List + `std::unordered_map` LRU cache.
  - `feed_sorters.hpp` — Custom `MinHeap` and stable `merge_sort`.
  - `engine.hpp` — `BlogFeedEngine` connecting the cache, sorters, and database.
  - `main.cpp` — Benchmark and demonstration driver.
  - `tests.cpp` — Automated test suite (6 test cases).

## Setup and Run Instructions
**Dependencies:**
- C++17 compatible compiler (`g++` or `clang++`).
- No third-party libraries (uses only the C++ Standard Library).

**1. Open a terminal inside the `blog_feed_optimizer_cpp` folder.**

**2. Compile and run the benchmark/demo (`main.cpp`):**
- **Mac / Linux:**
```bash
g++ -std=c++17 -O2 main.cpp -o feed_optimizer && ./feed_optimizer
```
- **Windows (PowerShell / CMD):**
```bash
g++ -std=c++17 -O2 main.cpp -o feed_optimizer.exe && .\feed_optimizer.exe
```

## Sample Input & Expected Output:

The MockDatabase generates 10,000 articles across 7 topics (DSA, Web Dev, AI, Databases, Cloud, Security, Systems). main.cpp simulates 200 reads where 80% target 10 viral articles (ID 1–10) and 20% target random articles (ID 11–1000). Expect the majority of reads to be cache hits, a large speedup over the ~2.00 s uncached baseline, Min-Heap outperforming full Merge Sort, and the Top 5 trending articles printed in descending view order.

## Complexity, Tradeoffs, and Limitations

# Complexities
- Operation LRU Cache get / put: Time complexity of $O(1)$, Space Complexity of $O(C)$, where C is the cache capacity
- Top-K Trending (MinHeap): Time complexity of $O(N \log K)$, Space Complexity of $O(K)$
- Full Feed Sort (merge_sort): Time complexity of $O(N \log N)$, Space Complexity of $O(N)$
  
# Tradeoffs
- Memory vs. Speed: The LRU cache trades extra RAM (storing both hash map entries and linked list nodes) for $O(1)$ lookup and eviction speed.
- Partial vs. Full Ordering: The MinHeap is much faster than merge_sort when $K \ll N$, but it only retrieves the Top-K items rather than sorting the entire archive.
- Merge Sort vs. In-Place Sorts: merge_sort uses $O(N)$ auxiliary memory during merging, chosen intentionally over Quick Sort to guarantee $O(N \log N)$ worst-case time and stability on ties.

# Limitations:
- In-memory only: Cache contents are lost when the program terminates and are not persisted to disk.
- Single-threaded: Not yet thread-safe for concurrent web requests without adding mutex locks.
- Simulated database: Uses MockDatabase with an artificial 10ms sleep rather than a live SQL/NoSQL database connection.





