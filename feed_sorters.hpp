// Contains your custom Min-Heap (for $O(N \log K)$ Top-K trending)
// and a custom Merge Sort (for stable $O(N \log N)$ multi-criteria sorting).

#ifndef FEED_SORTERS_HPP
#define FEED_SORTERS_HPP

#include <vector>
#include <algorithm>
#include <functional>
#include "models.hpp"

class MinHeap {
private:
    std::vector<Article> heap;

    void sift_up(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (heap[idx].views < heap[parent].views) {
                std::swap(heap[idx], heap[parent]);
                idx = parent;
            } else {
                break;
            }
        }
    }

    void sift_down(int idx) {
        int size = static_cast<int>(heap.size());
        while (true) {
            int smallest = idx;
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;

            if (left < size && heap[left].views < heap[smallest].views) {
                smallest = left;
            }
            if (right < size && heap[right].views < heap[smallest].views) {
                smallest = right;
            }

            if (smallest != idx) {
                std::swap(heap[idx], heap[smallest]);
                idx = smallest;
            } else {
                break;
            }
        }
    }

public:
    void push(const Article& art) {
        heap.push_back(art);
        sift_up(static_cast<int>(heap.size()) - 1);
    }

    Article pop() {
        Article root = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            sift_down(0);
        }
        return root;
    }

    const Article& peek() const { return heap[0]; }
    int size() const { return static_cast<int>(heap.size()); }
    bool empty() const { return heap.empty(); }
};

inline std::vector<Article> get_top_k_trending(const std::vector<Article>& articles, int k = 10) {
    MinHeap min_heap;
    for (const auto& art : articles) {
        if (min_heap.size() < k) {
            min_heap.push(art);
        } else if (art.views > min_heap.peek().views) {
            min_heap.pop();
            min_heap.push(art);
        }
    }

    std::vector<Article> top_k;
    top_k.reserve(min_heap.size());
    while (!min_heap.empty()) {
        top_k.push_back(min_heap.pop());
    }
    std::reverse(top_k.begin(), top_k.end()); // Highest views first
    return top_k;
}

inline void merge(std::vector<Article>& arr, int left, int mid, int right,
                  const std::function<bool(const Article&, const Article&)>& compare) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    std::vector<Article> L(n1), R(n2);
    for (int i = 0; i < n1; ++i) L[i] = arr[left + i];
    for (int j = 0; j < n2; ++j) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        // compare returns true if left should come before right (preserving stability on ties)
        if (!compare(R[j], L[i])) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

inline void merge_sort_helper(std::vector<Article>& arr, int left, int right,
                              const std::function<bool(const Article&, const Article&)>& compare) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    merge_sort_helper(arr, left, mid, compare);
    merge_sort_helper(arr, mid + 1, right, compare);
    merge(arr, left, mid, right, compare);
}

inline void merge_sort(std::vector<Article>& arr,
                       const std::function<bool(const Article&, const Article&)>& compare) {
    if (arr.size() <= 1) return;
    merge_sort_helper(arr, 0, static_cast<int>(arr.size()) - 1, compare);
}

#endif