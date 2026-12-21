#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KWayMerge.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/KWayMerge.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Compare = std::less<>>
class KWayMerge {
public:
    struct Position { std::size_t source, index; };

private:
    std::vector<std::span<const T>> sources_;
    std::vector<Position> heap_;
    Compare comp_;

    auto later() const {
        return [this](Position a, Position b) {
            if (comp_(value(b), value(a))) return true;
            if (comp_(value(a), value(b))) return false;
            return a.source > b.source;
        };
    }

public:
    // The sorted underlying arrays are borrowed; only their views are copied.
    explicit KWayMerge(std::vector<std::span<const T>> sources, Compare comp = {})
        : sources_(std::move(sources)), comp_(std::move(comp)) {
        for (std::size_t i = 0; i < sources_.size(); ++i)
            if (!sources_[i].empty()) heap_.push_back({i,0});
        std::make_heap(heap_.begin(), heap_.end(), later());
    }

    bool empty() const { return heap_.empty(); }
    std::optional<Position> top() const {
        if (empty()) return std::nullopt;
        return heap_.front();
    }
    const T& value(Position p) const { return sources_[p.source][p.index]; }

    std::optional<Position> pop() {
        if (empty()) return std::nullopt;
        std::pop_heap(heap_.begin(), heap_.end(), later());
        auto head = heap_.back();
        heap_.pop_back();
        const auto [i,j] = head;
        if (j + 1 < sources_[i].size()) {
            heap_.push_back({i,j+1});
            std::push_heap(heap_.begin(), heap_.end(), later());
        }
        return head;
    }
};
} // namespace eez::daily
