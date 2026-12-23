#include "../daily/algorithm/NeighborUnitTransfer.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <random>
#include <vector>

using namespace eez::daily;
using Top = NeighborUnitTopology;
using Dom = NeighborUnitDomain;
using Row = std::vector<int>;

std::map<Row, int> neighbors_bfs(Row a, Top topology, Dom domain, int depth = -1) {
    const auto n = a.size();
    std::map<Row, int> dist{{a, 0}};
    std::queue<Row> q;
    q.push(a);
    while (!q.empty()) {
        a = q.front();
        q.pop();
        const auto d = dist.at(a);
        if (d == depth) continue;
        for (std::size_t u = 0; u < n; ++u) {
            if (domain == Dom::nonnegative_stock && a[u] == 0) continue;
            for (auto v : {u ? u - 1 : n - 1, u + 1 == n ? 0 : u + 1}) {
                if (u == v || (topology == Top::path && std::max(u, v) - std::min(u, v) != 1)) continue;
                --a[u]; ++a[v];
                if (dist.emplace(a, d + 1).second) q.push(a);
                ++a[u]; --a[v];
            }
        }
    }
    return dist;
}

void compare(const Row& p, const Row& q, int d, Top top, Dom dom) {
    auto count = neighbor_unit_transfer_count(p, q, top, dom);
    auto plan = neighbor_unit_transfer_plan(p, q, top, dom);
    assert(count && plan && plan->count == *count);
    assert(count->hi == 0 && count->lo == std::uint64_t(d));
    assert(plan->batches.size() <= (p.empty() ? 0 : p.size() - 1));
    auto a = p;
    std::uint64_t total = 0;
    std::vector<bool> used(p.size());
    for (auto [e, u, v, units] : plan->batches) {
        assert(e < p.size() && !used[e] && u < p.size() && v < p.size() && u != v);
        used[e] = true;
        const auto j = e + 1 == p.size() ? 0 : e + 1;
        assert((u == e && v == j) || (u == j && v == e));
        if (top == Top::path) assert(e + 1 < p.size());
        assert(!units.hi && units.lo && units.lo <= std::uint64_t(d));
        total += units.lo;
        for (std::uint64_t t = 0; t < units.lo; ++t) {
            if (dom == Dom::nonnegative_stock) assert(a[u] > 0);
            --a[u]; ++a[v];
        }
    }
    assert(a == q && total == count->lo);
}

int main() {
    std::mt19937 rng(22);
    std::size_t signed_cases = 0, stock_cases = 0;
    for (auto top : {Top::path, Top::cycle}) {
        for (int n = 0; n <= 5; ++n) {
            for (auto& [delta, d] : neighbors_bfs(Row(n), top, Dom::signed_unrestricted, 5)) {
                Row p(n), q(n);
                for (int i = 0; i < n; ++i) { p[i] = int(rng() % 17) - 8; q[i] = p[i] + delta[i]; }
                compare(p, q, d, top, Dom::signed_unrestricted);
                ++signed_cases;
            }
            if (n) for (int total = 0; total <= 4; ++total) {
                Row start(n); start[0] = total;
                for (auto& [p, ignored] : neighbors_bfs(start, top, Dom::nonnegative_stock)) {
                    (void)ignored;
                    for (auto& [q, d] : neighbors_bfs(p, top, Dom::nonnegative_stock)) {
                        compare(p, q, d, top, Dom::nonnegative_stock);
                        ++stock_cases;
                    }
                }
            }
        }
        assert(!neighbor_unit_transfer_plan(Row{1, 2}, Row{2, 2}, top));
        assert(!neighbor_unit_transfer_count(Row{}, Row{0}, top));
        assert(!neighbor_unit_transfer_plan(Row{-1, 1}, Row{0, 0}, top, Dom::nonnegative_stock));
        assert(!neighbor_unit_transfer_count(Row{0, 0}, Row{1, -1}, top, Dom::nonnegative_stock));
    }

    using I = std::int64_t;
    constexpr auto lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();
    std::vector<I> p{hi, hi, lo, lo}, q{lo, lo, hi, hi};
    auto path = neighbor_unit_transfer_plan(p, q, Top::path);
    auto cycle = neighbor_unit_transfer_plan(p, q, Top::cycle);
    assert(path && cycle);
    assert(path->count.decimal() == "73786976294838206460");
    assert(cycle->count.decimal() == "36893488147419103230");
    assert(path->batches[1].units.decimal() == "36893488147419103230");
    assert(neighbor_unit_transfer_count(p, q, Top::path) == path->count);
    assert(neighbor_unit_transfer_count(q, p, Top::path) == path->count);
    assert(neighbor_unit_transfer_count(p, q, Top::cycle) == cycle->count);

#if defined(__SIZEOF_INT128__)
    // Independent wide replay + literal circulation brute force for small signed
    // inputs. Includes stock whose intermediate value cannot fit in int64_t.
    using W = __int128_t;
    auto val = [](NeighborUnitCount x) { return (W(x.hi) << 64) + W(x.lo); };
    auto replay = [&](const std::vector<I>& a, const std::vector<I>& b, Top top, Dom dom) {
        auto plan = neighbor_unit_transfer_plan(a, b, top, dom);
        assert(plan);
        std::vector<W> current(a.begin(), a.end());
        W used = 0, high = 0;
        for (auto step : plan->batches) {
            const W x = val(step.units);
            if (dom == Dom::nonnegative_stock) assert(current[step.from] >= x);
            current[step.from] -= x;
            current[step.to] += x;
            high = std::max(high, current[step.to]);
            used += x;
        }
        assert(used == val(plan->count));
        assert(std::equal(current.begin(), current.end(), b.begin(), b.end()));
        return high;
    };
    for (auto t : {Top::path, Top::cycle}) {
        replay(p, q, t, Dom::signed_unrestricted);
        replay(q, p, t, Dom::signed_unrestricted);
    }
    assert(replay({hi, hi, 0, 0}, {0, 0, hi, hi}, Top::path, Dom::nonnegative_stock) == W(hi) * 2);
    for (int it = 0; it < 200; ++it) {
        const int n = 1 + int(rng() % 10);
        p.assign(n, 0); q.assign(n, 0);
        for (int i = 0; i < n; ++i) p[i] = int(rng() % 7) - 3;
        q = p; std::shuffle(q.begin(), q.end(), rng);
        int best = 10000;
        for (int circulation = -100; circulation <= 100; ++circulation) {
            int f = circulation, cost = 0;
            for (int i = 0; i < n; ++i) { f += int(p[i] - q[i]); cost += (f >= 0 ? f : -f); }
            best = std::min(best, cost);
        }
        assert(val(*neighbor_unit_transfer_count(p, q, Top::cycle)) == best);
        replay(p, q, Top::cycle, Dom::signed_unrestricted);
    }
#endif

    constexpr std::size_t n = 200000;
    p.assign(n, 0); q.assign(n, 0);
    p[0] = hi; q[n - 1] = hi;
    auto fast = neighbor_unit_transfer_plan(p, q, Top::cycle, Dom::nonnegative_stock);
    assert(fast && fast->batches.size() == 1 && fast->count.lo == std::uint64_t(hi));
    assert(fast->batches[0].from == 0 && fast->batches[0].to == n - 1);
    assert(neighbor_unit_transfer_count(p, q, Top::path)->decimal() == "1844665183998918306624193");
    std::cout << signed_cases << " unrestricted BFS shortest/distances + "
              << stock_cases << " stock BFS distances and witnesses\n";
}
