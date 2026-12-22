#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/RectangleIntersectionComponents.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/RectangleIntersectionComponents.hpp.html
#include "../../daily/data-structure/UnionFind.hpp"
#include "../../daily/geometry/RectangleIntersectionPairs.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

enum class RectangleComponentsBackend { automatic, interval_tree, report_pairs };

struct RectangleIntersectionComponents {
    std::vector<int> component_of; // least original index in the component
    std::vector<std::pair<int, int>> forest_edges; // actual original intersecting pairs
    std::size_t component_count = 0;
    RectangleComponentsBackend backend = RectangleComponentsBackend::report_pairs;
};

namespace rectangle_components_detail {

struct Successor {
    explicit Successor(int n) : d(std::uint32_t(n)), last(n) {
        std::iota(last.begin(), last.end(), 0);
    }
    int first(int i) { return last[d.leader(i)]; }
    void erase(int i) {
        const int b = first(i + 1);
        d.merge(i, b);
        last[d.leader(i)] = b;
    }
    eez::daily::UnionFind d;
    std::vector<int> last;
};

struct Node {
    int lo, hi;
    std::vector<int> left_order, right_order;
};
struct Cluster {
    std::int64_t lo, hi;
    int first, reaches;
};

template<class Link, class Done>
void intervals(std::span<const eez::daily::IntersectionRectangle> rect,
               std::vector<int> live, bool strict, Link& link, Done& done) {
    using I = std::int64_t;
    if (live.empty() || done()) return;
    std::vector<I> ys;
    ys.reserve(live.size() * 2);
    for (int i : live) {
        ys.push_back(rect[i].yl);
        ys.push_back(rect[i].yr);
    }
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    std::vector<std::pair<int, int>> yr(rect.size());
    for (int i : live) {
        yr[i] = {
            int(std::lower_bound(ys.begin(), ys.end(), rect[i].yl) - ys.begin()),
            int(std::lower_bound(ys.begin(), ys.end(), rect[i].yr) - ys.begin()) + int(!strict)
        };
    }
    auto low_order = [&](int a, int b) {
        return std::pair{rect[a].xl, a} < std::pair{rect[b].xl, b};
    };
    auto high_order = [&](int a, int b) {
        return std::pair{rect[a].xr, a} < std::pair{rect[b].xr, b};
    };
    auto before_end = [strict](I a, I b) { return strict ? a < b : a <= b; };
    auto by_right = live;
    std::sort(live.begin(), live.end(), low_order);
    std::sort(by_right.begin(), by_right.end(), high_order);
    std::vector<Node> current, next;
    current.push_back({0, int(ys.size()) - int(strict), std::move(live), std::move(by_right)});
    std::vector<int> last_cluster(rect.size());
    std::vector<int> full;
    std::vector<Cluster> clusters;
    for (; !current.empty() && !done(); current.swap(next), next.clear()) {
        for (const auto& node : current) {
            const auto full_here = [&](int i) {
                return yr[i].first <= node.lo && node.hi <= yr[i].second;
            };
            full.clear();
            clusters.clear();
            for (int i : node.left_order) if (full_here(i)) {
                const auto& b = rect[i];
                full.push_back(i);
                if (clusters.empty() || !before_end(b.xl, clusters.back().hi)) {
                    clusters.push_back({b.xl, b.xr, i, i});
                } else {
                    auto& c = clusters.back();
                    link(c.reaches, i);
                    if (c.hi < b.xr) {
                        c.hi = b.xr;
                        c.reaches = i;
                    }
                }
            }
            if (!clusters.empty() && full.size() < node.left_order.size()) {
                int last = -1;
                for (int i : node.right_order) if (!full_here(i)) {
                    while (last + 1 < int(clusters.size())
                           && before_end(clusters[last + 1].lo, rect[i].xr)) ++last;
                    last_cluster[i] = last;
                }
                int first = 0, p = 0, witness = -1;
                Successor skip(int(clusters.size()));
                for (int i : node.left_order) if (!full_here(i)) {
                    const auto lo = rect[i].xl;
                    while (first < int(clusters.size()) && !before_end(lo, clusters[first].hi))
                        ++first;
                    while (p < int(full.size()) && rect[full[p]].xl <= lo) {
                        int j = full[p++];
                        if (witness == -1 || rect[witness].xr < rect[j].xr) witness = j;
                    }
                    const int end = last_cluster[i];
                    if (first > end) continue;
                    link(i, witness >= 0 && before_end(lo, rect[witness].xr)
                                ? witness : clusters[first].first);
                    // Gaps already consumed by another partial rectangle connect
                    // the same adjacent full clusters; no redundant edges needed.
                    for (int j = skip.first(first); j < end; j = skip.first(j)) {
                        link(i, clusters[j + 1].first);
                        skip.erase(j);
                    }
                }
            }
            if (done()) return;
            if (node.hi - node.lo <= 1 || full.size() == node.left_order.size()) continue;
            const int mid = node.lo + (node.hi - node.lo) / 2;
            Node a{node.lo, mid, {}, {}}, b{mid, node.hi, {}, {}};
            auto distribute = [&](const std::vector<int>& order, auto& left, auto& right) {
                for (int i : order) if (!full_here(i)) {
                    if (yr[i].first < mid) left.push_back(i);
                    if (mid < yr[i].second) right.push_back(i);
                }
            };
            distribute(node.left_order, a.left_order, b.left_order);
            distribute(node.right_order, a.right_order, b.right_order);
            if (!a.left_order.empty()) next.push_back(std::move(a));
            if (!b.left_order.empty()) next.push_back(std::move(b));
        }
    }
}

} // namespace rectangle_components_detail

// Components of the implicit intersection graph. The bounded reporting path
// never stores all edges. In automatic mode, 0 means the standard linear budget.
inline RectangleIntersectionComponents rectangle_intersection_components(
    std::span<const eez::daily::IntersectionRectangle> rect,
    eez::daily::RectangleIntersectionMode mode = eez::daily::RectangleIntersectionMode::closed,
    RectangleComponentsBackend backend = RectangleComponentsBackend::automatic,
    std::size_t report_budget = 0
) {
    using Mode = eez::daily::RectangleIntersectionMode;
    using Backend = RectangleComponentsBackend;
    if (mode != Mode::closed && mode != Mode::positive_area)
        throw std::invalid_argument("invalid rectangle intersection mode");
    if (backend != Backend::automatic && backend != Backend::interval_tree
                                      && backend != Backend::report_pairs)
        throw std::invalid_argument("invalid rectangle components backend");
    if (rect.size() > std::size_t(std::numeric_limits<std::int32_t>::max()) / 2)
        throw std::length_error("too many rectangle endpoints");
    const bool strict = mode == Mode::positive_area;
    std::vector<int> live;
    for (int i = 0; i < int(rect.size()); ++i) {
        const auto& b = rect[i];
        if (b.xl > b.xr || b.yl > b.yr) throw std::invalid_argument("inverted rectangle");
        if (!strict || (b.xl < b.xr && b.yl < b.yr)) live.push_back(i);
    }
    RectangleIntersectionComponents out;
    eez::daily::UnionFind d(std::uint32_t(rect.size()));
    auto link = [&](int a, int b) {
        if (d.merge(a, b)) out.forest_edges.emplace_back(std::min(a, b), std::max(a, b));
    };
    const std::size_t needed = live.empty() ? 0 : live.size() - 1;
    auto done = [&] { return out.forest_edges.size() == needed; };
    bool clipped = false;
    if (!done() && backend != Backend::interval_tree) {
        if (report_budget == 0) {
            constexpr auto lim = std::numeric_limits<std::size_t>::max();
            report_budget = std::max(std::size_t(1024),
                live.size() > lim / 8 ? lim : live.size() * 8);
        }
        std::size_t seen = 0;
        eez::daily::enumerate_rectangle_intersections(rect, [&](std::size_t a, std::size_t b) {
            if (backend == Backend::automatic && seen == report_budget) {
                clipped = true;
                return false;
            }
            if (backend == Backend::automatic) ++seen;
            link(int(a), int(b));
            return !done();
        }, mode);
    }
    if (clipped || backend == Backend::interval_tree) {
        out.backend = Backend::interval_tree;
        rectangle_components_detail::intervals(rect, std::move(live), strict, link, done);
    }
    out.component_count = d.component_count();
    out.component_of.resize(rect.size());
    std::vector<int> least(rect.size(), -1);
    for (int i = 0; i < int(rect.size()); ++i) {
        const int r = d.leader(i);
        if (least[r] == -1) least[r] = i;
        out.component_of[i] = least[r];
    }
    return out;
}

} // namespace eez::fast
