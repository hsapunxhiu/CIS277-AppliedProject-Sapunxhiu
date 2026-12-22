// Uses <chrono> to give you exact millisecond benchmarks for your terminal demo.

#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <iomanip>
#include "models.hpp"
#include "engine.hpp"

int main() {
    std::cout << "Initializing bloated database with 10,000 articles...\n";
    MockDatabase db(10000);
    BlogFeedEngine engine(db, 50);

    // --- DEMO 1: LRU Cache Performance ---
    std::cout << "\n--- 1. Testing LRU Cache under Traffic Spike ---\n";
    std::mt19937 rng(123);
    std::uniform_real_distribution<double> prob(0.0, 1.0);
    std::uniform_int_distribution<int> viral_dist(1, 10);
    std::uniform_int_distribution<int> other_dist(11, 1000);

    int total_requests = 200;
    std::vector<int> requests;
    requests.reserve(total_requests);
    for (int i = 0; i < total_requests; ++i) {
        requests.push_back(prob(rng) < 0.8 ? viral_dist(rng) : other_dist(rng));
    }

    Article temp;
    std::string status;
    auto start = std::chrono::high_resolution_clock::now();
    for (int req_id : requests) {
        engine.read_article(req_id, temp, status);
    }
    auto end = std::chrono::high_resolution_clock::now();
    double cached_time = std::chrono::duration<double>(end - start).count();

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Total Reads: " << total_requests << "\n";
    std::cout << "Cache Hits: " << engine.cache_hits
              << " | Cache Misses: " << engine.cache_misses << "\n";
    std::cout << "Time WITH LRU Cache: " << cached_time
              << "s (vs ~" << (total_requests * 0.01) << "s without cache)\n";

    // --- DEMO 2: Top-K Min-Heap vs Full Merge Sort ---
    std::cout << "\n--- 2. Benchmarking Top-10 Trending Feed ---\n";

    start = std::chrono::high_resolution_clock::now();
    std::vector<Article> top_10 = engine.get_trending_feed(10);
    end = std::chrono::high_resolution_clock::now();
    double heap_time = std::chrono::duration<double, std::milli>(end - start).count();

    start = std::chrono::high_resolution_clock::now();
    std::vector<Article> full_sorted = engine.get_stable_sorted_feed();
    end = std::chrono::high_resolution_clock::now();
    double merge_time = std::chrono::duration<double, std::milli>(end - start).count();

    std::cout << std::setprecision(3);
    std::cout << "Min-Heap Top-10 (O(N log K)): " << heap_time << " ms\n";
    std::cout << "Full Merge Sort (O(N log N)): " << merge_time << " ms\n";

    std::cout << "\nTop 5 Trending Articles:\n";
    for (int i = 0; i < 5 && i < static_cast<int>(top_10.size()); ++i) {
        std::cout << "  ";
        top_10[i].print();
    }

    return 0;
}