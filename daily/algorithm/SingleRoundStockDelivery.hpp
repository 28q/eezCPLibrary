#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRoundStockDelivery.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRoundStockDelivery.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/MaxFlow.hpp"
#include <optional>
namespace eez::daily {
struct StockShippingArc {
    int from, to;
    std::uint32_t capacity;
};
// Each unit may stay or take one named directed link (no same-round forwarding).
inline std::optional<std::vector<std::uint32_t>>
single_round_stock_delivery(std::span<const std::uint32_t> p, std::span<const std::uint32_t> q,
                            std::span<const StockShippingArc> arcs) {
    using namespace transport_detail;
    check(p.size() == q.size());
    int n = size(p.size());
    if (n > (std::numeric_limits<int>::max() - 2) / 2)
        throw std::length_error("stock split graph");
    int s = 2 * n, t = s + 1;
    MaxFlow g(t + 1);
    long long supply = 0, demand = 0;
    for (int i = 0; i < n; ++i) {
        g.add_edge(s, i, p[i]);
        g.add_edge(i + n, t, q[i]);
        g.add_edge(i, i + n, p[i]);
        supply += p[i];
        demand += q[i];
    }
    std::vector<std::size_t> id;
    for (auto [u, v, c] : arcs) {
        check(u >= 0 && u < n && v >= 0 && v < n);
        id.push_back(g.add_edge(u, n + v, c));
    }
    if (supply != demand || g.flow(s, t, supply) != supply)
        return std::nullopt;
    std::vector<std::uint32_t> ans;
    for (auto i : id)
        ans.push_back(static_cast<std::uint32_t>(g.edge(i).flow));
    return ans;
}
} // namespace eez::daily
