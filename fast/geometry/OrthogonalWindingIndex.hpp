#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/OrthogonalWindingIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalWindingIndex.hpp.html
#include <algorithm>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Static index of directed, possibly nonsimple, orthogonal closed walks.
// No coordinate differences, products or sentinels: full signed 64-bit range.
class OrthogonalWindingIndex {
public:
    using Coord = std::int64_t;
    struct Point { Coord x, y; };
    enum class Fill { nonzero, even_odd };
    enum class Location { outside, boundary, inside };

private:
    using Id = std::uint32_t;
    struct Interval { Coord key, lo, hi; auto operator<=>(const Interval&) const = default; };
    struct Event { Coord x, y; int delta; auto operator<=>(const Event&) const = default; };
    struct Node { Id left = 0, right = 0; std::int64_t sum = 0; };
    std::vector<Interval> vertical_, horizontal_;
    std::vector<Coord> ys_;
    std::vector<Node> tree_{Node{}};
    std::vector<std::pair<Coord, Id>> version_;

    static void merge_intervals(std::vector<Interval>& a) {
        std::sort(a.begin(), a.end());
        std::size_t out = 0;
        for (const auto& e : a) {
            if (out && a[out-1].key == e.key && e.lo <= a[out-1].hi)
                a[out-1].hi = std::max(a[out-1].hi, e.hi);
            else a[out++] = e;
        }
        a.resize(out);
    }
    static bool covers(const std::vector<Interval>& a, Coord key, Coord value) {
        const auto it = std::upper_bound(a.begin(), a.end(), std::pair{key, value},
            [](const auto& p, const Interval& e) { return p < std::pair{e.key,e.lo}; });
        return it != a.begin() && (it-1)->key == key && value <= (it-1)->hi;
    }
    // Each x has its own version. Nodes already copied for this x can be edited in place.
    Id add(Id root, std::size_t lo, std::size_t hi, std::size_t pos,
           std::int64_t delta, std::size_t fresh) {
        if (root < fresh) {
            if (tree_.size() > std::numeric_limits<Id>::max())
                throw std::length_error("too many orthogonal winding index nodes");
            const Node old = tree_[root];
            root = static_cast<Id>(tree_.size());
            tree_.push_back(old);
        }
        tree_[root].sum += delta;
        if (hi-lo > 1) {
            const auto mid = lo+(hi-lo)/2;
            if (pos < mid) tree_[root].left = add(tree_[root].left,lo,mid,pos,delta,fresh);
            else tree_[root].right = add(tree_[root].right,mid,hi,pos,delta,fresh);
        }
        return root;
    }

public:
    explicit OrthogonalWindingIndex(std::span<const std::vector<Point>> walks) {
        std::vector<Event> events;
        for (const auto& walk : walks) {
            if (walk.empty()) continue;
            auto prev = walk.back();
            for (const auto& p : walk) {
                if (prev.x == p.x) {
                    auto [a,b] = std::minmax(prev.y,p.y);
                    vertical_.push_back({p.x,a,b});
                    if (a != b) {
                        const int sign = prev.y < p.y ? -1 : 1;
                        events.push_back({p.x,a,sign});
                        events.push_back({p.x,b,-sign});
                        ys_.push_back(a); ys_.push_back(b);
                    }
                } else if (prev.y == p.y) {
                    horizontal_.push_back({p.y,std::min(prev.x,p.x),std::max(prev.x,p.x)});
                } else throw std::invalid_argument("non-axis-aligned edge");
                prev = p;
            }
        }
        merge_intervals(vertical_); merge_intervals(horizontal_);
        std::sort(ys_.begin(),ys_.end());
        ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());
        std::sort(events.begin(),events.end());
        Id root = 0;
        for (std::size_t i = 0; i < events.size();) {
            const Coord x = events[i].x;
            const auto fresh = tree_.size();
            do {
                const Coord y = events[i].y;
                std::int64_t delta = 0;
                do { delta += events[i++].delta; }
                while (i < events.size() && events[i].x == x && events[i].y == y);
                if (delta) {
                    auto p = std::lower_bound(ys_.begin(),ys_.end(),y) - ys_.begin();
                    root = add(root,0,ys_.size(),static_cast<std::size_t>(p),delta,fresh);
                }
            } while (i < events.size() && events[i].x == x);
            if (tree_.size() != fresh) version_.push_back({x,root});
        }
    }

    // nullopt iff on an edge (including retraced and zero-length edges).
    std::optional<std::int64_t> query(Point p) const {
        if (covers(vertical_,p.x,p.y) || covers(horizontal_,p.y,p.x)) return std::nullopt;
        auto it = std::lower_bound(version_.begin(),version_.end(),p.x,
                                   [](const auto& v, Coord x) { return v.first < x; });
        if (it == version_.begin() || ys_.empty() || p.y < ys_.front() || p.y >= ys_.back()) return 0;
        const std::size_t bound = std::upper_bound(ys_.begin(),ys_.end(),p.y) - ys_.begin();
        Id root = (it-1)->second;
        std::int64_t sum = 0;
        std::size_t lo = 0, hi = ys_.size();
        while (root && bound < hi) {
            const auto mid = lo+(hi-lo)/2;
            if (bound <= mid) { hi = mid; root = tree_[root].left; }
            else { sum += tree_[tree_[root].left].sum; lo = mid; root = tree_[root].right; }
        }
        return sum + tree_[root].sum;
    }
    Location locate(Point p, Fill rule = Fill::nonzero) const {
        const auto w = query(p);
        if (!w) return Location::boundary;
        const bool inside = rule == Fill::nonzero ? *w != 0 : *w % 2 != 0;
        return inside ? Location::inside : Location::outside;
    }
};

} // namespace eez::fast
