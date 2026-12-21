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

## Tests and Results

| ID | Category | Input / Setup | Expected Result | Actual Result | Pass/Fail |
| :--- | :--- | :--- | :--- | :--- | :---: |
| TC-01 | Main Workflow | Read ID `10` twice with cache capacity `5` | 1st: `CACHE MISS (DB Fetch)`, 2nd: `CACHE HIT`, same article | Matches expected | PASS |
| TC-02 | Normal Case | 5 sample articles with known view counts; `k = 2` | Returns ID `2` (950 views), then ID `4` (800 views) | Matches expected | PASS |
| TC-03 | Boundary Case | LRU capacity `1`, insert ID `1` then `2`; Top-5 on 2 items | ID `1` evicted, ID `2` kept; Top-K returns 2 items | Matches expected | PASS |
| TC-04 | Invalid Input | Fetch IDs `-99` and `99999`; sort/Top-K on empty vector | Returns `false` safely; empty vectors stay empty | Matches expected | PASS |
| TC-05 | Regression / Changed Input | Update cached ID `1`, insert ID `3` (cap `2`); sort tied views | Updated title kept, ID `2` evicted; newer timestamp stays first | Matches expected | PASS |
| TC-06 | Baseline vs Enhancement | First fetch (DB) vs second fetch (cache) for ID `5` | Cache hit avoids repeat DB fetch and preserves data | Matches expected | PASS |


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


## AI Usage & Reflection

- **Tools Used and How I Used Them:**
  I used **Gemini** as a brainstorming and coding partner throughout the project. Initially, I used it to map real-world data problems from content-heavy websites (blogs, forums, news sites) to the data structures covered in class. Once I chose the Database Bloat and Slow Feed Loading problem, I used it to help structure the project files, convert the initial Python prototype into C++17 for VS Code, and draft a starting test suite and `README.md` template.

- **Most Significant AI-Generated Suggestions / Components:**
  - Recommending the combination of a **Doubly Linked List + Hash Map** for an $O(1)$ LRU Cache alongside a **Min-Heap** ($O(N \log K)$) for Top-K trending articles and a **stable Merge Sort** for multi-criteria sorting.
  - Suggesting a `MockDatabase` with a fixed RNG seed (`42`) and an artificial `10ms` delay to simulate slow database queries locally without external dependencies.
  - Drafting the header-only (`.hpp`) file layout (`models.hpp`, `lru_cache.hpp`, `feed_sorters.hpp`, `engine.hpp`) and the initial 6-case `tests.cpp` structure.

- **What I Accepted, Changed, Corrected, or Rejected (and Why):**
  - **Accepted:** The core design combining `std::unordered_map` with sentinel `head`/`tail` nodes in `LRUCache`, and keeping `MinHeap` and `merge_sort` implemented from scratch rather than relying on built-in libraries like `std::priority_queue` or `std::sort`.
  - **Changed:** The first draft was generated in Python; I had it converted to **C++17** so I could compile, test, and benchmark it natively in VS Code with `<chrono>` and practice manual pointer management. I also reorganized the `README.md` headings to match the assignment rubric.
  - **Corrected:** During initial testing in VS Code, compiling with `g++ -std=c++17 -O2 main.cpp -o feed_optimizer` produced no terminal output. I investigated and realized compilation only builds the binary silently—I had to run `.\feed_optimizer.exe` (or `./feed_optimizer`) to actually execute the benchmarks.
  - **Rejected:** I skipped optional suggestions to add a full web server wrapper (`cpp-httplib`) and a `matplotlib` graphing script, as well as an external database connection, to keep the project lightweight, reproducible, and free of third-party setup issues for the grader.

- **Specific Tests and Checks Used to Verify the Final Result:**
  - Verified the full workflow and edge cases by compiling and running `tests.cpp` (`TC-01` through `TC-06`):
    - **TC-01 (Main Workflow):** Confirmed reading article ID `10` twice results in a `CACHE MISS (DB Fetch)` followed by a `CACHE HIT` with identical data.
    - **TC-02 (Normal Case):** Verified `get_top_k_trending` returned the exact Top-2 articles in descending view order from a 5-article sample.
    - **TC-03 (Boundary Case):** Tested LRU eviction at `capacity = 1` and Top-K retrieval when `K` exceeds the dataset size.
    - **TC-04 (Invalid Input):** Confirmed invalid IDs (`-99`, `99999`) and empty vectors fail gracefully without crashing.
    - **TC-05 (Regression / Changed Input):** Checked that updating an existing cached article refreshes its LRU position and that `merge_sort` stays stable on tied view counts.
    - **TC-06 (Baseline vs. Enhancement):** Confirmed repeated reads avoid the simulated `10ms` DB delay while preserving output accuracy.
  - Ran `main.cpp` to confirm the LRU cache significantly reduced total read time under an 80/20 traffic spike compared to the ~2.00 s uncached baseline and that the Min-Heap outperformed a full Merge Sort.

- **What I Learned and What I Still Need to Practice:**
  - **Learned:** I gained a much clearer understanding of how combining two data structures (like a Hash Map and a Doubly Linked List) unlocks $O(1)$ performance that neither structure can achieve alone. I also learned the practical difference between $O(N \log K)$ partial selection with a Min-Heap and $O(N \log N)$ full sorting, and why real-world systems like Redis rely on these exact fundamentals.
  - **Still Need to Practice:** I want to get more comfortable debugging raw pointer manipulation and memory management in C++ without relying on hints, as well as learning how to make in-memory data structures thread-safe (using `std::mutex`) and connect them to a real SQL database or REST API.




