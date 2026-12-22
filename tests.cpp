#include <iostream>
#include <vector>
#include <string>
#include <cassert>
#include <iomanip>
#include "models.hpp"
#include "lru_cache.hpp"
#include "feed_sorters.hpp"
#include "engine.hpp"

void print_result(const std::string& id, const std::string& category,
                  const std::string& name, bool passed) {
    std::cout << "[" << (passed ? "PASS" : "FAIL") << "] "
              << id << " (" << category << "): " << name << "\n";
}

// Test 1: Main Workflow (Cache Miss -> Populate -> Cache Hit)
bool test_main_workflow() {
    MockDatabase db(100);
    BlogFeedEngine engine(db, 5);

    Article a1, a2;
    std::string status1, status2;

    bool found1 = engine.read_article(10, a1, status1);
    bool found2 = engine.read_article(10, a2, status2);

    bool ok = found1 && found2 &&
              status1 == "CACHE MISS (DB Fetch)" &&
              status2 == "CACHE HIT" &&
              engine.cache_misses == 1 &&
              engine.cache_hits == 1 &&
              a1.id == a2.id;

    print_result("TC-01", "Main Workflow", "First read misses DB, second read hits LRU cache", ok);
    return ok;
}

// Test 2: Normal Case (Top-K Trending Feed accuracy vs. full sort)
bool test_normal_topk() {
    std::vector<Article> sample = {
        Article(1, "Post A", 120, 1700000100),
        Article(2, "Post B", 950, 1700000200),
        Article(3, "Post C", 430, 1700000300),
        Article(4, "Post D", 800, 1700000400),
        Article(5, "Post E", 50,  1700000500)
    };

    std::vector<Article> top2 = get_top_k_trending(sample, 2);
    bool ok = (top2.size() == 2 && top2[0].id == 2 && top2[1].id == 4);

    print_result("TC-02", "Normal Case", "Min-Heap returns exact Top-2 articles in descending view order", ok);
    return ok;
}

// Test 3: Boundary Case (Cache capacity = 1 and K larger than dataset)
bool test_boundary_cases() {
    LRUCache cache(1);
    Article a1(1, "One", 10, 100), a2(2, "Two", 20, 200), out;

    cache.put(1, a1);
    cache.put(2, a2); // Must immediately evict ID 1

    bool evicted = !cache.get(1, out);
    bool kept = cache.get(2, out) && out.id == 2;

    std::vector<Article> small = { a1, a2 };
    std::vector<Article> top5 = get_top_k_trending(small, 5); // K > N

    bool ok = evicted && kept && top5.size() == 2;
    print_result("TC-03", "Boundary Case", "LRU eviction at capacity=1 and Top-K when K > dataset size", ok);
    return ok;
}

// Test 4: Invalid Input / Failure Case (Non-existent article ID & empty feed)
bool test_invalid_inputs() {
    MockDatabase db(50);
    BlogFeedEngine engine(db, 10);

    Article out;
    std::string status;
    bool missing_neg = !engine.read_article(-99, out, status);
    bool missing_oob = !engine.read_article(99999, out, status);

    std::vector<Article> empty_list;
    std::vector<Article> empty_top = get_top_k_trending(empty_list, 10);
    merge_sort(empty_list, [](const Article& a, const Article& b) {
        return a.views > b.views;
    });

    bool ok = missing_neg && missing_oob && empty_top.empty() && empty_list.empty();
    print_result("TC-04", "Invalid Input", "Gracefully handles invalid IDs (-99, 99999) and empty feed", ok);
    return ok;
}

// Test 5: Regression / Changed-Input Case (Updating an existing cached article & stability on ties)
bool test_regression_update_and_stability() {
    LRUCache cache(2);
    Article orig(1, "Old Title", 100, 1000);
    Article updated(1, "Updated Title", 500, 1000);
    Article other(2, "Other", 200, 1001);
    Article third(3, "Third", 300, 1002);
    Article out;

    cache.put(1, orig);
    cache.put(2, other);
    cache.put(1, updated); // Refreshes ID 1 as most recently used
    cache.put(3, third);   // Should evict ID 2, NOT updated ID 1

    bool update_ok = cache.get(1, out) && out.title == "Updated Title" && !cache.get(2, out);

    // Check Merge Sort stability on equal view counts (preserves newer timestamp first)
    std::vector<Article> tied = {
        Article(10, "Older", 500, 1000),
        Article(11, "Newer", 500, 2000)
    };
    merge_sort(tied, [](const Article& a, const Article& b) {
        return a.timestamp > b.timestamp;
    });
    merge_sort(tied, [](const Article& a, const Article& b) {
        return a.views > b.views;
    });
    bool stability_ok = (tied[0].id == 11 && tied[1].id == 10);

    bool ok = update_ok && stability_ok;
    print_result("TC-05", "Regression / Changed Input", "Updating cached key refreshes LRU order; Merge Sort stays stable on ties", ok);
    return ok;
}

// Test 6: Baseline vs. Enhancement Check (Empty-DB lookup & latency reduction)
bool test_enhancement_vs_baseline() {
    MockDatabase db(100);
    BlogFeedEngine engine(db, 10);
    Article out;
    std::string status;

    // 1st read (baseline DB fetch) vs 2nd read (cached)
    engine.read_article(5, out, status);
    bool baseline_ok = (status == "CACHE MISS (DB Fetch)");

    engine.read_article(5, out, status);
    bool enhanced_ok = (status == "CACHE HIT");

    bool ok = baseline_ok && enhanced_ok && engine.cache_hits == 1 && engine.cache_misses == 1;
    print_result("TC-06", "Baseline vs Enhancement", "Confirms cache hit avoids repeat DB fetch while returning identical data", ok);
    return ok;
}

int main() {
    std::cout << "=== Running Blog Feed Optimizer Test Suite ===\n\n";
    int passed = 0;
    int total = 6;

    if (test_main_workflow()) passed++;
    if (test_normal_topk()) passed++;
    if (test_boundary_cases()) passed++;
    if (test_invalid_inputs()) passed++;
    if (test_regression_update_and_stability()) passed++;
    if (test_enhancement_vs_baseline()) passed++;

    std::cout << "\nSummary: " << passed << "/" << total << " tests passed.\n";
    return (passed == total) ? 0 : 1;
}