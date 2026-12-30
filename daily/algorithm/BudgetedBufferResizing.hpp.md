---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_09.cpp
    title: tests/sequence_transforms/range_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedBufferResizing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedBufferResizing.hpp
  bundledCode: "#line 2 \"daily/algorithm/BudgetedBufferResizing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedBufferResizing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BufferCapacityRun {\n    int left, right, capacity;\n\
    };\nstruct BufferResizingPlan {\n    std::int64_t waste;\n    std::vector<BufferCapacityRun>\
    \ runs;\n};\n// Use at most k changes after initial capacity; each request must\
    \ fit.\ninline std::optional<BufferResizingPlan> budgeted_buffer_resizing(std::span<const\
    \ int> p, int k,\n                                                           \
    \       int limit = 600) {\n    if (k < 0)\n        return std::nullopt;\n   \
    \ for (int x : p)\n        if (x < 0)\n            return std::nullopt;\n    if\
    \ (limit < 0 || p.size() > std::size_t(std::min(limit, 2000)))\n        throw\
    \ std::length_error(\"resizing DP limit\");\n    const int n = int(p.size());\n\
    \    if (!n)\n        return BufferResizingPlan{0, {}};\n    const int groups\
    \ = std::min(k, n - 1) + 1;\n    constexpr auto inf = std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::int64_t> prev(n + 1, inf), next(n + 1);\n    prev[0] = 0;\n\
    \    std::vector<std::vector<int>> cut(groups + 1, std::vector<int>(n + 1, -1));\n\
    \    for (int g = 1; g <= groups; ++g) {\n        std::fill(next.begin(), next.end(),\
    \ inf);\n        for (int r = g; r <= n; ++r) {\n            int maximum = 0;\n\
    \            std::int64_t sum = 0;\n            for (int l = r - 1; l >= g - 1;\
    \ --l) {\n                maximum = std::max(maximum, p[l]);\n               \
    \ sum += p[l];\n                if (prev[l] == inf)\n                    continue;\n\
    \                auto val = prev[l] + std::int64_t(maximum) * (r - l) - sum;\n\
    \                if (val < next[r]) {\n                    next[r] = val;\n  \
    \                  cut[g][r] = l;\n                }\n            }\n        }\n\
    \        prev.swap(next);\n    }\n    BufferResizingPlan out{prev[n], {}};\n \
    \   int r = n;\n    for (int g = groups; g; --g) {\n        const int l = cut[g][r];\n\
    \        out.runs.push_back({l, r, *std::max_element(p.begin() + l, p.begin()\
    \ + r)});\n        r = l;\n    }\n    std::reverse(out.runs.begin(), out.runs.end());\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedBufferResizing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedBufferResizing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BufferCapacityRun {\n    int left, right, capacity;\n\
    };\nstruct BufferResizingPlan {\n    std::int64_t waste;\n    std::vector<BufferCapacityRun>\
    \ runs;\n};\n// Use at most k changes after initial capacity; each request must\
    \ fit.\ninline std::optional<BufferResizingPlan> budgeted_buffer_resizing(std::span<const\
    \ int> p, int k,\n                                                           \
    \       int limit = 600) {\n    if (k < 0)\n        return std::nullopt;\n   \
    \ for (int x : p)\n        if (x < 0)\n            return std::nullopt;\n    if\
    \ (limit < 0 || p.size() > std::size_t(std::min(limit, 2000)))\n        throw\
    \ std::length_error(\"resizing DP limit\");\n    const int n = int(p.size());\n\
    \    if (!n)\n        return BufferResizingPlan{0, {}};\n    const int groups\
    \ = std::min(k, n - 1) + 1;\n    constexpr auto inf = std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::int64_t> prev(n + 1, inf), next(n + 1);\n    prev[0] = 0;\n\
    \    std::vector<std::vector<int>> cut(groups + 1, std::vector<int>(n + 1, -1));\n\
    \    for (int g = 1; g <= groups; ++g) {\n        std::fill(next.begin(), next.end(),\
    \ inf);\n        for (int r = g; r <= n; ++r) {\n            int maximum = 0;\n\
    \            std::int64_t sum = 0;\n            for (int l = r - 1; l >= g - 1;\
    \ --l) {\n                maximum = std::max(maximum, p[l]);\n               \
    \ sum += p[l];\n                if (prev[l] == inf)\n                    continue;\n\
    \                auto val = prev[l] + std::int64_t(maximum) * (r - l) - sum;\n\
    \                if (val < next[r]) {\n                    next[r] = val;\n  \
    \                  cut[g][r] = l;\n                }\n            }\n        }\n\
    \        prev.swap(next);\n    }\n    BufferResizingPlan out{prev[n], {}};\n \
    \   int r = n;\n    for (int g = groups; g; --g) {\n        const int l = cut[g][r];\n\
    \        out.runs.push_back({l, r, *std::max_element(p.begin() + l, p.begin()\
    \ + r)});\n        r = l;\n    }\n    std::reverse(out.runs.begin(), out.runs.end());\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetedBufferResizing.hpp
  requiredBy:
  - tests/sequence_transforms/range_09.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetedBufferResizing.hpp
layout: document
title: "\u5BB9\u91CF\u5909\u66F4\u56DE\u6570\u3092\u5236\u9650\u3057\u305F\u533A\u9593\
  \u6700\u5927\u5024\u3068\u5143\u5024\u306E\u5DEE\u306E\u6700\u5C0F\u7DCF\u548C"
---

各時刻の下限値 P[i] が与えられる。各時刻の設定値を下限以上とし、初期設定後に変更可能な回数を K 以下にして、設定値−下限値の総和を最小化する。 最小余剰と、設定容量ごとの半開区間。

## API

`eez::daily::budgeted_buffer_resizing(p,k,limit)`

必要容量・K は非負。既定 N≤600、最大 2000。超過は std::length_error、不正値は std::nullopt。連続する同容量区間は実際の変更を要しない。

**計算量：** 使用区間数 $G=\min(N,K+1)$ として $O(GN^2)$ 時間、$O(GN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BudgetedBufferResizing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{10,20,15};
    auto a=budgeted_buffer_resizing(p,1);
    assert(a && a->waste==5 && a->runs.size()==2);
}
~~~

## 成立する理由

同一容量で使う区間の最適値はその区間最大。一区間の余剰は最大値と長さの積から区間和を引いた値である。区間数と右端の DP で最後の左端を探索する。分割を追加しても余剰は増えないので、要求数以下で使える最大区間数ちょうどを使ってよい。
