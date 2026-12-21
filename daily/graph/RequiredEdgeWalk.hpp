#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/RequiredEdgeWalk.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/RequiredEdgeWalk.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct RequiredWalkEdge {
    int from, to;
    long long cost;
    bool reversible = false; // Reverse traversal has the same cost.
};
struct RequiredWalkStep { std::size_t index; bool reversed; };
struct RequiredEdgeWalk { long long cost; std::vector<RequiredWalkStep> service; };

// distance(u,v) returns an optional nonnegative shortest-walk cost (or nullopt).
// Each request must be serviced by a distinct traversal, even for repeated requests.
template<class Distance>
std::optional<RequiredEdgeWalk> minimum_required_edge_walk(
    int source, int target, std::span<const RequiredWalkEdge> required, Distance distance) {
    using U = unsigned long long;
    constexpr U large = static_cast<U>(std::numeric_limits<long long>::max()) + 1;
    constexpr U none = std::numeric_limits<U>::max();
    auto add = [](U a, U b) -> U {
        if (a == none || b == none) return none;
        return b >= large - a ? large : a + b;
    };
    auto link = [&](int u,int v) -> U {
        const std::optional<long long> w = distance(u,v);
        if (!w) return none;
        if (*w < 0) throw std::invalid_argument("negative connecting distance");
        return static_cast<U>(*w);
    };
    if (required.size() > 16) throw std::length_error("at most 16 required edge requests");
    if (required.empty()) {
        const auto d = link(source,target);
        return d == none ? std::nullopt : std::optional{RequiredEdgeWalk{static_cast<long long>(d),{}}};
    }
    struct Option { int from, to; U cost; unsigned bit; bool reversed; };
    std::vector<Option> options;
    for (std::size_t i = 0; i < required.size(); ++i) {
        auto [u,v,w,rev] = required[i];
        if (w < 0) throw std::invalid_argument("negative required edge cost");
        options.push_back({u,v,static_cast<U>(w),1u<<i,false});
        if (rev && u != v) options.push_back({v,u,static_cast<U>(w),1u<<i,true});
    }
    const std::size_t q = options.size();
    std::vector<U> links(q*q,none), tail(q);
    const unsigned full = (1u<<required.size())-1;
    std::vector<U> dp((full+1)*q,none);
    std::vector<int> prev(dp.size(),-1);
    for (std::size_t i = 0; i < q; ++i) {
        const auto a = options[i];
        dp[a.bit*q+i] = add(link(source,a.from),a.cost);
        tail[i] = link(a.to,target);
        for (std::size_t j = 0; j < q; ++j) {
            const auto b = options[j];
            if (a.bit != b.bit) links[i*q+j] = add(link(a.to,b.from),b.cost);
        }
    }
    for (unsigned mask = 1; mask < full; ++mask) for (std::size_t i = 0; i < q; ++i) {
        const U d = dp[mask*q+i];
        if (d == none) continue;
        for (std::size_t j = 0; j < q; ++j) if (!(mask&options[j].bit)) {
            const auto id = (mask|options[j].bit)*q+j;
            const U next = add(d,links[i*q+j]);
            if (next < dp[id]) { dp[id] = next; prev[id] = static_cast<int>(i); }
        }
    }
    U best = none;
    int end = -1;
    for (std::size_t i = 0; i < q; ++i) {
        const U cost = add(dp[full*q+i],tail[i]);
        if (cost < best) { best = cost; end = static_cast<int>(i); }
    }
    if (best == none) return std::nullopt;
    if (best == large) throw std::overflow_error("minimum required edge walk cost overflow");
    RequiredEdgeWalk result{static_cast<long long>(best),{}};
    for (unsigned mask = full; end >= 0;) {
        const auto opt = options[end];
        std::size_t index = 0;
        while ((1u<<index) != opt.bit) ++index;
        result.service.push_back({index,opt.reversed});
        const int p = prev[mask*q+end];
        mask ^= opt.bit;
        end = p;
    }
    std::reverse(result.service.begin(),result.service.end());
    return result;
}

} // namespace eez::daily
