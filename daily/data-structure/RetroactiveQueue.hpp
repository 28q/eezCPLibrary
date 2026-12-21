#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RetroactiveQueue.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RetroactiveQueue.hpp.html
#include <algorithm>
#include <cstddef>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
class RetroactiveQueue {
public:
    enum class Event { empty, enqueue, dequeue };

private:
    struct Summary {
        std::size_t pushes = 0, pops = 0, need = 0;
    };
    std::size_t n_, base_ = 1;
    std::vector<std::optional<T>> values_;
    std::vector<Summary> tree_;

    static Summary join(Summary a, Summary b) {
        // Apart from a's own requirements, the queue after a must have b.need items.
        const auto want = a.pops + b.need;
        return {a.pushes + b.pushes, a.pops + b.pops,
                std::max(a.need, want > a.pushes ? want - a.pushes : 0)};
    }
    void edit(std::size_t i, Summary s) {
        auto p = base_ + i;
        tree_[p] = s;
        while ((p /= 2) != 0) tree_[p] = join(tree_[2*p], tree_[2*p+1]);
    }
    Summary prefix(std::size_t t) const {
        if (t > n_) throw std::out_of_range("queue prefix");
        Summary left, right;
        for (auto l = base_, r = base_ + t; l < r; l /= 2, r /= 2) {
            if (l % 2 != 0) left = join(left, tree_[l++]);
            if (r % 2 != 0) right = join(tree_[--r], right);
        }
        return join(left, right);
    }
    std::size_t select_event(std::size_t k, bool push) const {
        std::size_t p = 1;
        while (p < base_) {
            p *= 2;
            const auto left = push ? tree_[p].pushes : tree_[p].pops;
            if (k >= left) {
                k -= left;
                ++p;
            }
        }
        return p - base_;
    }

public:
    explicit RetroactiveQueue(std::size_t slots) : n_(slots), values_(slots) {
        while (base_ < n_) {
            if (base_ > tree_.max_size()/2) throw std::length_error("queue slots");
            base_ *= 2;
        }
        if (base_ > tree_.max_size()/2) throw std::length_error("queue slots");
        tree_.resize(2*base_);
    }

    std::size_t slots() const { return n_; }
    Event event(std::size_t i) const {
        if (i >= n_) throw std::out_of_range("queue slot");
        const auto s = tree_[base_+i];
        return s.pushes ? Event::enqueue : s.pops ? Event::dequeue : Event::empty;
    }
    const T* pushed_value(std::size_t i) const {
        return event(i) == Event::enqueue ? std::addressof(*values_[i]) : nullptr;
    }

    template<class... Args>
    bool emplace_enqueue(std::size_t i, Args&&... args) {
        if (event(i) != Event::empty) return false;
        values_[i].emplace(std::forward<Args>(args)...);
        edit(i, {1, 0, 0});
        return true;
    }
    bool insert_dequeue(std::size_t i) {
        if (event(i) != Event::empty) return false;
        edit(i, {0, 1, 1});
        if (!tree_[1].need) return true;
        edit(i, {});
        return false;
    }
    bool erase(std::size_t i) {
        const auto e = event(i);
        if (e == Event::empty) return false;
        edit(i, {});
        if (tree_[1].need) {
            edit(i, {1, 0, 0});  // Removing a dequeue can never increase need.
            return false;
        }
        values_[i].reset();
        return true;
    }

    std::optional<std::size_t> matching_slot(std::size_t i) const {
        const auto e = event(i);
        if (e == Event::empty) return std::nullopt;
        const auto s = prefix(i);
        if (e == Event::dequeue) return select_event(s.pops, true);
        if (s.pushes >= tree_[1].pops) return std::nullopt;
        return select_event(s.pushes, false);
    }

    std::size_t size(std::size_t t) const {
        const auto s = prefix(t);
        return s.pushes - s.pops;
    }
    std::optional<std::size_t> kth_slot(std::size_t t, std::size_t k) const {
        const auto s = prefix(t);
        if (k >= s.pushes - s.pops) return std::nullopt;
        return select_event(s.pops + k, true);
    }
    std::optional<std::size_t> front_slot(std::size_t t) const { return kth_slot(t, 0); }
    std::optional<std::size_t> back_slot(std::size_t t) const {
        const auto s = prefix(t);
        if (s.pushes == s.pops) return std::nullopt;
        return select_event(s.pushes - 1, true);
    }
};

}  // namespace eez::daily
