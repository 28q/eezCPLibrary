---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/EulerTrailCover.hpp
    title: "\u8FBA\u3092\u5168\u3066\u901A\u308B\u30C8\u30EC\u30A4\u30EB\u3078\u306E\
      \u6700\u5C0F\u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_star_swap_plan.cpp
    title: tests/daily_star_swap_plan.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StarSwapPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StarSwapPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/StarSwapPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StarSwapPlan.hpp.html\n\
    #line 2 \"daily/graph/EulerTrailCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/EulerTrailCover.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class\
    \ EulerGraph { directed, undirected };\n\nstruct EulerTrail {\n    std::vector<int>\
    \ vertices;\n    std::vector<std::size_t> edges;\n};\n\ninline std::vector<EulerTrail>\
    \ minimum_euler_trail_cover(\n    int n, std::span<const std::pair<int, int>>\
    \ edges, EulerGraph graph) {\n    using Size = std::size_t;\n    if (n < 0) throw\
    \ std::invalid_argument(\"negative Euler trail graph size\");\n    const int super\
    \ = n;\n    const bool directed = graph == EulerGraph::directed;\n    std::vector<std::vector<Size>>\
    \ adj(Size(n) + 1);\n    std::vector<Size> indegree(directed ? n : 0);\n    for\
    \ (Size id = 0; id < edges.size(); ++id) {\n        const auto [u, v] = edges[id];\n\
    \        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    Euler trail vertex outside graph\");\n        adj[u].push_back(id);\n        if\
    \ (directed) ++indegree[v];\n        else adj[v].push_back(id);\n    }\n    if\
    \ (edges.empty()) return {};\n\n    std::vector<std::pair<int, int>> dummy;\n\
    \    const auto append = [&](int u, int v) {\n        if (dummy.size() >= std::numeric_limits<Size>::max()\
    \ - edges.size())\n            throw std::length_error(\"too many Euler trail\
    \ edges\");\n        const Size id = edges.size() + dummy.size();\n        dummy.emplace_back(u,\
    \ v);\n        adj[u].push_back(id);\n        if (!directed) adj[v].push_back(id);\n\
    \    };\n    for (int v = 0; v < n; ++v) {\n        const Size out = adj[v].size();\n\
    \        if (directed) {\n            if (out > indegree[v])\n               \
    \ for (Size k = indegree[v]; k < out; ++k) append(super, v);\n            else\n\
    \                for (Size k = out; k < indegree[v]; ++k) append(v, super);\n\
    \        } else if (out % 2) append(super, v);\n    }\n    std::vector<Size> cursor(Size(n)\
    \ + 1);\n    std::vector<bool> used(edges.size() + dummy.size());\n    std::vector<EulerTrail>\
    \ result;\n    struct Frame { int vertex; Size incoming; };\n    std::vector<Frame>\
    \ stack, reverse;\n    const auto has_next = [&](int u) {\n        while (cursor[u]\
    \ < adj[u].size() && used[adj[u][cursor[u]]]) ++cursor[u];\n        return cursor[u]\
    \ < adj[u].size();\n    };\n    const auto walk = [&](int start) {\n        stack.push_back({start,\
    \ 0});\n        while (!stack.empty()) {\n            const int u = stack.back().vertex;\n\
    \            if (!has_next(u)) {\n                reverse.push_back(stack.back());\n\
    \                stack.pop_back();\n                continue;\n            }\n\
    \            const Size id = adj[u][cursor[u]++];\n            used[id] = true;\n\
    \            const auto [a, b] = id < edges.size() ? edges[id] : dummy[id - edges.size()];\n\
    \            stack.push_back({a == u ? b : a, id});\n        }\n        EulerTrail\
    \ trail;\n        int prev = start;\n        reverse.pop_back(); // Initial frame\
    \ has no incoming edge.\n        for (auto it = reverse.rbegin(); it != reverse.rend();\
    \ ++it) {\n            if (it->incoming < edges.size()) {\n                if\
    \ (trail.edges.empty()) trail.vertices.push_back(prev);\n                trail.vertices.push_back(it->vertex);\n\
    \                trail.edges.push_back(it->incoming);\n            } else if (!trail.edges.empty())\
    \ {\n                result.push_back(std::move(trail));\n                trail\
    \ = EulerTrail{};\n            }\n            prev = it->vertex;\n        }\n\
    \        if (!trail.edges.empty()) result.push_back(std::move(trail));\n     \
    \   reverse.clear();\n    };\n    if (has_next(super)) walk(super);\n    for (int\
    \ v = 0; v < n; ++v)\n        if (has_next(v)) walk(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 4 \"daily/algorithm/StarSwapPlan.hpp\"\n\
    #include <algorithm>\n#line 7 \"daily/algorithm/StarSwapPlan.hpp\"\n#include <map>\n\
    #include <optional>\n#line 12 \"daily/algorithm/StarSwapPlan.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct StarSwapPlan {\n    int hub;\n    std::size_t wrong_leaves\
    \ = 0, external_color_components = 0;\n    std::vector<int> leaves; // swap(hub,\
    \ leaves[j]) in this order\n    std::size_t count() const { return leaves.size();\
    \ }\n};\n\n// The exact minimum for swapping through one fixed hub, including\
    \ equal values.\ntemplate<class Seq>\nstd::optional<StarSwapPlan> star_swap_plan(const\
    \ Seq& p, const Seq& q, int hub = 0) {\n    if (p.size() != q.size()) return std::nullopt;\n\
    \    if (p.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many star vertices\");\n    const int n\
    \ = static_cast<int>(p.size());\n    if (hub < 0 || (n ? hub >= n : hub != 0))\
    \ throw std::out_of_range(\"star hub\");\n    StarSwapPlan out{hub,0,0,{}};\n\
    \    if (!n) return out;\n\n    std::map<typename Seq::value_type,int> ids;\n\
    \    std::vector<int> balance, leaf;\n    std::vector<std::pair<int,int>> arcs;\n\
    \    auto id = [&](const auto& value) {\n        auto [it,fresh] = ids.try_emplace(value,0);\n\
    \        if (fresh) {\n            if (balance.size() == static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \                throw std::length_error(\"too many distinct values\");\n    \
    \        it->second = static_cast<int>(balance.size()); balance.push_back(0);\n\
    \        }\n        return it->second;\n    };\n    auto arc = [&](int i) {\n\
    \        const int a = id(q[i]), b = id(p[i]);\n        arcs.emplace_back(a,b);\
    \ leaf.push_back(i);\n        ++balance[a]; --balance[b];\n    };\n    // If the\
    \ hub currently holds q[i], visiting i fixes that leaf and leaves\n    // p[i]\
    \ at the hub: this is a directed transition q[i] -> p[i].\n    arc(hub);  // artificial\
    \ arc 0 closes the circuit through the hub's color\n    for (int i=0; i<n; ++i)\
    \ if (i != hub && p[i] != q[i]) arc(i);\n    if (std::any_of(balance.begin(),balance.end(),[](int\
    \ x){return x!=0;}))\n        return std::nullopt;\n    out.wrong_leaves = arcs.size()-1;\n\
    \    auto trails = minimum_euler_trail_cover(static_cast<int>(ids.size()),arcs,EulerGraph::directed);\n\
    \    for (const auto& tr : trails) {\n        const auto& e=tr.edges;\n      \
    \  auto at = std::find(e.begin(),e.end(),std::size_t{0});\n        if (at != e.end())\
    \ {\n            // Start immediately after the artificial arc; never swap the\
    \ hub with itself.\n            for (auto it=at+1; it!=e.end(); ++it) out.leaves.push_back(leaf[*it]);\n\
    \            for (auto it=e.begin(); it!=at; ++it) out.leaves.push_back(leaf[*it]);\n\
    \        } else {\n            // Temporarily park the hub at the first leaf and\
    \ recover it last.\n            for (auto j:e) out.leaves.push_back(leaf[j]);\n\
    \            out.leaves.push_back(leaf[e.front()]);\n            ++out.external_color_components;\n\
    \        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StarSwapPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StarSwapPlan.hpp.html\n\
    #include \"../graph/EulerTrailCover.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct StarSwapPlan\
    \ {\n    int hub;\n    std::size_t wrong_leaves = 0, external_color_components\
    \ = 0;\n    std::vector<int> leaves; // swap(hub, leaves[j]) in this order\n \
    \   std::size_t count() const { return leaves.size(); }\n};\n\n// The exact minimum\
    \ for swapping through one fixed hub, including equal values.\ntemplate<class\
    \ Seq>\nstd::optional<StarSwapPlan> star_swap_plan(const Seq& p, const Seq& q,\
    \ int hub = 0) {\n    if (p.size() != q.size()) return std::nullopt;\n    if (p.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"too many star vertices\");\n    const int n = static_cast<int>(p.size());\n\
    \    if (hub < 0 || (n ? hub >= n : hub != 0)) throw std::out_of_range(\"star\
    \ hub\");\n    StarSwapPlan out{hub,0,0,{}};\n    if (!n) return out;\n\n    std::map<typename\
    \ Seq::value_type,int> ids;\n    std::vector<int> balance, leaf;\n    std::vector<std::pair<int,int>>\
    \ arcs;\n    auto id = [&](const auto& value) {\n        auto [it,fresh] = ids.try_emplace(value,0);\n\
    \        if (fresh) {\n            if (balance.size() == static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \                throw std::length_error(\"too many distinct values\");\n    \
    \        it->second = static_cast<int>(balance.size()); balance.push_back(0);\n\
    \        }\n        return it->second;\n    };\n    auto arc = [&](int i) {\n\
    \        const int a = id(q[i]), b = id(p[i]);\n        arcs.emplace_back(a,b);\
    \ leaf.push_back(i);\n        ++balance[a]; --balance[b];\n    };\n    // If the\
    \ hub currently holds q[i], visiting i fixes that leaf and leaves\n    // p[i]\
    \ at the hub: this is a directed transition q[i] -> p[i].\n    arc(hub);  // artificial\
    \ arc 0 closes the circuit through the hub's color\n    for (int i=0; i<n; ++i)\
    \ if (i != hub && p[i] != q[i]) arc(i);\n    if (std::any_of(balance.begin(),balance.end(),[](int\
    \ x){return x!=0;}))\n        return std::nullopt;\n    out.wrong_leaves = arcs.size()-1;\n\
    \    auto trails = minimum_euler_trail_cover(static_cast<int>(ids.size()),arcs,EulerGraph::directed);\n\
    \    for (const auto& tr : trails) {\n        const auto& e=tr.edges;\n      \
    \  auto at = std::find(e.begin(),e.end(),std::size_t{0});\n        if (at != e.end())\
    \ {\n            // Start immediately after the artificial arc; never swap the\
    \ hub with itself.\n            for (auto it=at+1; it!=e.end(); ++it) out.leaves.push_back(leaf[*it]);\n\
    \            for (auto it=e.begin(); it!=at; ++it) out.leaves.push_back(leaf[*it]);\n\
    \        } else {\n            // Temporarily park the hub at the first leaf and\
    \ recover it last.\n            for (auto j:e) out.leaves.push_back(leaf[j]);\n\
    \            out.leaves.push_back(leaf[e.front()]);\n            ++out.external_color_components;\n\
    \        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/EulerTrailCover.hpp
  isVerificationFile: false
  path: daily/algorithm/StarSwapPlan.hpp
  requiredBy:
  - tests/daily_star_swap_plan.cpp
  timestamp: '2026-12-24 00:53:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StarSwapPlan.hpp
layout: document
title: "\u56FA\u5B9A\u6DFB\u5B57\u3068\u306E\u4EA4\u63DB\u3060\u3051\u3067\u5217\u3092\
  \u5909\u63DB\u3059\u308B\u6700\u5C0F\u56DE\u6570\uFF08\u91CD\u8907\u53EF\uFF09"
---

## 問題

長さ $N$ の列 $P,Q$ と添字 $h$ が与えられる。1 回の操作で中心 $h$ の値と、それ以外の任意の 1 位置の値を交換できる。$P$ を $Q$ に変える最小回数と交換列を求める。**値は重複してよい。**

例えば $P=(a,a,b), Q=(a,b,a), h=0$ なら 2 回。まず葉 2 と交換し $P=(b,a,a)$、次に葉 1 と交換すればよい。最初から正しい中心を固定したままにする必要はない。

## API

`eez::daily::star_swap_plan(p,q,hub=0)` → `optional<StarSwapPlan>`。長さか値の多重集合が異なれば `nullopt`。成功時の情報：

| メンバー | 意味 |
|---|---|
| `count()` | 最小交換回数 |
| `leaves` | 順に中心と交換する葉の 0 始まり添字 |
| `wrong_leaves` | 最初から目標と異なっていた葉の数 |
| `external_color_components` | 中心にない値のグループを処理するための追加回数 |

`p,q` は同じ型の配列で、値はコピー可能で大小比較と等値比較が整合すること。添字・異なる値の数は `int` の範囲。範囲外の中心は `out_of_range` を送出する。空列同士は便宜上 `hub=0` のみを許し、答えは 0 回。

~~~cpp
#include "daily/algorithm/StarSwapPlan.hpp"
#include <cassert>
#include <string>
int main() {
    using eez::daily::star_swap_plan;
    std::string p="xaabb", q="xbaba";
    auto plan=star_swap_plan(p,q,0);
    // 異なる葉は 2 個。x を一時退避する追加の 1 回が必要。
    assert(plan && plan->wrong_leaves==2 && plan->external_color_components==1);
    assert(plan->count()==3);
    for (int i:plan->leaves) std::swap(p[plan->hub],p[i]);
    assert(p==q);
}
~~~

## なぜ最短か

不一致の葉 $i$ を値の有向辺 $Q_i\to P_i$ とみなす。中心の値が $Q_i$ のときにこの葉を訪ねれば、葉 $i$ を正しくしつつ、中心の値が $P_i$ に変わる。さらに中心自身の仮想辺 $Q_h\to P_h$ を 1 本だけ足す。多重集合が一致するとき、すべての値の入次数と出次数は一致する。

最小回数は **不一致の葉数 $+$ 仮想辺を含まない有向グラフの弱連結成分数**（辺を持つ成分だけ数える）。

- 構成：各成分のオイラー閉路を 1 本とる。中心の成分では仮想辺の直後から回り、実辺に対応する葉を順に訪ねてすべて 1 回で直せる。他の成分では最初の葉に中心の値を一時退避し、残りの葉を順に直した後、最初の葉をもう一度訪ねて中心を復元する。
- 下界：不一致の各葉は少なくとも 1 回訪ねる必要がある。さらに、中心が外部成分の値を初めて得る交換を考える。その葉に置かれたのは成分外の値で、目標の値は成分内なので、もう一度訪ねる必要がある。初回に使った葉がもともと一致していた場合も、不一致の葉数とは別の訪問が必要になる。この追加の訪問は成分ごとに異なる。

## 計算量

値の圧縮に $O(N\log N)$ 時間、オイラー閉路と最短手順の構築に $O(N)$ 時間。空間は $O(N)$。値のコピー・比較を定数時間とする。
