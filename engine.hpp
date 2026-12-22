// Ties the database, LRU cache, and sorters together
// while tracking cache hits and misses.

#ifndef ENGINE_HPP
#define ENGINE_HPP

#include <string>
#include <vector>
#include "models.hpp"
#include "lru_cache.hpp"
#include "feed_sorters.hpp"

class BlogFeedEngine {
private:
    const MockDatabase& db;
    LRUCache cache;

public:
    int cache_hits = 0;
    int cache_misses = 0;

    BlogFeedEngine(const MockDatabase& database, int cache_capacity = 50)
        : db(database), cache(cache_capacity) {}

    bool read_article(int article_id, Article& out_article, std::string& status) {
        // 1. Check LRU Cache first (O(1))
        if (cache.get(article_id, out_article)) {
            cache_hits++;
            status = "CACHE HIT";
            return true;
        }

        // 2. Cache miss -> fetch from slow DB and insert into cache
        cache_misses++;
        status = "CACHE MISS (DB Fetch)";
        if (db.fetch_article(article_id, out_article, true)) {
            cache.put(article_id, out_article);
            return true;
        }
        return false;
    }

    std::vector<Article> get_trending_feed(int k = 10) const {
        auto articles = db.fetch_all();
        return get_top_k_trending(articles, k);
    }

    std::vector<Article> get_stable_sorted_feed() const {
        auto articles = db.fetch_all();
        // 1. Sort by timestamp (newest first)
        merge_sort(articles, [](const Article& a, const Article& b) {
            return a.timestamp > b.timestamp;
        });
        // 2. Stably sort by views (highest first)
        merge_sort(articles, [](const Article& a, const Article& b) {
            return a.views > b.views;
        });
        return articles;
    }
};

#endif