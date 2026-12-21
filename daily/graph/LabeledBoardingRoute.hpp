#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/LabeledBoardingRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/LabeledBoardingRoute.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct LabeledRideArc { int from, to; long long label, cost; };
struct RouteBoarding { int vertex; long long label; std::size_t first_arc; };
struct LabeledBoardingRoute {
    long long cost;
    std::vector<std::size_t> arc_ids;
    std::vector<RouteBoarding> boardings;
};

// boarding(vertex,label) gives a nonnegative fare, or nullopt to forbid boarding.
template<class Boarding>
std::optional<LabeledBoardingRoute> minimum_labeled_boarding_route(
    int n,std::span<const LabeledRideArc> rides,int source,int target,Boarding boarding) {
    if (n < 0) throw std::invalid_argument("negative boarding graph size");
    auto check = [&](int v) {
        if (v < 0 || v >= n) throw std::out_of_range("boarding graph endpoint");
    };
    check(source); check(target);
    using State = std::pair<int,long long>;
    std::vector<State> states;
    if (rides.size() > states.max_size()/2) throw std::length_error("too many ride arcs");
    states.reserve(2*rides.size());
    for (auto [u,v,c,w] : rides) {
        check(u); check(v);
        if (w < 0) throw std::invalid_argument("negative ride cost");
        states.emplace_back(u,c); states.emplace_back(v,c);
    }
    std::sort(states.begin(),states.end());
    states.erase(std::unique(states.begin(),states.end()),states.end());
    if (states.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()-n))
        throw std::length_error("too many boarding states");
    struct Arc { int to; long long cost; std::size_t id; };
    std::vector<std::vector<Arc>> graph(n+states.size());
    const auto sentinel = rides.size();
    auto state = [&](int v,long long c) {
        return n+static_cast<int>(std::lower_bound(states.begin(),states.end(),State{v,c})-states.begin());
    };
    for (std::size_t i = 0; i < rides.size(); ++i) {
        const auto [u,v,c,w] = rides[i];
        graph[state(u,c)].push_back({state(v,c),w,i});
    }
    for (std::size_t i = 0; i < states.size(); ++i) {
        const int s = n+static_cast<int>(i);
        auto [v,c] = states[i];
        graph[s].push_back({v,0,sentinel}); // alighting is always allowed and free
        const std::optional<long long> fare = boarding(v,c);
        if (fare) {
            if (*fare < 0) throw std::invalid_argument("negative boarding fare");
            graph[v].push_back({s,*fare,sentinel});
        }
    }

    using U = unsigned long long;
    using Item = std::pair<U,int>;
    constexpr U large = static_cast<U>(std::numeric_limits<long long>::max())+1;
    constexpr U none = std::numeric_limits<U>::max();
    std::vector<U> dist(graph.size(),none);
    std::vector<int> parent(graph.size(),-1);
    std::vector<std::size_t> via(graph.size(),sentinel);
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
    dist[source] = 0; q.emplace(0,source);
    while (!q.empty()) {
        auto [d,u] = q.top(); q.pop();
        if (dist[u] != d) continue;
        if (u == target) break;
        for (auto [v,w,id] : graph[u]) {
            const U dw = static_cast<U>(w) >= large-d ? large : d+static_cast<U>(w);
            if (dw < dist[v]) {
                dist[v] = dw; parent[v] = u; via[v] = id; q.emplace(dw,v);
            }
        }
    }
    if (dist[target] == none) return std::nullopt;
    if (dist[target] == large) throw std::overflow_error("minimum boarding route cost overflow");
    LabeledBoardingRoute result{static_cast<long long>(dist[target]),{},{}};
    for (int u = target; u != source; u = parent[u]) {
        const int p = parent[u];
        if (via[u] != sentinel) result.arc_ids.push_back(via[u]);
        else if (p < n && u >= n)
            result.boardings.push_back({p,states[u-n].second,result.arc_ids.size()});
    }
    for (auto& b : result.boardings) b.first_arc = result.arc_ids.size()-b.first_arc;
    std::reverse(result.arc_ids.begin(),result.arc_ids.end());
    std::reverse(result.boardings.begin(),result.boardings.end());
    return result;
}

} // namespace eez::daily
