---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_18.cpp
    title: tests/multiset_expansion_18.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_18_samples.cpp
    title: tests/multiset_expansion_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WarehouseStallSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WarehouseStallSelection.hpp
  bundledCode: "#line 2 \"daily/algorithm/WarehouseStallSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WarehouseStallSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct WarehouseStallPlan {\n    std::int64_t total_cost;\n  \
    \  std::size_t warehouse;\n};\ninline std::optional<WarehouseStallPlan>\nwarehouse_stall_selection(std::span<const\
    \ std::pair<std::int32_t, std::uint32_t>> sites, std::size_t k) {\n    if (sites.size()\
    \ > 1000000)\n        throw std::length_error(\"site count\");\n    std::size_t\
    \ n = sites.size();\n    if (k >= n)\n        return std::nullopt;\n    using\
    \ L = std::int64_t;\n    std::vector<std::size_t> p(n);\n    std::iota(p.begin(),\
    \ p.end(), std::size_t(0));\n    std::sort(p.begin(), p.end(),\n             \
    \ [&](auto i, auto j) { return std::tie(sites[i].first, i) < std::tie(sites[j].first,\
    \ j); });\n    std::vector<L> left(n), right(n);\n    auto side = [&](bool rev,\
    \ std::size_t need, auto &out) {\n        std::priority_queue<L> h;\n        L\
    \ sum = 0;\n        for (std::size_t z = 0; z < n; ++z) {\n            auto i\
    \ = rev ? n - 1 - z : z;\n            auto [x, c] = sites[p[i]];\n           \
    \ L pos = rev ? L(x) : -L(x);\n            out[i] = sum - pos * static_cast<L>(need);\n\
    \            auto v = L(c) + pos;\n            h.push(v);\n            sum +=\
    \ v;\n            if (h.size() > need) {\n                sum -= h.top();\n  \
    \              h.pop();\n            }\n        }\n    };\n    std::size_t a =\
    \ k / 2, b = k - a;\n    side(false, a, left);\n    side(true, b, right);\n  \
    \  WarehouseStallPlan best{std::numeric_limits<L>::max(), 0};\n    for (std::size_t\
    \ i = a; i < n - b; ++i) {\n        L val = left[i] + right[i] + sites[p[i]].second;\n\
    \        if (val < best.total_cost)\n            best = {val, p[i]};\n    }\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WarehouseStallSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WarehouseStallSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct WarehouseStallPlan {\n    std::int64_t total_cost;\n  \
    \  std::size_t warehouse;\n};\ninline std::optional<WarehouseStallPlan>\nwarehouse_stall_selection(std::span<const\
    \ std::pair<std::int32_t, std::uint32_t>> sites, std::size_t k) {\n    if (sites.size()\
    \ > 1000000)\n        throw std::length_error(\"site count\");\n    std::size_t\
    \ n = sites.size();\n    if (k >= n)\n        return std::nullopt;\n    using\
    \ L = std::int64_t;\n    std::vector<std::size_t> p(n);\n    std::iota(p.begin(),\
    \ p.end(), std::size_t(0));\n    std::sort(p.begin(), p.end(),\n             \
    \ [&](auto i, auto j) { return std::tie(sites[i].first, i) < std::tie(sites[j].first,\
    \ j); });\n    std::vector<L> left(n), right(n);\n    auto side = [&](bool rev,\
    \ std::size_t need, auto &out) {\n        std::priority_queue<L> h;\n        L\
    \ sum = 0;\n        for (std::size_t z = 0; z < n; ++z) {\n            auto i\
    \ = rev ? n - 1 - z : z;\n            auto [x, c] = sites[p[i]];\n           \
    \ L pos = rev ? L(x) : -L(x);\n            out[i] = sum - pos * static_cast<L>(need);\n\
    \            auto v = L(c) + pos;\n            h.push(v);\n            sum +=\
    \ v;\n            if (h.size() > need) {\n                sum -= h.top();\n  \
    \              h.pop();\n            }\n        }\n    };\n    std::size_t a =\
    \ k / 2, b = k - a;\n    side(false, a, left);\n    side(true, b, right);\n  \
    \  WarehouseStallPlan best{std::numeric_limits<L>::max(), 0};\n    for (std::size_t\
    \ i = a; i < n - b; ++i) {\n        L val = left[i] + right[i] + sites[p[i]].second;\n\
    \        if (val < best.total_cost)\n            best = {val, p[i]};\n    }\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WarehouseStallSelection.hpp
  requiredBy:
  - tests/multiset_expansion_18_samples.cpp
  - tests/multiset_expansion_18.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WarehouseStallSelection.hpp
layout: document
title: "\u5EFA\u8A2D\u8CBB\u306E\u7570\u306A\u308B\u5019\u88DC\u5730\u304B\u3089\u5009\
  \u5EAB\u4E00\u304B\u6240\u3068\u5E97\u8217\u3092\u9078\u3073\u3001\u5009\u5EAB\u307E\
  \u3067\u306E\u8DDD\u96E2\u8CBB\u3092\u542B\u3081\u3066\u6700\u5C0F\u5316\u3059\u308B"
---

直線上の各候補地に位置と建設費がある。異なる場所に倉庫一つと $K$ 店舗を建てると、全建設費に各店舗と倉庫の距離を加えた金額がかかる。 最小費用と、それを実現する倉庫の元添字を返す。

## API

`warehouse_stall_selection(sites,k)`。位置は符号付き32ビット、建設費は32ビット非負、100万地点以下。同座標の別区画にも対応する。$K+1$ 地点なければ `nullopt`。

~~~cpp
#include "daily/algorithm/WarehouseStallSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::uint32_t>> a{ {0,4},{5,1},{8,2} }; auto z=warehouse_stall_selection(a,2); assert(z && z->total_cost==15 && z->warehouse==1);
}
~~~

## 正当性と計算量

選ぶ地点を固定すると建設費は不変なので、下側の中央値を倉庫にしてよい。候補 $x$ につき左から $\lfloor K/2\rfloor$ 件、右から残りを選ぶ。左の実効費用は $c_i-x_i+x$、右は $c_i+x_i-x$。両側から走査し、最大ヒープに各側の最小所定件数を保てば全候補に対する和が求まる。

候補数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
