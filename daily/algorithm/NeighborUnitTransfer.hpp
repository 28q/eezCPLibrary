#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborUnitTransfer.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborUnitTransfer.hpp.html
#include "../graph/detail/WideGraphSum.hpp"
#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

namespace eez::daily {

enum class NeighborUnitTopology { path, cycle };
enum class NeighborUnitDomain { signed_unrestricted, nonnegative_stock };

// Nonnegative count: hi * 2^64 + lo, independent of compiler integer extensions.
struct NeighborUnitCount {
    std::uint64_t hi = 0, lo = 0;
    bool operator==(const NeighborUnitCount&) const = default;
    std::string decimal() const {
        if (!hi) return std::to_string(lo);
        std::array<std::uint32_t, 4> a{std::uint32_t(hi>>32), std::uint32_t(hi),
                                       std::uint32_t(lo>>32), std::uint32_t(lo)};
        std::string out;
        bool more;
        do {
            more = false;
            std::uint64_t rem = 0;
            for (auto& x : a) {
                const auto cur = (rem<<32) | x;
                x = std::uint32_t(cur / 10);
                rem = cur % 10;
                more |= x != 0;
            }
            out.push_back(char('0' + rem));
        } while (more);
        std::reverse(out.begin(), out.end());
        return out;
    }
};

struct NeighborUnitBatch {
    std::size_t edge, from, to;  // edge i joins i to i+1 (mod N on a cycle)
    NeighborUnitCount units;    // transfer one unit this many times
};
struct NeighborUnitTransferPlan {
    NeighborUnitCount count;
    std::vector<NeighborUnitBatch> batches;  // stock-safe order when the inputs are nonnegative
};

namespace neighbor_unit_detail {
using W = wide_graph_detail::WideSum;
inline W negative(W x) {
    // All internal values have magnitude below 2^126 by the length limit.
    x.hi = -x.hi - (x.lo != 0);
    x.lo = std::uint64_t{0} - x.lo;
    return x;
}
inline W magnitude(W x) { return x.hi < 0 ? negative(x) : x; }
inline NeighborUnitCount nonnegative(W x) { return {std::uint64_t(x.hi), x.lo}; }

template<bool Witness, class P, class Q>
std::optional<NeighborUnitTransferPlan> solve(
        const P& p, const Q& q, NeighborUnitTopology topology, NeighborUnitDomain domain) {
    using A = std::remove_cvref_t<decltype(p[0])>;
    using B = std::remove_cvref_t<decltype(q[0])>;
    static_assert(std::signed_integral<A> && std::signed_integral<B>
                  && std::numeric_limits<A>::digits <= 63 && std::numeric_limits<B>::digits <= 63);
    const std::size_t n = p.size();
    if (n != q.size()) return std::nullopt;
    if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))
        throw std::length_error("NeighborUnitTransfer: length exceeds INT32_MAX");
    NeighborUnitTransferPlan result;
    if (!n) return result;

    const bool cycle = topology == NeighborUnitTopology::cycle;
    const auto edges = cycle ? n : n - 1;
    std::vector<W> flow;
    if (Witness || cycle) flow.reserve(edges);
    W sum, cost;
    for (std::size_t i = 0; i < n; ++i) {
        const std::int64_t a = p[i], b = q[i];
        if (domain == NeighborUnitDomain::nonnegative_stock && (a < 0 || b < 0)) return std::nullopt;
        sum = sum + W(a) + negative(W(b));
        if (i < edges) {
            if (Witness || cycle) flow.push_back(sum);
            else cost = cost + magnitude(sum);
        }
    }
    if (sum != W(0)) return std::nullopt;

    // On a cycle all optimal feasible flow candidates differ by a circulation.
    // Subtracting a median minimizes their L1 norm, and zeros at least one edge.
    W offset;
    if (cycle) {
        auto median = [](std::vector<W>& a) {
            auto mid = a.begin() + (a.size() - 1) / 2;
            std::nth_element(a.begin(), mid, a.end());
            return *mid;
        };
        if constexpr (Witness) {
            auto copy = flow;
            offset = median(copy);
        } else {
            offset = median(flow);  // count does not depend on edge order
        }
    }
    for (auto& x : flow) {
        x = x + negative(offset);
        cost = cost + magnitude(x);
    }
    result.count = nonnegative(cost);
    if constexpr (Witness) {
        // Orient every nonzero flow edge in the direction it sends goods.
        // A path is acyclic; on a cycle the median cut leaves a path forest.
        std::vector<unsigned char> incoming(n, 0);
        auto next = [n](std::size_t i) { return i + 1 == n ? 0 : i + 1; };
        for (std::size_t i = 0; i < edges; ++i) {
            if (flow[i] > W(0)) ++incoming[next(i)];
            if (flow[i] < W(0)) ++incoming[i];
        }
        std::vector<std::size_t> ready;
        for (std::size_t i = 0; i < n; ++i) if (!incoming[i]) ready.push_back(i);
        auto send = [&](std::size_t e, std::size_t u, std::size_t v) {
            result.batches.push_back({e, u, v, nonnegative(magnitude(flow[e]))});
            if (!--incoming[v]) ready.push_back(v);
        };
        for (std::size_t j = 0; j < ready.size(); ++j) {
            const auto u = ready[j];
            if (u < edges && flow[u] > W(0)) send(u, u, next(u));
            const auto prev = u ? u - 1 : n - 1;
            if (prev < edges && flow[prev] < W(0)) send(prev, u, prev);
        }
    }
    return result;
}
}  // namespace neighbor_unit_detail

template<class P, class Q>
std::optional<NeighborUnitCount> neighbor_unit_transfer_count(
        const P& p, const Q& q, NeighborUnitTopology topology = NeighborUnitTopology::path,
        NeighborUnitDomain domain = NeighborUnitDomain::signed_unrestricted) {
    const auto r = neighbor_unit_detail::solve<false>(p, q, topology, domain);
    if (!r) return std::nullopt;
    return r->count;
}

template<class P, class Q>
std::optional<NeighborUnitTransferPlan> neighbor_unit_transfer_plan(
        const P& p, const Q& q, NeighborUnitTopology topology = NeighborUnitTopology::path,
        NeighborUnitDomain domain = NeighborUnitDomain::signed_unrestricted) {
    return neighbor_unit_detail::solve<true>(p, q, topology, domain);
}

}  // namespace eez::daily
