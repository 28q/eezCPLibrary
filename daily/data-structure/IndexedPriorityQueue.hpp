#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IndexedPriorityQueue.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedPriorityQueue.hpp.html
#include <cassert>
#include <cstddef>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Compare = std::less<T>>
class IndexedPriorityQueue {
    static constexpr auto missing = std::size_t(-1);
    std::vector<std::optional<T>> key_;
    std::vector<std::size_t> heap_, pos_;
    [[no_unique_address]] Compare less_;

    bool earlier(std::size_t a, std::size_t b) const {
        a = heap_[a]; b = heap_[b];
        if (less_(*key_[a], *key_[b])) return true;
        return !less_(*key_[b], *key_[a]) && a < b;
    }

    void swap_at(std::size_t a, std::size_t b) {
        std::swap(heap_[a], heap_[b]);
        pos_[heap_[a]] = a;
        pos_[heap_[b]] = b;
    }

    void fix(std::size_t i) {
        if (i && earlier(i, (i - 1) / 2)) {
            do {
                auto p = (i - 1) / 2;
                swap_at(p, i);
                i = p;
            } while (i && earlier(i, (i - 1) / 2));
        } else {
            while (i < heap_.size() / 2) {
                auto c = 2 * i + 1;
                if (c + 1 < heap_.size() && earlier(c + 1, c)) ++c;
                if (!earlier(c, i)) break;
                swap_at(i, c);
                i = c;
            }
        }
    }

public:
    explicit IndexedPriorityQueue(std::size_t n, Compare cmp = Compare{})
        : key_(n), pos_(n, missing), less_(std::move(cmp)) { heap_.reserve(n); }

    std::size_t size() const { return heap_.size(); }
    bool empty() const { return heap_.empty(); }
    const std::optional<T>& get(std::size_t id) const { return key_.at(id); }
    bool contains(std::size_t id) const { return get(id).has_value(); }

    void set(std::size_t id, T value) {
        key_.at(id) = std::move(value);
        if (pos_[id] == missing) {
            pos_[id] = heap_.size();
            heap_.push_back(id);
        }
        fix(pos_[id]);
    }

    bool erase(std::size_t id) {
        if (!contains(id)) return false;
        auto i = pos_[id];
        swap_at(i, heap_.size() - 1);
        heap_.pop_back();
        pos_[id] = missing;
        key_[id].reset();
        if (i < heap_.size()) fix(i);
        return true;
    }

    std::size_t top_id() const {
        assert(!empty());
        return heap_.front();
    }

    std::pair<std::size_t, T> pop() {
        const auto id = top_id();
        T value = std::move(*key_[id]);
        erase(id);
        return {id, std::move(value)};
    }
};

} // namespace eez::daily
