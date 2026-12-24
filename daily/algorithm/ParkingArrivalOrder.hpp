#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParkingArrivalOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParkingArrivalOrder.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
// A car takes the first empty circular slot at or clockwise after its preferred slot.
inline std::optional<std::vector<int>> parking_arrival_order(std::span<const int> home,
                                                             std::span<const int> parked) {
    using namespace transport_detail;
    const int n = size(parked.size()), m = size(home.size());
    check(m <= n);
    if (n > std::numeric_limits<int>::max() / 2)
        throw std::length_error("parking segment tree");
    std::vector<int> slot(m, -1), empty(std::size_t(n) + 1);
    for (int i = 0; i < m; ++i)
        check(0 <= home[i] && home[i] < n);
    for (int i = 0; i < n; ++i) {
        int id = parked[i];
        empty[i + 1] = empty[i] + (id == -1);
        if (id != -1) {
            check(0 <= id && id < m && slot[id] < 0);
            slot[id] = i;
        }
    }
    if (std::find(slot.begin(), slot.end(), -1) != slot.end())
        return std::nullopt;
    std::vector<std::vector<int>> g(2 * n);
    std::vector<int> deg(2 * n);
    auto edge = [&](int x, int y) {
        g[x].push_back(y);
        ++deg[y];
    };
    for (int i = 1; i < n; ++i) {
        edge(2 * i, i);
        edge(2 * i + 1, i);
    }
    auto prior = [&](int l, int r, int v) {
        if (empty[l] != empty[r])
            return false;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1)
                edge(l++, v);
            if (r & 1)
                edge(--r, v);
        }
        return true;
    };
    for (int id = 0; id < m; ++id) {
        int h = home[id], s = slot[id];
        bool ok = h <= s ? prior(h, s, s + n) : (prior(h, n, s + n) && prior(0, s, s + n));
        if (!ok)
            return std::nullopt;
    }
    std::vector<int> todo, order;
    for (int v = 1; v < 2 * n; ++v)
        if (!deg[v])
            todo.push_back(v);
    for (std::size_t i = 0; i < todo.size(); ++i) {
        int u = todo[i];
        if (u >= n && parked[u - n] != -1)
            order.push_back(parked[u - n]);
        for (int v : g[u])
            if (--deg[v] == 0)
                todo.push_back(v);
    }
    if (order.size() != home.size())
        return std::nullopt;
    return order;
}
} // namespace eez::daily
