---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_required_edge_walk.cpp
    title: tests/daily_required_edge_walk.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/RequiredEdgeWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/RequiredEdgeWalk.hpp
  bundledCode: "#line 2 \"daily/graph/RequiredEdgeWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/RequiredEdgeWalk.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct RequiredWalkEdge {\n    int from, to;\n    long long cost;\n   \
    \ bool reversible = false; // Reverse traversal has the same cost.\n};\nstruct\
    \ RequiredWalkStep { std::size_t index; bool reversed; };\nstruct RequiredEdgeWalk\
    \ { long long cost; std::vector<RequiredWalkStep> service; };\n\n// distance(u,v)\
    \ returns an optional nonnegative shortest-walk cost (or nullopt).\n// Each request\
    \ must be serviced by a distinct traversal, even for repeated requests.\ntemplate<class\
    \ Distance>\nstd::optional<RequiredEdgeWalk> minimum_required_edge_walk(\n   \
    \ int source, int target, std::span<const RequiredWalkEdge> required, Distance\
    \ distance) {\n    using U = unsigned long long;\n    constexpr U large = static_cast<U>(std::numeric_limits<long\
    \ long>::max()) + 1;\n    constexpr U none = std::numeric_limits<U>::max();\n\
    \    auto add = [](U a, U b) -> U {\n        if (a == none || b == none) return\
    \ none;\n        return b >= large - a ? large : a + b;\n    };\n    auto link\
    \ = [&](int u,int v) -> U {\n        const std::optional<long long> w = distance(u,v);\n\
    \        if (!w) return none;\n        if (*w < 0) throw std::invalid_argument(\"\
    negative connecting distance\");\n        return static_cast<U>(*w);\n    };\n\
    \    if (required.size() > 16) throw std::length_error(\"at most 16 required edge\
    \ requests\");\n    if (required.empty()) {\n        const auto d = link(source,target);\n\
    \        return d == none ? std::nullopt : std::optional{RequiredEdgeWalk{static_cast<long\
    \ long>(d),{}}};\n    }\n    struct Option { int from, to; U cost; unsigned bit;\
    \ bool reversed; };\n    std::vector<Option> options;\n    for (std::size_t i\
    \ = 0; i < required.size(); ++i) {\n        auto [u,v,w,rev] = required[i];\n\
    \        if (w < 0) throw std::invalid_argument(\"negative required edge cost\"\
    );\n        options.push_back({u,v,static_cast<U>(w),1u<<i,false});\n        if\
    \ (rev && u != v) options.push_back({v,u,static_cast<U>(w),1u<<i,true});\n   \
    \ }\n    const std::size_t q = options.size();\n    std::vector<U> links(q*q,none),\
    \ tail(q);\n    const unsigned full = (1u<<required.size())-1;\n    std::vector<U>\
    \ dp((full+1)*q,none);\n    std::vector<int> prev(dp.size(),-1);\n    for (std::size_t\
    \ i = 0; i < q; ++i) {\n        const auto a = options[i];\n        dp[a.bit*q+i]\
    \ = add(link(source,a.from),a.cost);\n        tail[i] = link(a.to,target);\n \
    \       for (std::size_t j = 0; j < q; ++j) {\n            const auto b = options[j];\n\
    \            if (a.bit != b.bit) links[i*q+j] = add(link(a.to,b.from),b.cost);\n\
    \        }\n    }\n    for (unsigned mask = 1; mask < full; ++mask) for (std::size_t\
    \ i = 0; i < q; ++i) {\n        const U d = dp[mask*q+i];\n        if (d == none)\
    \ continue;\n        for (std::size_t j = 0; j < q; ++j) if (!(mask&options[j].bit))\
    \ {\n            const auto id = (mask|options[j].bit)*q+j;\n            const\
    \ U next = add(d,links[i*q+j]);\n            if (next < dp[id]) { dp[id] = next;\
    \ prev[id] = static_cast<int>(i); }\n        }\n    }\n    U best = none;\n  \
    \  int end = -1;\n    for (std::size_t i = 0; i < q; ++i) {\n        const U cost\
    \ = add(dp[full*q+i],tail[i]);\n        if (cost < best) { best = cost; end =\
    \ static_cast<int>(i); }\n    }\n    if (best == none) return std::nullopt;\n\
    \    if (best == large) throw std::overflow_error(\"minimum required edge walk\
    \ cost overflow\");\n    RequiredEdgeWalk result{static_cast<long long>(best),{}};\n\
    \    for (unsigned mask = full; end >= 0;) {\n        const auto opt = options[end];\n\
    \        std::size_t index = 0;\n        while ((1u<<index) != opt.bit) ++index;\n\
    \        result.service.push_back({index,opt.reversed});\n        const int p\
    \ = prev[mask*q+end];\n        mask ^= opt.bit;\n        end = p;\n    }\n   \
    \ std::reverse(result.service.begin(),result.service.end());\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/RequiredEdgeWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/RequiredEdgeWalk.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct RequiredWalkEdge {\n    int from, to;\n    long long cost;\n   \
    \ bool reversible = false; // Reverse traversal has the same cost.\n};\nstruct\
    \ RequiredWalkStep { std::size_t index; bool reversed; };\nstruct RequiredEdgeWalk\
    \ { long long cost; std::vector<RequiredWalkStep> service; };\n\n// distance(u,v)\
    \ returns an optional nonnegative shortest-walk cost (or nullopt).\n// Each request\
    \ must be serviced by a distinct traversal, even for repeated requests.\ntemplate<class\
    \ Distance>\nstd::optional<RequiredEdgeWalk> minimum_required_edge_walk(\n   \
    \ int source, int target, std::span<const RequiredWalkEdge> required, Distance\
    \ distance) {\n    using U = unsigned long long;\n    constexpr U large = static_cast<U>(std::numeric_limits<long\
    \ long>::max()) + 1;\n    constexpr U none = std::numeric_limits<U>::max();\n\
    \    auto add = [](U a, U b) -> U {\n        if (a == none || b == none) return\
    \ none;\n        return b >= large - a ? large : a + b;\n    };\n    auto link\
    \ = [&](int u,int v) -> U {\n        const std::optional<long long> w = distance(u,v);\n\
    \        if (!w) return none;\n        if (*w < 0) throw std::invalid_argument(\"\
    negative connecting distance\");\n        return static_cast<U>(*w);\n    };\n\
    \    if (required.size() > 16) throw std::length_error(\"at most 16 required edge\
    \ requests\");\n    if (required.empty()) {\n        const auto d = link(source,target);\n\
    \        return d == none ? std::nullopt : std::optional{RequiredEdgeWalk{static_cast<long\
    \ long>(d),{}}};\n    }\n    struct Option { int from, to; U cost; unsigned bit;\
    \ bool reversed; };\n    std::vector<Option> options;\n    for (std::size_t i\
    \ = 0; i < required.size(); ++i) {\n        auto [u,v,w,rev] = required[i];\n\
    \        if (w < 0) throw std::invalid_argument(\"negative required edge cost\"\
    );\n        options.push_back({u,v,static_cast<U>(w),1u<<i,false});\n        if\
    \ (rev && u != v) options.push_back({v,u,static_cast<U>(w),1u<<i,true});\n   \
    \ }\n    const std::size_t q = options.size();\n    std::vector<U> links(q*q,none),\
    \ tail(q);\n    const unsigned full = (1u<<required.size())-1;\n    std::vector<U>\
    \ dp((full+1)*q,none);\n    std::vector<int> prev(dp.size(),-1);\n    for (std::size_t\
    \ i = 0; i < q; ++i) {\n        const auto a = options[i];\n        dp[a.bit*q+i]\
    \ = add(link(source,a.from),a.cost);\n        tail[i] = link(a.to,target);\n \
    \       for (std::size_t j = 0; j < q; ++j) {\n            const auto b = options[j];\n\
    \            if (a.bit != b.bit) links[i*q+j] = add(link(a.to,b.from),b.cost);\n\
    \        }\n    }\n    for (unsigned mask = 1; mask < full; ++mask) for (std::size_t\
    \ i = 0; i < q; ++i) {\n        const U d = dp[mask*q+i];\n        if (d == none)\
    \ continue;\n        for (std::size_t j = 0; j < q; ++j) if (!(mask&options[j].bit))\
    \ {\n            const auto id = (mask|options[j].bit)*q+j;\n            const\
    \ U next = add(d,links[i*q+j]);\n            if (next < dp[id]) { dp[id] = next;\
    \ prev[id] = static_cast<int>(i); }\n        }\n    }\n    U best = none;\n  \
    \  int end = -1;\n    for (std::size_t i = 0; i < q; ++i) {\n        const U cost\
    \ = add(dp[full*q+i],tail[i]);\n        if (cost < best) { best = cost; end =\
    \ static_cast<int>(i); }\n    }\n    if (best == none) return std::nullopt;\n\
    \    if (best == large) throw std::overflow_error(\"minimum required edge walk\
    \ cost overflow\");\n    RequiredEdgeWalk result{static_cast<long long>(best),{}};\n\
    \    for (unsigned mask = full; end >= 0;) {\n        const auto opt = options[end];\n\
    \        std::size_t index = 0;\n        while ((1u<<index) != opt.bit) ++index;\n\
    \        result.service.push_back({index,opt.reversed});\n        const int p\
    \ = prev[mask*q+end];\n        mask ^= opt.bit;\n        end = p;\n    }\n   \
    \ std::reverse(result.service.begin(),result.service.end());\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/RequiredEdgeWalk.hpp
  requiredBy:
  - tests/daily_required_edge_walk.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/RequiredEdgeWalk.hpp
layout: document
title: "\u6307\u5B9A\u8FBA\u3092\u901A\u308B\u6700\u77ED\u6B69\u9053 (RequiredEdgeWalk)"
---

非負重み付きグラフ、始点と終点、通過が必須の辺が与えられる。全ての指定辺を通る始点から終点への歩道の最小費用を求める。

## 問題例

複数の橋をすべて渡る移動について、順序と各橋を渡る向きを自由にして最小費用を求める。[ABC369 E](https://atcoder.jp/contests/abc369/tasks/abc369_e) のように指定辺だけがクエリごとに変わる場合、通常の最短距離を使い回せる。

## API

- `minimum_required_edge_walk(s, t, required, distance)`: 各 `RequiredWalkEdge{from,to,cost,reversible}` を通る。`reversible` が真なら同じ費用で逆向きも許す。
- `distance(u,v)` は非負の通常の最短距離を返し、到達不能なら `nullopt`。指定辺も通常の移動に使ってよい。
- 到達不能なら `nullopt`、可能なら `cost` と指定辺を通る順序 `service`。各要素は入力順の `index` と逆向きかどうかを表す `reversed`。同じ辺の複数指定は別々の通過を要求する。
- `service` は全歩道ではない。必要なら隣接する指定辺の間を元の最短経路で補う。指定が 17 件以上なら `std::length_error`。指定辺や照会した距離が負なら `std::invalid_argument`。歩道が存在しても最小費用が `long long` に収まらない場合は `std::overflow_error`。

## 計算量

時間 $O(2^K K^2)$、領域 $O(2^K K)$。
$K$ は指定辺数。距離計算を別として、距離関数の呼び出しは $O(K^2)$。指定辺がない場合は始点・終点間の距離だけを問い合わせます。 C++20、AVX2 不要です。

指定辺を通過する順序と向きを部分集合 DP で求める。連続する指定辺の間は、通常の最短歩道で結ぶ。

```cpp
#include "daily/graph/RequiredEdgeWalk.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<RequiredWalkEdge> edges{ {3,1,2,true} };
        const auto a = minimum_required_edge_walk(0,3,edges,[](int u,int v) {
            return std::optional<long long>{u < v ? v-u : u-v};
        });
        assert(a && a->cost == 3 && a->service[0].reversed);
}
```
