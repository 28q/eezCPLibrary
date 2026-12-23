---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/NeighborUnitTransfer.hpp
    title: "\u96A3\u306B 1 \u500B\u305A\u3064\u79FB\u3057\u3066\u76EE\u6A19\u5217\u306B\
      \u5408\u308F\u305B\u308B\uFF08\u76F4\u7DDA\u30FB\u5186\u74B0\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/detail/WideGraphSum.hpp
    title: "\u30B0\u30E9\u30D5\u91CD\u307F\u306E\u62E1\u5F35\u548C\u306E\u5185\u90E8\
      \u88DC\u52A9"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/NeighborUnitTransfer.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborUnitTransfer.hpp.html\n\
    #line 2 \"daily/graph/detail/WideGraphSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/detail/WideGraphSum.hpp.html\n\
    #include <bit>\n#include <compare>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily::wide_graph_detail {\n// Enough for sums\
    \ of at most int-sized many int64 integers.\nstruct WideSum {\n    std::int64_t\
    \ hi;\n    std::uint64_t lo;\n    explicit WideSum(std::int64_t value=0):hi(value<0\
    \ ? -1 : 0),lo(static_cast<std::uint64_t>(value)) {}\n    friend WideSum operator+(WideSum\
    \ a,WideSum b) {\n        const auto sum=a.lo+b.lo;\n        a.hi+=b.hi+static_cast<std::int64_t>(sum<a.lo);\n\
    \        a.lo=sum;\n        return a;\n    }\n    friend auto operator<=>(WideSum,WideSum)=default;\n\
    \    std::int64_t narrow() const {\n        constexpr auto sign=std::uint64_t{1}<<63;\n\
    \        if ((hi==0 && lo<sign) || (hi==-1 && lo>=sign)) return std::bit_cast<std::int64_t>(lo);\n\
    \        throw std::overflow_error(\"graph sum outside signed64\");\n    }\n};\n\
    }  // namespace eez::daily::wide_graph_detail\n#line 4 \"daily/algorithm/NeighborUnitTransfer.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <concepts>\n#include <cstddef>\n\
    #line 10 \"daily/algorithm/NeighborUnitTransfer.hpp\"\n#include <optional>\n#line\
    \ 12 \"daily/algorithm/NeighborUnitTransfer.hpp\"\n#include <string>\n#include\
    \ <type_traits>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class NeighborUnitTopology\
    \ { path, cycle };\nenum class NeighborUnitDomain { signed_unrestricted, nonnegative_stock\
    \ };\n\n// Nonnegative count: hi * 2^64 + lo, independent of compiler integer\
    \ extensions.\nstruct NeighborUnitCount {\n    std::uint64_t hi = 0, lo = 0;\n\
    \    bool operator==(const NeighborUnitCount&) const = default;\n    std::string\
    \ decimal() const {\n        if (!hi) return std::to_string(lo);\n        std::array<std::uint32_t,\
    \ 4> a{std::uint32_t(hi>>32), std::uint32_t(hi),\n                           \
    \            std::uint32_t(lo>>32), std::uint32_t(lo)};\n        std::string out;\n\
    \        bool more;\n        do {\n            more = false;\n            std::uint64_t\
    \ rem = 0;\n            for (auto& x : a) {\n                const auto cur =\
    \ (rem<<32) | x;\n                x = std::uint32_t(cur / 10);\n             \
    \   rem = cur % 10;\n                more |= x != 0;\n            }\n        \
    \    out.push_back(char('0' + rem));\n        } while (more);\n        std::reverse(out.begin(),\
    \ out.end());\n        return out;\n    }\n};\n\nstruct NeighborUnitBatch {\n\
    \    std::size_t edge, from, to;  // edge i joins i to i+1 (mod N on a cycle)\n\
    \    NeighborUnitCount units;    // transfer one unit this many times\n};\nstruct\
    \ NeighborUnitTransferPlan {\n    NeighborUnitCount count;\n    std::vector<NeighborUnitBatch>\
    \ batches;  // stock-safe order when the inputs are nonnegative\n};\n\nnamespace\
    \ neighbor_unit_detail {\nusing W = wide_graph_detail::WideSum;\ninline W negative(W\
    \ x) {\n    // All internal values have magnitude below 2^126 by the length limit.\n\
    \    x.hi = -x.hi - (x.lo != 0);\n    x.lo = std::uint64_t{0} - x.lo;\n    return\
    \ x;\n}\ninline W magnitude(W x) { return x.hi < 0 ? negative(x) : x; }\ninline\
    \ NeighborUnitCount nonnegative(W x) { return {std::uint64_t(x.hi), x.lo}; }\n\
    \ntemplate<bool Witness, class P, class Q>\nstd::optional<NeighborUnitTransferPlan>\
    \ solve(\n        const P& p, const Q& q, NeighborUnitTopology topology, NeighborUnitDomain\
    \ domain) {\n    using A = std::remove_cvref_t<decltype(p[0])>;\n    using B =\
    \ std::remove_cvref_t<decltype(q[0])>;\n    static_assert(std::signed_integral<A>\
    \ && std::signed_integral<B>\n                  && std::numeric_limits<A>::digits\
    \ <= 63 && std::numeric_limits<B>::digits <= 63);\n    const std::size_t n = p.size();\n\
    \    if (n != q.size()) return std::nullopt;\n    if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"NeighborUnitTransfer: length exceeds INT32_MAX\"\
    );\n    NeighborUnitTransferPlan result;\n    if (!n) return result;\n\n    const\
    \ bool cycle = topology == NeighborUnitTopology::cycle;\n    const auto edges\
    \ = cycle ? n : n - 1;\n    std::vector<W> flow;\n    if (Witness || cycle) flow.reserve(edges);\n\
    \    W sum, cost;\n    for (std::size_t i = 0; i < n; ++i) {\n        const std::int64_t\
    \ a = p[i], b = q[i];\n        if (domain == NeighborUnitDomain::nonnegative_stock\
    \ && (a < 0 || b < 0)) return std::nullopt;\n        sum = sum + W(a) + negative(W(b));\n\
    \        if (i < edges) {\n            if (Witness || cycle) flow.push_back(sum);\n\
    \            else cost = cost + magnitude(sum);\n        }\n    }\n    if (sum\
    \ != W(0)) return std::nullopt;\n\n    // On a cycle all optimal feasible flow\
    \ candidates differ by a circulation.\n    // Subtracting a median minimizes their\
    \ L1 norm, and zeros at least one edge.\n    W offset;\n    if (cycle) {\n   \
    \     auto median = [](std::vector<W>& a) {\n            auto mid = a.begin()\
    \ + (a.size() - 1) / 2;\n            std::nth_element(a.begin(), mid, a.end());\n\
    \            return *mid;\n        };\n        if constexpr (Witness) {\n    \
    \        auto copy = flow;\n            offset = median(copy);\n        } else\
    \ {\n            offset = median(flow);  // count does not depend on edge order\n\
    \        }\n    }\n    for (auto& x : flow) {\n        x = x + negative(offset);\n\
    \        cost = cost + magnitude(x);\n    }\n    result.count = nonnegative(cost);\n\
    \    if constexpr (Witness) {\n        // Orient every nonzero flow edge in the\
    \ direction it sends goods.\n        // A path is acyclic; on a cycle the median\
    \ cut leaves a path forest.\n        std::vector<unsigned char> incoming(n, 0);\n\
    \        auto next = [n](std::size_t i) { return i + 1 == n ? 0 : i + 1; };\n\
    \        for (std::size_t i = 0; i < edges; ++i) {\n            if (flow[i] >\
    \ W(0)) ++incoming[next(i)];\n            if (flow[i] < W(0)) ++incoming[i];\n\
    \        }\n        std::vector<std::size_t> ready;\n        for (std::size_t\
    \ i = 0; i < n; ++i) if (!incoming[i]) ready.push_back(i);\n        auto send\
    \ = [&](std::size_t e, std::size_t u, std::size_t v) {\n            result.batches.push_back({e,\
    \ u, v, nonnegative(magnitude(flow[e]))});\n            if (!--incoming[v]) ready.push_back(v);\n\
    \        };\n        for (std::size_t j = 0; j < ready.size(); ++j) {\n      \
    \      const auto u = ready[j];\n            if (u < edges && flow[u] > W(0))\
    \ send(u, u, next(u));\n            const auto prev = u ? u - 1 : n - 1;\n   \
    \         if (prev < edges && flow[prev] < W(0)) send(prev, u, prev);\n      \
    \  }\n    }\n    return result;\n}\n}  // namespace neighbor_unit_detail\n\ntemplate<class\
    \ P, class Q>\nstd::optional<NeighborUnitCount> neighbor_unit_transfer_count(\n\
    \        const P& p, const Q& q, NeighborUnitTopology topology = NeighborUnitTopology::path,\n\
    \        NeighborUnitDomain domain = NeighborUnitDomain::signed_unrestricted)\
    \ {\n    const auto r = neighbor_unit_detail::solve<false>(p, q, topology, domain);\n\
    \    if (!r) return std::nullopt;\n    return r->count;\n}\n\ntemplate<class P,\
    \ class Q>\nstd::optional<NeighborUnitTransferPlan> neighbor_unit_transfer_plan(\n\
    \        const P& p, const Q& q, NeighborUnitTopology topology = NeighborUnitTopology::path,\n\
    \        NeighborUnitDomain domain = NeighborUnitDomain::signed_unrestricted)\
    \ {\n    return neighbor_unit_detail::solve<true>(p, q, topology, domain);\n}\n\
    \n}  // namespace eez::daily\n#line 3 \"tests/daily_neighbor_unit_transfer.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_neighbor_unit_transfer.cpp\"\n#include\
    \ <iostream>\n#line 7 \"tests/daily_neighbor_unit_transfer.cpp\"\n#include <map>\n\
    #include <queue>\n#include <random>\n#line 11 \"tests/daily_neighbor_unit_transfer.cpp\"\
    \n\nusing namespace eez::daily;\nusing Top = NeighborUnitTopology;\nusing Dom\
    \ = NeighborUnitDomain;\nusing Row = std::vector<int>;\n\nstd::map<Row, int> neighbors_bfs(Row\
    \ a, Top topology, Dom domain, int depth = -1) {\n    const auto n = a.size();\n\
    \    std::map<Row, int> dist{{a, 0}};\n    std::queue<Row> q;\n    q.push(a);\n\
    \    while (!q.empty()) {\n        a = q.front();\n        q.pop();\n        const\
    \ auto d = dist.at(a);\n        if (d == depth) continue;\n        for (std::size_t\
    \ u = 0; u < n; ++u) {\n            if (domain == Dom::nonnegative_stock && a[u]\
    \ == 0) continue;\n            for (auto v : {u ? u - 1 : n - 1, u + 1 == n ?\
    \ 0 : u + 1}) {\n                if (u == v || (topology == Top::path && std::max(u,\
    \ v) - std::min(u, v) != 1)) continue;\n                --a[u]; ++a[v];\n    \
    \            if (dist.emplace(a, d + 1).second) q.push(a);\n                ++a[u];\
    \ --a[v];\n            }\n        }\n    }\n    return dist;\n}\n\nvoid compare(const\
    \ Row& p, const Row& q, int d, Top top, Dom dom) {\n    auto count = neighbor_unit_transfer_count(p,\
    \ q, top, dom);\n    auto plan = neighbor_unit_transfer_plan(p, q, top, dom);\n\
    \    assert(count && plan && plan->count == *count);\n    assert(count->hi ==\
    \ 0 && count->lo == std::uint64_t(d));\n    assert(plan->batches.size() <= (p.empty()\
    \ ? 0 : p.size() - 1));\n    auto a = p;\n    std::uint64_t total = 0;\n    std::vector<bool>\
    \ used(p.size());\n    for (auto [e, u, v, units] : plan->batches) {\n       \
    \ assert(e < p.size() && !used[e] && u < p.size() && v < p.size() && u != v);\n\
    \        used[e] = true;\n        const auto j = e + 1 == p.size() ? 0 : e + 1;\n\
    \        assert((u == e && v == j) || (u == j && v == e));\n        if (top ==\
    \ Top::path) assert(e + 1 < p.size());\n        assert(!units.hi && units.lo &&\
    \ units.lo <= std::uint64_t(d));\n        total += units.lo;\n        for (std::uint64_t\
    \ t = 0; t < units.lo; ++t) {\n            if (dom == Dom::nonnegative_stock)\
    \ assert(a[u] > 0);\n            --a[u]; ++a[v];\n        }\n    }\n    assert(a\
    \ == q && total == count->lo);\n}\n\nint main() {\n    std::mt19937 rng(22);\n\
    \    std::size_t signed_cases = 0, stock_cases = 0;\n    for (auto top : {Top::path,\
    \ Top::cycle}) {\n        for (int n = 0; n <= 5; ++n) {\n            for (auto&\
    \ [delta, d] : neighbors_bfs(Row(n), top, Dom::signed_unrestricted, 5)) {\n  \
    \              Row p(n), q(n);\n                for (int i = 0; i < n; ++i) {\
    \ p[i] = int(rng() % 17) - 8; q[i] = p[i] + delta[i]; }\n                compare(p,\
    \ q, d, top, Dom::signed_unrestricted);\n                ++signed_cases;\n   \
    \         }\n            if (n) for (int total = 0; total <= 4; ++total) {\n \
    \               Row start(n); start[0] = total;\n                for (auto& [p,\
    \ ignored] : neighbors_bfs(start, top, Dom::nonnegative_stock)) {\n          \
    \          (void)ignored;\n                    for (auto& [q, d] : neighbors_bfs(p,\
    \ top, Dom::nonnegative_stock)) {\n                        compare(p, q, d, top,\
    \ Dom::nonnegative_stock);\n                        ++stock_cases;\n         \
    \           }\n                }\n            }\n        }\n        assert(!neighbor_unit_transfer_plan(Row{1,\
    \ 2}, Row{2, 2}, top));\n        assert(!neighbor_unit_transfer_count(Row{}, Row{0},\
    \ top));\n        assert(!neighbor_unit_transfer_plan(Row{-1, 1}, Row{0, 0}, top,\
    \ Dom::nonnegative_stock));\n        assert(!neighbor_unit_transfer_count(Row{0,\
    \ 0}, Row{1, -1}, top, Dom::nonnegative_stock));\n    }\n\n    using I = std::int64_t;\n\
    \    constexpr auto lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \    std::vector<I> p{hi, hi, lo, lo}, q{lo, lo, hi, hi};\n    auto path = neighbor_unit_transfer_plan(p,\
    \ q, Top::path);\n    auto cycle = neighbor_unit_transfer_plan(p, q, Top::cycle);\n\
    \    assert(path && cycle);\n    assert(path->count.decimal() == \"73786976294838206460\"\
    );\n    assert(cycle->count.decimal() == \"36893488147419103230\");\n    assert(path->batches[1].units.decimal()\
    \ == \"36893488147419103230\");\n    assert(neighbor_unit_transfer_count(p, q,\
    \ Top::path) == path->count);\n    assert(neighbor_unit_transfer_count(q, p, Top::path)\
    \ == path->count);\n    assert(neighbor_unit_transfer_count(p, q, Top::cycle)\
    \ == cycle->count);\n\n#if defined(__SIZEOF_INT128__)\n    // Independent wide\
    \ replay + literal circulation brute force for small signed\n    // inputs. Includes\
    \ stock whose intermediate value cannot fit in int64_t.\n    using W = __int128_t;\n\
    \    auto val = [](NeighborUnitCount x) { return (W(x.hi) << 64) + W(x.lo); };\n\
    \    auto replay = [&](const std::vector<I>& a, const std::vector<I>& b, Top top,\
    \ Dom dom) {\n        auto plan = neighbor_unit_transfer_plan(a, b, top, dom);\n\
    \        assert(plan);\n        std::vector<W> current(a.begin(), a.end());\n\
    \        W used = 0, high = 0;\n        for (auto step : plan->batches) {\n  \
    \          const W x = val(step.units);\n            if (dom == Dom::nonnegative_stock)\
    \ assert(current[step.from] >= x);\n            current[step.from] -= x;\n   \
    \         current[step.to] += x;\n            high = std::max(high, current[step.to]);\n\
    \            used += x;\n        }\n        assert(used == val(plan->count));\n\
    \        assert(std::equal(current.begin(), current.end(), b.begin(), b.end()));\n\
    \        return high;\n    };\n    for (auto t : {Top::path, Top::cycle}) {\n\
    \        replay(p, q, t, Dom::signed_unrestricted);\n        replay(q, p, t, Dom::signed_unrestricted);\n\
    \    }\n    assert(replay({hi, hi, 0, 0}, {0, 0, hi, hi}, Top::path, Dom::nonnegative_stock)\
    \ == W(hi) * 2);\n    for (int it = 0; it < 200; ++it) {\n        const int n\
    \ = 1 + int(rng() % 10);\n        p.assign(n, 0); q.assign(n, 0);\n        for\
    \ (int i = 0; i < n; ++i) p[i] = int(rng() % 7) - 3;\n        q = p; std::shuffle(q.begin(),\
    \ q.end(), rng);\n        int best = 10000;\n        for (int circulation = -100;\
    \ circulation <= 100; ++circulation) {\n            int f = circulation, cost\
    \ = 0;\n            for (int i = 0; i < n; ++i) { f += int(p[i] - q[i]); cost\
    \ += (f >= 0 ? f : -f); }\n            best = std::min(best, cost);\n        }\n\
    \        assert(val(*neighbor_unit_transfer_count(p, q, Top::cycle)) == best);\n\
    \        replay(p, q, Top::cycle, Dom::signed_unrestricted);\n    }\n#endif\n\n\
    \    constexpr std::size_t n = 200000;\n    p.assign(n, 0); q.assign(n, 0);\n\
    \    p[0] = hi; q[n - 1] = hi;\n    auto fast = neighbor_unit_transfer_plan(p,\
    \ q, Top::cycle, Dom::nonnegative_stock);\n    assert(fast && fast->batches.size()\
    \ == 1 && fast->count.lo == std::uint64_t(hi));\n    assert(fast->batches[0].from\
    \ == 0 && fast->batches[0].to == n - 1);\n    assert(neighbor_unit_transfer_count(p,\
    \ q, Top::path)->decimal() == \"1844665183998918306624193\");\n    std::cout <<\
    \ signed_cases << \" unrestricted BFS shortest/distances + \"\n              <<\
    \ stock_cases << \" stock BFS distances and witnesses\\n\";\n}\n"
  code: "#include \"../daily/algorithm/NeighborUnitTransfer.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <limits>\n\
    #include <map>\n#include <queue>\n#include <random>\n#include <vector>\n\nusing\
    \ namespace eez::daily;\nusing Top = NeighborUnitTopology;\nusing Dom = NeighborUnitDomain;\n\
    using Row = std::vector<int>;\n\nstd::map<Row, int> neighbors_bfs(Row a, Top topology,\
    \ Dom domain, int depth = -1) {\n    const auto n = a.size();\n    std::map<Row,\
    \ int> dist{{a, 0}};\n    std::queue<Row> q;\n    q.push(a);\n    while (!q.empty())\
    \ {\n        a = q.front();\n        q.pop();\n        const auto d = dist.at(a);\n\
    \        if (d == depth) continue;\n        for (std::size_t u = 0; u < n; ++u)\
    \ {\n            if (domain == Dom::nonnegative_stock && a[u] == 0) continue;\n\
    \            for (auto v : {u ? u - 1 : n - 1, u + 1 == n ? 0 : u + 1}) {\n  \
    \              if (u == v || (topology == Top::path && std::max(u, v) - std::min(u,\
    \ v) != 1)) continue;\n                --a[u]; ++a[v];\n                if (dist.emplace(a,\
    \ d + 1).second) q.push(a);\n                ++a[u]; --a[v];\n            }\n\
    \        }\n    }\n    return dist;\n}\n\nvoid compare(const Row& p, const Row&\
    \ q, int d, Top top, Dom dom) {\n    auto count = neighbor_unit_transfer_count(p,\
    \ q, top, dom);\n    auto plan = neighbor_unit_transfer_plan(p, q, top, dom);\n\
    \    assert(count && plan && plan->count == *count);\n    assert(count->hi ==\
    \ 0 && count->lo == std::uint64_t(d));\n    assert(plan->batches.size() <= (p.empty()\
    \ ? 0 : p.size() - 1));\n    auto a = p;\n    std::uint64_t total = 0;\n    std::vector<bool>\
    \ used(p.size());\n    for (auto [e, u, v, units] : plan->batches) {\n       \
    \ assert(e < p.size() && !used[e] && u < p.size() && v < p.size() && u != v);\n\
    \        used[e] = true;\n        const auto j = e + 1 == p.size() ? 0 : e + 1;\n\
    \        assert((u == e && v == j) || (u == j && v == e));\n        if (top ==\
    \ Top::path) assert(e + 1 < p.size());\n        assert(!units.hi && units.lo &&\
    \ units.lo <= std::uint64_t(d));\n        total += units.lo;\n        for (std::uint64_t\
    \ t = 0; t < units.lo; ++t) {\n            if (dom == Dom::nonnegative_stock)\
    \ assert(a[u] > 0);\n            --a[u]; ++a[v];\n        }\n    }\n    assert(a\
    \ == q && total == count->lo);\n}\n\nint main() {\n    std::mt19937 rng(22);\n\
    \    std::size_t signed_cases = 0, stock_cases = 0;\n    for (auto top : {Top::path,\
    \ Top::cycle}) {\n        for (int n = 0; n <= 5; ++n) {\n            for (auto&\
    \ [delta, d] : neighbors_bfs(Row(n), top, Dom::signed_unrestricted, 5)) {\n  \
    \              Row p(n), q(n);\n                for (int i = 0; i < n; ++i) {\
    \ p[i] = int(rng() % 17) - 8; q[i] = p[i] + delta[i]; }\n                compare(p,\
    \ q, d, top, Dom::signed_unrestricted);\n                ++signed_cases;\n   \
    \         }\n            if (n) for (int total = 0; total <= 4; ++total) {\n \
    \               Row start(n); start[0] = total;\n                for (auto& [p,\
    \ ignored] : neighbors_bfs(start, top, Dom::nonnegative_stock)) {\n          \
    \          (void)ignored;\n                    for (auto& [q, d] : neighbors_bfs(p,\
    \ top, Dom::nonnegative_stock)) {\n                        compare(p, q, d, top,\
    \ Dom::nonnegative_stock);\n                        ++stock_cases;\n         \
    \           }\n                }\n            }\n        }\n        assert(!neighbor_unit_transfer_plan(Row{1,\
    \ 2}, Row{2, 2}, top));\n        assert(!neighbor_unit_transfer_count(Row{}, Row{0},\
    \ top));\n        assert(!neighbor_unit_transfer_plan(Row{-1, 1}, Row{0, 0}, top,\
    \ Dom::nonnegative_stock));\n        assert(!neighbor_unit_transfer_count(Row{0,\
    \ 0}, Row{1, -1}, top, Dom::nonnegative_stock));\n    }\n\n    using I = std::int64_t;\n\
    \    constexpr auto lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \    std::vector<I> p{hi, hi, lo, lo}, q{lo, lo, hi, hi};\n    auto path = neighbor_unit_transfer_plan(p,\
    \ q, Top::path);\n    auto cycle = neighbor_unit_transfer_plan(p, q, Top::cycle);\n\
    \    assert(path && cycle);\n    assert(path->count.decimal() == \"73786976294838206460\"\
    );\n    assert(cycle->count.decimal() == \"36893488147419103230\");\n    assert(path->batches[1].units.decimal()\
    \ == \"36893488147419103230\");\n    assert(neighbor_unit_transfer_count(p, q,\
    \ Top::path) == path->count);\n    assert(neighbor_unit_transfer_count(q, p, Top::path)\
    \ == path->count);\n    assert(neighbor_unit_transfer_count(p, q, Top::cycle)\
    \ == cycle->count);\n\n#if defined(__SIZEOF_INT128__)\n    // Independent wide\
    \ replay + literal circulation brute force for small signed\n    // inputs. Includes\
    \ stock whose intermediate value cannot fit in int64_t.\n    using W = __int128_t;\n\
    \    auto val = [](NeighborUnitCount x) { return (W(x.hi) << 64) + W(x.lo); };\n\
    \    auto replay = [&](const std::vector<I>& a, const std::vector<I>& b, Top top,\
    \ Dom dom) {\n        auto plan = neighbor_unit_transfer_plan(a, b, top, dom);\n\
    \        assert(plan);\n        std::vector<W> current(a.begin(), a.end());\n\
    \        W used = 0, high = 0;\n        for (auto step : plan->batches) {\n  \
    \          const W x = val(step.units);\n            if (dom == Dom::nonnegative_stock)\
    \ assert(current[step.from] >= x);\n            current[step.from] -= x;\n   \
    \         current[step.to] += x;\n            high = std::max(high, current[step.to]);\n\
    \            used += x;\n        }\n        assert(used == val(plan->count));\n\
    \        assert(std::equal(current.begin(), current.end(), b.begin(), b.end()));\n\
    \        return high;\n    };\n    for (auto t : {Top::path, Top::cycle}) {\n\
    \        replay(p, q, t, Dom::signed_unrestricted);\n        replay(q, p, t, Dom::signed_unrestricted);\n\
    \    }\n    assert(replay({hi, hi, 0, 0}, {0, 0, hi, hi}, Top::path, Dom::nonnegative_stock)\
    \ == W(hi) * 2);\n    for (int it = 0; it < 200; ++it) {\n        const int n\
    \ = 1 + int(rng() % 10);\n        p.assign(n, 0); q.assign(n, 0);\n        for\
    \ (int i = 0; i < n; ++i) p[i] = int(rng() % 7) - 3;\n        q = p; std::shuffle(q.begin(),\
    \ q.end(), rng);\n        int best = 10000;\n        for (int circulation = -100;\
    \ circulation <= 100; ++circulation) {\n            int f = circulation, cost\
    \ = 0;\n            for (int i = 0; i < n; ++i) { f += int(p[i] - q[i]); cost\
    \ += (f >= 0 ? f : -f); }\n            best = std::min(best, cost);\n        }\n\
    \        assert(val(*neighbor_unit_transfer_count(p, q, Top::cycle)) == best);\n\
    \        replay(p, q, Top::cycle, Dom::signed_unrestricted);\n    }\n#endif\n\n\
    \    constexpr std::size_t n = 200000;\n    p.assign(n, 0); q.assign(n, 0);\n\
    \    p[0] = hi; q[n - 1] = hi;\n    auto fast = neighbor_unit_transfer_plan(p,\
    \ q, Top::cycle, Dom::nonnegative_stock);\n    assert(fast && fast->batches.size()\
    \ == 1 && fast->count.lo == std::uint64_t(hi));\n    assert(fast->batches[0].from\
    \ == 0 && fast->batches[0].to == n - 1);\n    assert(neighbor_unit_transfer_count(p,\
    \ q, Top::path)->decimal() == \"1844665183998918306624193\");\n    std::cout <<\
    \ signed_cases << \" unrestricted BFS shortest/distances + \"\n              <<\
    \ stock_cases << \" stock BFS distances and witnesses\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/NeighborUnitTransfer.hpp
  - daily/graph/detail/WideGraphSum.hpp
  isVerificationFile: false
  path: tests/daily_neighbor_unit_transfer.cpp
  requiredBy: []
  timestamp: '2026-12-24 00:53:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_neighbor_unit_transfer.cpp
layout: document
redirect_from:
- /library/tests/daily_neighbor_unit_transfer.cpp
- /library/tests/daily_neighbor_unit_transfer.cpp.html
title: tests/daily_neighbor_unit_transfer.cpp
---
