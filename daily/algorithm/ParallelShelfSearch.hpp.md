---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_24.cpp
    title: tests/multiset_expansion_24.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_24_samples.cpp
    title: tests/multiset_expansion_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelShelfSearch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelShelfSearch.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParallelShelfSearch.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelShelfSearch.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::vector<std::size_t>>\
    \ parallel_shelf_search(std::span<const std::uint32_t> w,\n                  \
    \                                                 std::span<const std::uint32_t>\
    \ s) {\n    if ((!w.empty() && s.empty()) || w.size() > 1000000 || s.size() >\
    \ 1000000)\n        throw std::invalid_argument(\"shelf count\");\n    using P\
    \ = std::pair<std::uint64_t, std::size_t>;\n    std::priority_queue<P, std::vector<P>,\
    \ std::greater<P>> q;\n    for (std::size_t i = 0; i < s.size(); ++i) {\n    \
    \    if (!s[i])\n            throw std::invalid_argument(\"positive lookup time\"\
    );\n        q.emplace(s[i], i);\n    }\n    std::vector<std::size_t> p(w.size());\n\
    \    std::iota(p.begin(), p.end(), std::size_t{0});\n    std::sort(p.begin(),\
    \ p.end(), [&](auto i, auto j) { return w[i] != w[j] ? w[i] > w[j] : i < j; });\n\
    \    std::vector<std::vector<std::size_t>> res(s.size());\n    for (auto i : p)\
    \ {\n        auto [t, j] = q.top();\n        q.pop();\n        res[j].push_back(i);\n\
    \        q.emplace(t + s[j], j);\n    }\n    return res;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelShelfSearch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelShelfSearch.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::vector<std::size_t>>\
    \ parallel_shelf_search(std::span<const std::uint32_t> w,\n                  \
    \                                                 std::span<const std::uint32_t>\
    \ s) {\n    if ((!w.empty() && s.empty()) || w.size() > 1000000 || s.size() >\
    \ 1000000)\n        throw std::invalid_argument(\"shelf count\");\n    using P\
    \ = std::pair<std::uint64_t, std::size_t>;\n    std::priority_queue<P, std::vector<P>,\
    \ std::greater<P>> q;\n    for (std::size_t i = 0; i < s.size(); ++i) {\n    \
    \    if (!s[i])\n            throw std::invalid_argument(\"positive lookup time\"\
    );\n        q.emplace(s[i], i);\n    }\n    std::vector<std::size_t> p(w.size());\n\
    \    std::iota(p.begin(), p.end(), std::size_t{0});\n    std::sort(p.begin(),\
    \ p.end(), [&](auto i, auto j) { return w[i] != w[j] ? w[i] > w[j] : i < j; });\n\
    \    std::vector<std::vector<std::size_t>> res(s.size());\n    for (auto i : p)\
    \ {\n        auto [t, j] = q.top();\n        q.pop();\n        res[j].push_back(i);\n\
    \        q.emplace(t + s[j], j);\n    }\n    return res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParallelShelfSearch.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelShelfSearch.hpp
layout: document
title: "\u691C\u7D22\u901F\u5EA6\u306E\u9055\u3046\u62C5\u5F53\u8005\u306E\u68DA\u306B\
  \u54C1\u3092\u914D\u308A\u3001\u9700\u8981\u91CD\u307F\u4ED8\u304D\u306E\u691C\u7D22\
  \u6642\u9593\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

各品を一人の棚の一箇所に置く。担当者 $j$ の棚の先頭から $k$ 番目の品を見つけるまでの時間は $k s_j$。品ごとに検索の重みがある。 重み付き検索時間の合計が最少となる、各棚の先頭からの品の元添字列を返す。

## API

`parallel_shelf_search(weights,speeds)`。速度係数は正、品がある場合は棚も必要。件数はそれぞれ100万まで。目的値を掛け合わせず正確な割当を生成する。

~~~cpp
#include "daily/algorithm/ParallelShelfSearch.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> w{9,2,1},s{1,3}; auto a=parallel_shelf_search(w,s); assert((a[0]==std::vector<std::size_t>{0,1,2}));
}
~~~

## 正当性と計算量

全棚の利用時間枠は各係数の正倍数列を合流させたもの。最初の $N$ 枠なら各棚に空きが生じない。二つの重みの交換により、大きな重みを早い枠へ移すと目的値は増えない。各棚の次の時間をヒープで管理する。

品数 $N$、棚数 $M$ に対して時間 $O(N\log(N+1)+(N+M)\log(M+1))$、空間 $O(N+M)$。
