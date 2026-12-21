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



ID,Category,Input / Setup,Expected Result,Actual Result,Pass/Fail
TC-01,Main Workflow,Read ID 10 twice with cache capacity 5,"1st: CACHE MISS (DB Fetch), 2nd: CACHE HIT, same article",Matches expected,PASS
TC-02,Normal Case,5 sample articles with known view counts; k = 2,"Returns ID 2 (950 views), then ID 4 (800 views)",Matches expected,PASS
TC-03,Boundary Case,"LRU capacity 1, insert ID 1 then 2; Top-5 on 2 items","ID 1 evicted, ID 2 kept; Top-K returns 2 items",Matches expected,PASS
TC-04,Invalid Input,Fetch IDs -99 and 99999; sort/Top-K on empty vector,Returns false safely; empty vectors stay empty,Matches expected,PASS
TC-05,Regression / Changed Input,"Update cached ID 1, insert ID 3 (cap 2); sort tied views","Updated title kept, ID 2 evicted; newer timestamp stays first",Matches expected,PASS
TC-06,Baseline vs Enhancement,First fetch (DB) vs second fetch (cache) for ID 5,Cache hit avoids repeat DB fetch and preserves data,Matches expected,PASS 
