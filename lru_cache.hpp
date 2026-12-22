// This implements a $O(1)$ LRU Cache using raw pointers for the
// Doubly Linked List and std::unordered_map for Hashing. It also
// includes a destructor (~LRUCache) to properly free memory and avoid leaks.

#ifndef LRU_CACHE_HPP
#define LRU_CACHE_HPP

#include <unordered_map>
#include "models.hpp"

struct CacheNode {
    int key;
    Article value;
    CacheNode* prev;
    CacheNode* next;

    CacheNode() : key(-1), prev(nullptr), next(nullptr) {}
    CacheNode(int k, const Article& v) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

class LRUCache {
private:
    int capacity;
    std::unordered_map<int, CacheNode*> cache;
    CacheNode* head; // Dummy head (Most Recently Used side)
    CacheNode* tail; // Dummy tail (Least Recently Used side)

    void remove_node(CacheNode* node) {
        CacheNode* prev_node = node->prev;
        CacheNode* next_node = node->next;
        prev_node->next = next_node;
        next_node->prev = prev_node;
    }

    void add_to_front(CacheNode* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

public:
    LRUCache(int cap) : capacity(cap) {
        head = new CacheNode();
        tail = new CacheNode();
        head->next = tail;
        tail->prev = head;
    }

    ~LRUCache() {
        CacheNode* curr = head;
        while (curr != nullptr) {
            CacheNode* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    bool get(int key, Article& out_article) {
        auto it = cache.find(key);
        if (it == cache.end()) {
            return false;
        }
        CacheNode* node = it->second;
        remove_node(node);
        add_to_front(node);
        out_article = node->value;
        return true;
    }

    void put(int key, const Article& value) {
        auto it = cache.find(key);
        if (it != cache.end()) {
            CacheNode* existing = it->second;
            existing->value = value;
            remove_node(existing);
            add_to_front(existing);
            return;
        }

        CacheNode* new_node = new CacheNode(key, value);
        cache[key] = new_node;
        add_to_front(new_node);

        if (static_cast<int>(cache.size()) > capacity) {
            CacheNode* lru_node = tail->prev;
            remove_node(lru_node);
            cache.erase(lru_node->key);
            delete lru_node;
        }
    }
};

#endif