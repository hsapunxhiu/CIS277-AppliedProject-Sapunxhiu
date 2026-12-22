// This defines the Article struct and simulates a bloated
// database of 10,000 articles using <random> and <thread>
// for the artificial query delay.

#ifndef MODELS_HPP
#define MODELS_HPP

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <random>
#include <thread>
#include <chrono>

struct Article {
    int id;
    std::string title;
    int views;
    long timestamp; // Higher = newer

    Article() : id(0), title(""), views(0), timestamp(0) {}
    Article(int id, std::string title, int views, long timestamp)
        : id(id), title(std::move(title)), views(views), timestamp(timestamp) {}

    void print() const {
        std::cout << "[ID:" << id << " | Views:" << views
                  << " | Time:" << timestamp << "] " << title << "\n";
    }
};

class MockDatabase {
private:
    std::unordered_map<int, Article> storage;
    std::vector<Article> all_articles;

public:
    MockDatabase(int num_articles = 10000) {
        std::vector<std::string> topics = {
            "DSA", "Web Dev", "AI", "Databases", "Cloud", "Security", "Systems"
        };

        std::mt19937 rng(42); // Fixed seed for reproducible benchmarks
        std::uniform_int_distribution<int> topic_dist(0, topics.size() - 1);
        std::uniform_real_distribution<double> viral_chance(0.0, 1.0);
        std::uniform_int_distribution<int> normal_views(10, 50000);
        std::uniform_int_distribution<int> viral_views(50000, 500000);
        std::uniform_int_distribution<long> time_dist(1700000000, 1730000000);

        all_articles.reserve(num_articles);

        for (int i = 1; i <= num_articles; ++i) {
            std::string title = topics[topic_dist(rng)] + " Deep Dive #" + std::to_string(i);
            int views = (viral_chance(rng) > 0.05) ? normal_views(rng) : viral_views(rng);
            long timestamp = time_dist(rng);

            Article art(i, title, views, timestamp);
            storage[i] = art;
            all_articles.push_back(art);
        }
    }

    bool fetch_article(int article_id, Article& out_article, bool simulate_delay = true) const {
        if (simulate_delay) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10)); // 10ms slow DB query
        }
        auto it = storage.find(article_id);
        if (it != storage.end()) {
            out_article = it->second;
            return true;
        }
        return false;
    }

    std::vector<Article> fetch_all() const {
        return all_articles; // Returns a copy so sorters don't mutate the DB
    }
};

#endif