---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/detail/WideGraphSum.hpp
    title: "\u30B0\u30E9\u30D5\u91CD\u307F\u306E\u62E1\u5F35\u548C\u306E\u5185\u90E8\
      \u88DC\u52A9"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_neighbor_unit_transfer.cpp
    title: tests/daily_neighbor_unit_transfer.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborUnitTransfer.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborUnitTransfer.hpp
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
    \n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborUnitTransfer.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborUnitTransfer.hpp.html\n\
    #include \"../graph/detail/WideGraphSum.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n#include\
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
    \n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/detail/WideGraphSum.hpp
  isVerificationFile: false
  path: daily/algorithm/NeighborUnitTransfer.hpp
  requiredBy:
  - tests/daily_neighbor_unit_transfer.cpp
  timestamp: '2026-12-24 00:53:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NeighborUnitTransfer.hpp
layout: document
title: "\u96A3\u306B 1 \u500B\u305A\u3064\u79FB\u3057\u3066\u76EE\u6A19\u5217\u306B\
  \u5408\u308F\u305B\u308B\uFF08\u76F4\u7DDA\u30FB\u5186\u74B0\uFF09"
---

整数列 $P,Q$ が与えられる。一回の操作で、隣り合う二つの位置の一方から $1$ を引き、他方に $1$ を加える。$P$ を $Q$ に一致させる最小回数と、その回数を達成する辺ごとの輸送量・実行順を求める。

直線では両端をつなげず、円環では先頭と末尾も隣り合う。例えば $(3,0,0,0)\to(0,0,0,3)$ は直線なら $9$ 回、円環なら $3$ 回。

## API

名前空間は `eez::daily`。$N\le 2^{31}-1$、各要素は符号付き 64 ビット以下とする。

- `neighbor_unit_transfer_count(p,q,topology,domain)`：最小の単位操作回数。
- `neighbor_unit_transfer_plan(p,q,topology,domain)`：回数 `count` と、高々 $N-1$ 個（空列なら $0$ 個）の圧縮操作 `batches`。各 `{edge, from, to, units}` は、指定された向きに $1$ 個の移動を `units` 回行う。辺 $i$ の基準方向は $i\to i+1$（円環では $N$ で折り返す）。出力にない辺の流量は $0$。
- `topology`：`NeighborUnitTopology::path`（既定）または `cycle`。$N=0,1$ は移動なし。$N=2$ の円環は同じ二位置を結ぶ二辺として番号を付けるが、最小操作回数は直線と同じ。
- `domain`：`NeighborUnitDomain::signed_unrestricted`（既定）は負値も許す。`nonnegative_stock` は全座標を常に非負にする。後者で入力に負値があれば `std::nullopt`。どちらも、長さまたは総和が異なれば `std::nullopt`。
- 回数と各辺の移動量 `NeighborUnitCount` は $2^{64}\,\mathrm{hi}+\mathrm{lo}$ を表す。64 ビットに収まることが既知なら `lo`、表示には `decimal()`。$N>2^{31}-1$ は `std::length_error`。辺容量・通行料・複数品種・中間在庫の上限は扱わない。

~~~cpp
#include "daily/algorithm/NeighborUnitTransfer.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,0,0,0}, q{0,0,0,3};
    assert(neighbor_unit_transfer_count(p, q)->decimal() == "9");
    auto r = neighbor_unit_transfer_plan(p, q, NeighborUnitTopology::cycle,
                                        NeighborUnitDomain::nonnegative_stock);
    assert(r && r->count.decimal() == "3" && r->batches.size() == 1);
    const auto [e, u, v, units] = r->batches.front();
    assert(e == 3 && u == 0 && v == 3 && units.lo == 3);
}
~~~

## 原理と計算量

$S_i=\sum_{j=0}^{i}(P_j-Q_j)$ とする。総和が一致するとき、頂点 $i$ の収支より、辺 $i$ の符号付き流量は直線では $S_i$、円環では全辺に共通な整数 $c$ を用いて $S_i-c$ と表される。逆方向の往復は相殺できるため、流量の絶対値和が必要な単位操作回数となる。

円環で $\sum_i\lvert S_i-c\rvert$ を最小化する $c$ は中央値である。実在する中央値を一つ選ぶと、少なくとも一辺の流量は $0$。残りの辺を輸送方向に向けると直線・円環とも閉路がなくなる。入ってくる辺の輸送をすべて終えた頂点から順に送り出せば、最終的に $Q_i$ 個が残るので、非負在庫モードでも途中で不足しない。よって上の回数は達成可能で、余分な往復は不要である。

在庫の途中値は数学的な整数として扱う。例えば $(H,H,0,0)\to(0,0,H,H)$ を直線でまとめて送ると、第 $2$ 頂点に一時 $2H$ 個が集まる。端点が符号付き 64 ビットに収まっても途中値が収まるとは限らない。再生は十分広い型で行うこと。

| 入力 | 回数のみ：時間 / 空間 | 操作列：時間 / 空間 |
|---|---|---|
| 直線 | $O(N)$ / $O(1)$ | $O(N)$ / $O(N)$ |
| 円環 | 平均 $O(N)$ / $O(N)$ | 平均 $O(N)$ / $O(N)$ |

円環の中央値に `std::nth_element` を使うため、時間は平均計算量。計算は 64 ビット 2 語で行う。一辺の流量は $2^{95}$ 未満（ある連続区間の差の和）、総費用は $2^{126}$ 未満で、全域で正確に表すことができる。

[DynamicTreeTransport](../../daily/tree/DynamicTreeTransport.hpp.html) は木の辺に重みがあり、供給量の変更後も最小費用を繰り返し調べる場合に使う。このライブラリは均一な辺で一度だけ解く場合の円環と、非負在庫でそのまま再生できる順序を扱う。

## 検証

長さ $0$〜$5$ の符号付き列は値域制限なしの深さ制限 BFS、非負在庫は総数 $4$ 以下の全状態間 BFS と照合し、返した操作列を実際に再生する。循環流を直接列挙する照合、符号付き 64 ビット両端・総費用や単一辺輸送量が 64 ビットを超える場合、長さ $20$ 万の直線と円環も確認する。
