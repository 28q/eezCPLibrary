---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_31.cpp
    title: tests/multiset_expansion_31.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_31_samples.cpp
    title: tests/multiset_expansion_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SparseForbiddenCourseMenu.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseForbiddenCourseMenu.hpp
  bundledCode: "#line 2 \"daily/algorithm/SparseForbiddenCourseMenu.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseForbiddenCourseMenu.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SparseCourseMenuPlan {\n \
    \   std::uint64_t cost;\n    std::vector<std::size_t> dishes;\n};\ninline std::optional<SparseCourseMenuPlan>\n\
    sparse_forbidden_course_menu(std::span<const std::vector<std::uint32_t>> prices,\n\
    \                             std::span<const std::vector<std::pair<std::size_t,\
    \ std::size_t>>> forbidden) {\n    using U = std::uint64_t;\n    auto levels =\
    \ prices.size();\n    if (levels > 100000 || forbidden.size() != (levels ? levels\
    \ - 1 : 0))\n        throw std::invalid_argument(\"stage count\");\n    if (!levels)\n\
    \        return SparseCourseMenuPlan{0, {}};\n    auto inf = std::numeric_limits<U>::max();\n\
    \    std::vector<U> d(prices[0].begin(), prices[0].end());\n    std::vector<std::vector<std::size_t>>\
    \ prev(levels);\n    for (std::size_t t = 1; t < levels; ++t) {\n        auto\
    \ n = prices[t].size();\n        std::vector<std::vector<std::size_t>> blocked(n);\n\
    \        for (auto [x, y] : forbidden[t - 1]) {\n            if (x >= d.size()\
    \ || y >= n)\n                throw std::out_of_range(\"menu pair\");\n      \
    \      blocked[y].push_back(x);\n        }\n        std::vector<std::size_t> order,\
    \ mark(d.size(), n);\n        for (std::size_t i = 0; i < d.size(); ++i)\n   \
    \         if (d[i] != inf)\n                order.push_back(i);\n        std::sort(order.begin(),\
    \ order.end(), [&](auto i, auto j) { return d[i] < d[j]; });\n        std::vector<U>\
    \ e(n, inf);\n        prev[t].resize(n);\n        for (std::size_t j = 0; j <\
    \ n; ++j) {\n            for (auto x : blocked[j])\n                mark[x] =\
    \ j;\n            for (auto x : order)\n                if (mark[x] != j) {\n\
    \                    prev[t][j] = x;\n                    e[j] = d[x] + prices[t][j];\n\
    \                    break;\n                }\n        }\n        d.swap(e);\n\
    \    }\n    auto it = std::min_element(d.begin(), d.end());\n    if (it == d.end()\
    \ || *it == inf)\n        return std::nullopt;\n    SparseCourseMenuPlan z{*it,\
    \ std::vector<std::size_t>(levels)};\n    z.dishes.back() = static_cast<std::size_t>(it\
    \ - d.begin());\n    for (auto t = levels - 1; t > 0; --t)\n        z.dishes[t\
    \ - 1] = prev[t][z.dishes[t]];\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseForbiddenCourseMenu.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SparseForbiddenCourseMenu.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SparseCourseMenuPlan {\n \
    \   std::uint64_t cost;\n    std::vector<std::size_t> dishes;\n};\ninline std::optional<SparseCourseMenuPlan>\n\
    sparse_forbidden_course_menu(std::span<const std::vector<std::uint32_t>> prices,\n\
    \                             std::span<const std::vector<std::pair<std::size_t,\
    \ std::size_t>>> forbidden) {\n    using U = std::uint64_t;\n    auto levels =\
    \ prices.size();\n    if (levels > 100000 || forbidden.size() != (levels ? levels\
    \ - 1 : 0))\n        throw std::invalid_argument(\"stage count\");\n    if (!levels)\n\
    \        return SparseCourseMenuPlan{0, {}};\n    auto inf = std::numeric_limits<U>::max();\n\
    \    std::vector<U> d(prices[0].begin(), prices[0].end());\n    std::vector<std::vector<std::size_t>>\
    \ prev(levels);\n    for (std::size_t t = 1; t < levels; ++t) {\n        auto\
    \ n = prices[t].size();\n        std::vector<std::vector<std::size_t>> blocked(n);\n\
    \        for (auto [x, y] : forbidden[t - 1]) {\n            if (x >= d.size()\
    \ || y >= n)\n                throw std::out_of_range(\"menu pair\");\n      \
    \      blocked[y].push_back(x);\n        }\n        std::vector<std::size_t> order,\
    \ mark(d.size(), n);\n        for (std::size_t i = 0; i < d.size(); ++i)\n   \
    \         if (d[i] != inf)\n                order.push_back(i);\n        std::sort(order.begin(),\
    \ order.end(), [&](auto i, auto j) { return d[i] < d[j]; });\n        std::vector<U>\
    \ e(n, inf);\n        prev[t].resize(n);\n        for (std::size_t j = 0; j <\
    \ n; ++j) {\n            for (auto x : blocked[j])\n                mark[x] =\
    \ j;\n            for (auto x : order)\n                if (mark[x] != j) {\n\
    \                    prev[t][j] = x;\n                    e[j] = d[x] + prices[t][j];\n\
    \                    break;\n                }\n        }\n        d.swap(e);\n\
    \    }\n    auto it = std::min_element(d.begin(), d.end());\n    if (it == d.end()\
    \ || *it == inf)\n        return std::nullopt;\n    SparseCourseMenuPlan z{*it,\
    \ std::vector<std::size_t>(levels)};\n    z.dishes.back() = static_cast<std::size_t>(it\
    \ - d.begin());\n    for (auto t = levels - 1; t > 0; --t)\n        z.dishes[t\
    \ - 1] = prev[t][z.dishes[t]];\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SparseForbiddenCourseMenu.hpp
  requiredBy:
  - tests/multiset_expansion_31_samples.cpp
  - tests/multiset_expansion_31.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SparseForbiddenCourseMenu.hpp
layout: document
title: "\u96A3\u63A5\u3059\u308B\u6BB5\u306E\u7981\u6B62\u6DFB\u5B57\u5BFE\u4ED8\u304D\
  \u6700\u5C0F\u7DCF\u548C\u9078\u629E"
---

各段に料理候補と料金があり、隣接する二段の間だけに禁止組が列挙される。各段から一つずつ選ぶ。 禁止組を避ける最小総額と段ごとの選択添字を返す。無理なら解なし。

## API

`sparse_forbidden_course_menu(prices,forbidden)`。禁止組は前段・次段の0始まり添字。段数10万以下、価格は非負32ビット。

~~~cpp
#include "daily/algorithm/SparseForbiddenCourseMenu.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>>a{ {1,4},{2,6},{3} };std::vector<std::vector<std::pair<std::size_t,std::size_t>>>f(2);f[0].emplace_back(0,0);assert(sparse_forbidden_course_menu(a,f)->cost==9);
}
~~~

## 正当性と計算量

各候補で終わる最安費用を求める。前段の候補を費用順に並べ、次段の各候補に禁止された前段だけを一時刻印して、費用順の先頭から最初の非禁止候補を選ぶ。飛ばすたび異なる禁止辺を一つ消費するため、密な許可辺を展開しない。

総候補数 $N$、禁止入力数 $E$、段数 $L$ で時間 $O(L+N\log(N+2)+E)$、空間 $O(L+N+E)$。
