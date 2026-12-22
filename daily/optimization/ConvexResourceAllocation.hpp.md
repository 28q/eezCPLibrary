---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_assignment_and_schedules.cpp
    title: tests/daily_assignment_and_schedules.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/ConvexResourceAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ConvexResourceAllocation.hpp
  bundledCode: "#line 2 \"daily/optimization/ConvexResourceAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/ConvexResourceAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct ResourceBounds\
    \ { std::uint64_t lower, upper; };\nstruct ConvexResourceAllocationResult {\n\
    \    std::vector<std::uint64_t> amount;\n    std::optional<std::int64_t> last_marginal;\n\
    };\n\n// marginal(i,j) is the gain in cost from increasing amount i from j to\
    \ j+1,\n// and must be nondecreasing in j. Exact total amount is required.\ntemplate<class\
    \ Marginal>\nstd::optional<ConvexResourceAllocationResult> convex_resource_allocation(\n\
    \    std::span<const ResourceBounds> bounds, std::uint64_t total, Marginal marginal)\
    \ {\n    using U = std::uint64_t;\n    using I = std::int64_t;\n    ConvexResourceAllocationResult\
    \ result;\n    for (auto b : bounds)\n        if (b.upper < b.lower) throw std::invalid_argument(\"\
    resource bounds\");\n    U need = total;\n    for (auto b : bounds) {\n      \
    \  if (b.lower > need) return std::nullopt;\n        need -= b.lower;\n      \
    \  result.amount.push_back(b.lower);\n    }\n    if (!need) return result;\n \
    \   U capacity = 0;\n    for (auto b : bounds) capacity += std::min(need - capacity,\
    \ b.upper - b.lower);\n    if (capacity < need) return std::nullopt;\n    const\
    \ auto prefix = [&](std::size_t i, I threshold, bool strict) {\n        auto [a,b]\
    \ = bounds[i];\n        while (a < b) {\n            const auto m = std::midpoint(a,b);\n\
    \            const I x = marginal(i,m);\n            if (x < threshold || (!strict\
    \ && x == threshold)) a = m + 1;\n            else b = m;\n        }\n       \
    \ return a - bounds[i].lower;\n    };\n    I lo = std::numeric_limits<I>::min(),\
    \ hi = std::numeric_limits<I>::max();\n    while (lo < hi) {\n        const I\
    \ mid = std::midpoint(lo,hi);\n        U count = 0;\n        for (std::size_t\
    \ i=0;i<bounds.size() && count<need;++i)\n            count += std::min(need-count,prefix(i,mid,false));\n\
    \        if (count >= need) hi = mid;\n        else lo = mid + 1;\n    }\n   \
    \ result.last_marginal = lo;\n    for (std::size_t i=0;i<bounds.size();++i) {\n\
    \        const auto amount = prefix(i,lo,true);\n        result.amount[i] += amount;\n\
    \        need -= amount; // The minimal threshold guarantees sum(strictly cheaper)\
    \ < original need.\n    }\n    for (std::size_t i=0;i<bounds.size() && need;++i)\
    \ {\n        const auto extra = std::min(need, prefix(i,lo,false) - (result.amount[i]-bounds[i].lower));\n\
    \        result.amount[i] += extra;\n        need -= extra;\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ConvexResourceAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/ConvexResourceAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct ResourceBounds\
    \ { std::uint64_t lower, upper; };\nstruct ConvexResourceAllocationResult {\n\
    \    std::vector<std::uint64_t> amount;\n    std::optional<std::int64_t> last_marginal;\n\
    };\n\n// marginal(i,j) is the gain in cost from increasing amount i from j to\
    \ j+1,\n// and must be nondecreasing in j. Exact total amount is required.\ntemplate<class\
    \ Marginal>\nstd::optional<ConvexResourceAllocationResult> convex_resource_allocation(\n\
    \    std::span<const ResourceBounds> bounds, std::uint64_t total, Marginal marginal)\
    \ {\n    using U = std::uint64_t;\n    using I = std::int64_t;\n    ConvexResourceAllocationResult\
    \ result;\n    for (auto b : bounds)\n        if (b.upper < b.lower) throw std::invalid_argument(\"\
    resource bounds\");\n    U need = total;\n    for (auto b : bounds) {\n      \
    \  if (b.lower > need) return std::nullopt;\n        need -= b.lower;\n      \
    \  result.amount.push_back(b.lower);\n    }\n    if (!need) return result;\n \
    \   U capacity = 0;\n    for (auto b : bounds) capacity += std::min(need - capacity,\
    \ b.upper - b.lower);\n    if (capacity < need) return std::nullopt;\n    const\
    \ auto prefix = [&](std::size_t i, I threshold, bool strict) {\n        auto [a,b]\
    \ = bounds[i];\n        while (a < b) {\n            const auto m = std::midpoint(a,b);\n\
    \            const I x = marginal(i,m);\n            if (x < threshold || (!strict\
    \ && x == threshold)) a = m + 1;\n            else b = m;\n        }\n       \
    \ return a - bounds[i].lower;\n    };\n    I lo = std::numeric_limits<I>::min(),\
    \ hi = std::numeric_limits<I>::max();\n    while (lo < hi) {\n        const I\
    \ mid = std::midpoint(lo,hi);\n        U count = 0;\n        for (std::size_t\
    \ i=0;i<bounds.size() && count<need;++i)\n            count += std::min(need-count,prefix(i,mid,false));\n\
    \        if (count >= need) hi = mid;\n        else lo = mid + 1;\n    }\n   \
    \ result.last_marginal = lo;\n    for (std::size_t i=0;i<bounds.size();++i) {\n\
    \        const auto amount = prefix(i,lo,true);\n        result.amount[i] += amount;\n\
    \        need -= amount; // The minimal threshold guarantees sum(strictly cheaper)\
    \ < original need.\n    }\n    for (std::size_t i=0;i<bounds.size() && need;++i)\
    \ {\n        const auto extra = std::min(need, prefix(i,lo,false) - (result.amount[i]-bounds[i].lower));\n\
    \        result.amount[i] += extra;\n        need -= extra;\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/ConvexResourceAllocation.hpp
  requiredBy:
  - tests/daily_assignment_and_schedules.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/ConvexResourceAllocation.hpp
layout: document
title: "\u51F8\u8CBB\u7528\u306E\u6574\u6570\u8CC7\u6E90\u914D\u5206"
---

各箱の個数の上下限と、個数を一つ増やす費用が与えられる。合計個数を指定値に固定して、総費用を最小にする配分を求める。

## API

- `convex_resource_allocation(bounds, total, marginal)`：上下限は `ResourceBounds{lower,upper}`。`marginal(i,j)` は箱 $i$ の個数を $j$ から $j+1$ に増やす費用。
- `marginal(i,j)` は $\mathrm{lower}_i\le j<\mathrm{upper}_i$ に対して呼び出され、同じ組では同じ値を返すこと。
- 結果の `amount` が最適配分。`last_marginal` は下限を超えて割り当てた単位のうち最大の費用で、追加不要なら `nullopt`。条件を満たす配分がなければ結果自体が `std::nullopt`。下限が上限を超える箱があれば、実現可能性の判定より先に `std::invalid_argument`。
- 最大費用で同点なら入力順に追加する。下限状態での費用は全候補に共通なので不要。総費用は返さない。必要なら呼出側で下限費用と選んだ増分費用を合計する。

## 使用例

下限から3個増やす。選ぶ増分費用は1、2、3で、箱2つの最終個数は2個ずつ。

~~~cpp
#include "daily/optimization/ConvexResourceAllocation.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>

int main() {
    using namespace eez::daily;
    const ResourceBounds bounds[]{ {1,3}, {0,3}};
    const auto r = convex_resource_allocation(bounds, 4, [](std::size_t i, std::uint64_t j) {
        return 2 * static_cast<std::int64_t>(j) + (i == 1 ? 1 : 0);
    });
    assert(r && r->amount[0] == 2 && r->amount[1] == 2 && r->last_marginal == 3);
}
~~~

## 制約（適用条件）

- 個数と上下限は符号なし64ビット、増分費用は符号付き64ビット。各箱の増分費用は単調非減少。
- 箱数を $N$、最大の上下限幅を $W$ とすると、増分費用の計算が定数時間の場合、$W\ge2$ で時間 $O(N\log W)$、$W\le1$ では $O(N)$。追加領域は $O(N)$。この上界では、費用全域の二分探索に高々64段、各箱の二分探索に幅に対する対数回を使う。実現不能・追加不要なら上下限の確認だけで、増分費用を評価しない。合計個数に比例する反復はしない。
