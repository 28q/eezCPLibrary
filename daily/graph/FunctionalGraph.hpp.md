---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/dynamic_functional_graph_fold.cpp
    title: benchmarks/dynamic_functional_graph_fold.cpp
  - icon: ':warning:'
    path: daily/graph/FunctionalGraphFold.hpp
    title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u30B8\u30E3\u30F3\u30D7\u30FB\u9806\
      \u5E8F\u4ED8\u304D\u96C6\u7D04\u30FB\u5230\u9054\u5468\u671F"
  - icon: ':warning:'
    path: daily/graph/FunctionalRendezvous.hpp
    title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u56FA\u5B9A\u6B69\u5E45\u306B\u3088\
      \u308B\u6700\u5C0F\u540C\u6642\u5230\u9054\u6642\u523B"
  - icon: ':warning:'
    path: tests/daily_directed_core.cpp
    title: tests/daily_directed_core.cpp
  - icon: ':warning:'
    path: tests/daily_rendezvous_and_routing.cpp
    title: tests/daily_rendezvous_and_routing.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_functional_graph_fold.cpp
    title: tests/fast_dynamic_functional_graph_fold.cpp
  - icon: ':warning:'
    path: tests/functional_graph_fold.cpp
    title: tests/functional_graph_fold.cpp
  - icon: ':warning:'
    path: verify/custom/functional_graph_fold.cpp
    title: verify/custom/functional_graph_fold.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraph.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FunctionalGraph.hpp
  bundledCode: "#line 2 \"daily/graph/FunctionalGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraph.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class FunctionalGraph {\n    template<class, class> friend class FunctionalGraphFold;\n\
    \    using U = std::uint64_t;\n    using Size = std::size_t;\n    struct Vertex\
    \ { int depth = 0, jump = 0, cycle = -1, pos = 0; };\n    std::vector<int> next_,\
    \ cyclic_;\n    std::vector<Vertex> data_;\n    std::vector<std::pair<int, int>>\
    \ cycles_; // (offset, length) in successor order.\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<Size>(v) >= next_.size())\n            throw\
    \ std::out_of_range(\"functional graph vertex outside graph\");\n    }\n\n   \
    \ template<class Visit>\n    int tail(int v, int target, Visit visit) const {\n\
    \        while (data_[v].depth > target) {\n            const int up = data_[v].jump;\n\
    \            bool block = data_[up].depth >= target;\n            visit(v, block);\n\
    \            v = block ? up : next_[v];\n        }\n        return v;\n    }\n\
    \    template<class BuildBlock>\n    FunctionalGraph(std::span<const int> successor,\
    \ BuildBlock build) {\n        if (successor.size() > static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many functional graph vertices\");\n\
    \        const int n = static_cast<int>(successor.size());\n        next_.assign(successor.begin(),\
    \ successor.end());\n        data_.resize(n);\n        std::vector<int> indegree(n),\
    \ peeled;\n        peeled.reserve(n);\n        for (int w : successor) { check(w);\
    \ ++indegree[w]; }\n        for (int v = 0; v < n; ++v) if (!indegree[v]) peeled.push_back(v);\n\
    \        for (Size i = 0; i < peeled.size(); ++i) {\n            const int w =\
    \ next_[peeled[i]];\n            if (--indegree[w] == 0) peeled.push_back(w);\n\
    \        }\n        for (int v = 0; v < n; ++v) {\n            if (!indegree[v]\
    \ || data_[v].cycle != -1) continue;\n            const int c = static_cast<int>(cycles_.size()),\
    \ off = static_cast<int>(cyclic_.size());\n            int w = v;\n          \
    \  do {\n                data_[w] = {0, w, c, static_cast<int>(cyclic_.size())\
    \ - off};\n                cyclic_.push_back(w);\n                w = next_[w];\n\
    \            } while (w != v);\n            cycles_.emplace_back(off, static_cast<int>(cyclic_.size())\
    \ - off);\n        }\n        for (auto it = peeled.rbegin(); it != peeled.rend();\
    \ ++it) {\n            const int v = *it, p = next_[v], a = data_[p].jump, b =\
    \ data_[a].jump;\n            data_[v] = {data_[p].depth + 1, p, data_[p].cycle,\
    \ data_[p].pos};\n            // Merge equal adjacent tail blocks (lengths 1,\
    \ 3, 7, ...).\n            if (data_[p].depth - data_[a].depth == data_[a].depth\
    \ - data_[b].depth) {\n                data_[v].jump = b;\n                build(v,\
    \ p, a, true);\n            } else build(v, p, a, false);\n        }\n    }\n\
    public:\n    explicit FunctionalGraph(std::span<const int> successor)\n      \
    \  : FunctionalGraph(successor, [](int,int,int,bool){}) {}\n    int size() const\
    \ { return static_cast<int>(next_.size()); }\n    int cycle_count() const { return\
    \ static_cast<int>(cycles_.size()); }\n    int cycle_id(int v) const { check(v);\
    \ return data_[v].cycle; }\n    int depth(int v) const { check(v); return data_[v].depth;\
    \ }\n    int entry(int v) const {\n        check(v); const auto& d = data_[v];\n\
    \        return cyclic_[cycles_[d.cycle].first + d.pos];\n    }\n    std::span<const\
    \ int> cycle(int id) const {\n        const auto [off,len] = cycles_.at(id);\n\
    \        return std::span<const int>(cyclic_).subspan(off,len);\n    }\n    int\
    \ jump(int v, U steps) const {\n        check(v);\n        const U depth = data_[v].depth;\n\
    \        if (steps < depth) return tail(v, static_cast<int>(depth - steps), [](int,bool){});\n\
    \        const auto& d = data_[v];\n        const auto [start, length] = cycles_[d.cycle];\n\
    \        return cyclic_[start + (U(d.pos) + (steps - depth) % length) % length];\n\
    \    }\n\n    // First time at target; -1 if unreachable.\n    int distance(int\
    \ from, int target) const {\n        check(from); check(target);\n        const\
    \ auto& a = data_[from]; const auto& b = data_[target];\n        if (a.cycle !=\
    \ b.cycle) return -1;\n        if (b.depth) {\n            if (a.depth < b.depth\
    \ || tail(from, b.depth, [](int,bool){}) != target) return -1;\n            return\
    \ a.depth - b.depth;\n        }\n        const U len = cycles_[a.cycle].second;\n\
    \        return static_cast<int>(U(a.depth) + (U(b.pos) + len - a.pos) % len);\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FunctionalGraph.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraph.hpp.html\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class FunctionalGraph {\n    template<class, class> friend class FunctionalGraphFold;\n\
    \    using U = std::uint64_t;\n    using Size = std::size_t;\n    struct Vertex\
    \ { int depth = 0, jump = 0, cycle = -1, pos = 0; };\n    std::vector<int> next_,\
    \ cyclic_;\n    std::vector<Vertex> data_;\n    std::vector<std::pair<int, int>>\
    \ cycles_; // (offset, length) in successor order.\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<Size>(v) >= next_.size())\n            throw\
    \ std::out_of_range(\"functional graph vertex outside graph\");\n    }\n\n   \
    \ template<class Visit>\n    int tail(int v, int target, Visit visit) const {\n\
    \        while (data_[v].depth > target) {\n            const int up = data_[v].jump;\n\
    \            bool block = data_[up].depth >= target;\n            visit(v, block);\n\
    \            v = block ? up : next_[v];\n        }\n        return v;\n    }\n\
    \    template<class BuildBlock>\n    FunctionalGraph(std::span<const int> successor,\
    \ BuildBlock build) {\n        if (successor.size() > static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many functional graph vertices\");\n\
    \        const int n = static_cast<int>(successor.size());\n        next_.assign(successor.begin(),\
    \ successor.end());\n        data_.resize(n);\n        std::vector<int> indegree(n),\
    \ peeled;\n        peeled.reserve(n);\n        for (int w : successor) { check(w);\
    \ ++indegree[w]; }\n        for (int v = 0; v < n; ++v) if (!indegree[v]) peeled.push_back(v);\n\
    \        for (Size i = 0; i < peeled.size(); ++i) {\n            const int w =\
    \ next_[peeled[i]];\n            if (--indegree[w] == 0) peeled.push_back(w);\n\
    \        }\n        for (int v = 0; v < n; ++v) {\n            if (!indegree[v]\
    \ || data_[v].cycle != -1) continue;\n            const int c = static_cast<int>(cycles_.size()),\
    \ off = static_cast<int>(cyclic_.size());\n            int w = v;\n          \
    \  do {\n                data_[w] = {0, w, c, static_cast<int>(cyclic_.size())\
    \ - off};\n                cyclic_.push_back(w);\n                w = next_[w];\n\
    \            } while (w != v);\n            cycles_.emplace_back(off, static_cast<int>(cyclic_.size())\
    \ - off);\n        }\n        for (auto it = peeled.rbegin(); it != peeled.rend();\
    \ ++it) {\n            const int v = *it, p = next_[v], a = data_[p].jump, b =\
    \ data_[a].jump;\n            data_[v] = {data_[p].depth + 1, p, data_[p].cycle,\
    \ data_[p].pos};\n            // Merge equal adjacent tail blocks (lengths 1,\
    \ 3, 7, ...).\n            if (data_[p].depth - data_[a].depth == data_[a].depth\
    \ - data_[b].depth) {\n                data_[v].jump = b;\n                build(v,\
    \ p, a, true);\n            } else build(v, p, a, false);\n        }\n    }\n\
    public:\n    explicit FunctionalGraph(std::span<const int> successor)\n      \
    \  : FunctionalGraph(successor, [](int,int,int,bool){}) {}\n    int size() const\
    \ { return static_cast<int>(next_.size()); }\n    int cycle_count() const { return\
    \ static_cast<int>(cycles_.size()); }\n    int cycle_id(int v) const { check(v);\
    \ return data_[v].cycle; }\n    int depth(int v) const { check(v); return data_[v].depth;\
    \ }\n    int entry(int v) const {\n        check(v); const auto& d = data_[v];\n\
    \        return cyclic_[cycles_[d.cycle].first + d.pos];\n    }\n    std::span<const\
    \ int> cycle(int id) const {\n        const auto [off,len] = cycles_.at(id);\n\
    \        return std::span<const int>(cyclic_).subspan(off,len);\n    }\n    int\
    \ jump(int v, U steps) const {\n        check(v);\n        const U depth = data_[v].depth;\n\
    \        if (steps < depth) return tail(v, static_cast<int>(depth - steps), [](int,bool){});\n\
    \        const auto& d = data_[v];\n        const auto [start, length] = cycles_[d.cycle];\n\
    \        return cyclic_[start + (U(d.pos) + (steps - depth) % length) % length];\n\
    \    }\n\n    // First time at target; -1 if unreachable.\n    int distance(int\
    \ from, int target) const {\n        check(from); check(target);\n        const\
    \ auto& a = data_[from]; const auto& b = data_[target];\n        if (a.cycle !=\
    \ b.cycle) return -1;\n        if (b.depth) {\n            if (a.depth < b.depth\
    \ || tail(from, b.depth, [](int,bool){}) != target) return -1;\n            return\
    \ a.depth - b.depth;\n        }\n        const U len = cycles_[a.cycle].second;\n\
    \        return static_cast<int>(U(a.depth) + (U(b.pos) + len - a.pos) % len);\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/FunctionalGraph.hpp
  requiredBy:
  - benchmarks/dynamic_functional_graph_fold.cpp
  - daily/graph/FunctionalGraphFold.hpp
  - daily/graph/FunctionalRendezvous.hpp
  - verify/custom/functional_graph_fold.cpp
  - tests/functional_graph_fold.cpp
  - tests/fast_dynamic_functional_graph_fold.cpp
  - tests/daily_rendezvous_and_routing.cpp
  - tests/daily_directed_core.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/FunctionalGraph.hpp
layout: document
title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u9589\u8DEF\u5206\u89E3\u30FB\u30B8\u30E3\
  \u30F3\u30D7\u30FB\u8DDD\u96E2"
---

各頂点の移動先が一つずつ定まった有向グラフに対して、指定回数進んだ先、指定頂点への初到達歩数、到達する閉路を求める。

## API

- `FunctionalGraph(next)`：$0$ 始まりの移動先を並べた整数列を渡す。入力はコピーし、空列も構築できます。移動先や照会する頂点・閉路番号が範囲外なら `std::out_of_range`。
- `jump(v, k)`：ちょうど $k$ 歩進んだ頂点。$k$ は `uint64_t`。`distance(v, w)`：$w$ に初めて到達するまでの歩数（到達不能は −1）。
- `depth(v)` と `entry(v)`：最初に閉路に入るまでの歩数と、そのときの頂点。閉路上では 0 と自分自身。
- `size()`、`cycle_count()` は頂点数・閉路数。`cycle_id(v)` で到達する閉路の番号を得る。
- `cycle(id)` は移動順の `span<const int>`。寿命はグラフに従う。閉路長はその `size()`。返される列の先頭や閉路番号を、頂点番号順とは仮定しないでください。

## 計算量

構築・領域 $$O(N)$$、照会は最悪 $$O(\log N)$$（$N=1$ では定数時間）。`jump(v,k)` は $k\geq\mathrm{depth}(v)$、`distance(v,w)` は $w$ が閉路上または別の閉路に属する場合に $\mathrm{O}(1)$。閉路情報の取得は $\mathrm{O}(1)$。

入次数が 0 の頂点を剥がし、残った各閉路を移動順に格納する。尾のジャンプには頂点ごとに一つのスキップ先を使う。辺ラベルを順に集約する場合は `FunctionalGraphFold` を使う。

```cpp
#include "daily/graph/FunctionalGraph.hpp"
#include <cassert>
using namespace eez::daily;
int main() {
    FunctionalGraph f(std::vector<int>{1, 2, 1, 2});
    assert(f.entry(0) == 1 && f.depth(0) == 1);
    assert(f.distance(0, 3) == -1 && f.jump(3, 3) == 2);
}
```
