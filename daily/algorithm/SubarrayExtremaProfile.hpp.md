---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/HistogramAnchorRectangles.hpp
    title: "\u6307\u5B9A\u6DFB\u5B57\u3092\u542B\u3080\u30D2\u30B9\u30C8\u30B0\u30E9\
      \u30E0\u5185\u306E\u6700\u5927\u9577\u65B9\u5F62"
  - icon: ':warning:'
    path: daily/algorithm/MaximumSignedSubarrayMinProduct.hpp
    title: "\u533A\u9593\u6700\u5C0F\u5024\u3068\u533A\u9593\u548C\u306E\u7A4D\u304C\
      \u6700\u5927\u306B\u306A\u308B\u533A\u9593\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: tests/daily_subarray_extrema_profile.cpp
    title: tests/daily_subarray_extrema_profile.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_44.cpp
    title: tests/sequence_transforms/range2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_52.cpp
    title: tests/sequence_transforms/range2_52.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayExtremaProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayExtremaProfile.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubarrayExtremaProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayExtremaProfile.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Assign each nonempty window\
    \ to its earliest minimum under Less.\ntemplate<class T, class Less = std::less<>>\n\
    class SubarrayExtremaProfile {\npublic:\n    struct Span { std::size_t left, right;\
    \ };\n    struct Window { std::size_t left, right, extremum; };\n\nprivate:\n\
    \    struct ValueOnly {\n        template<class U>\n        const U& operator()(std::size_t,\
    \ const U& x) const { return x; }\n    };\n    std::vector<T> a_;\n    [[no_unique_address]]\
    \ Less less_;\n    std::vector<Span> spans_;\n\npublic:\n    explicit SubarrayExtremaProfile(std::vector<T>\
    \ a, Less less = {})\n        : a_(std::move(a)), less_(std::move(less)), spans_(a_.size())\
    \ {\n        std::vector<std::size_t> stack;\n        stack.reserve(size());\n\
    \        for (std::size_t i = 0; i < size(); ++i) {\n            while (!stack.empty()\
    \ && less_(a_[i],a_[stack.back()])) {\n                spans_[stack.back()].right\
    \ = i;\n                stack.pop_back();\n            }\n            spans_[i]\
    \ = {stack.empty() ? 0 : stack.back()+1, size()};\n            stack.push_back(i);\n\
    \        }\n    }\n\n    std::size_t size() const { return a_.size(); }\n    decltype(auto)\
    \ get(std::size_t i) const { return a_.at(i); }\n    Span span(std::size_t i)\
    \ const { return spans_.at(i); }\n    std::size_t owned_count(std::size_t i, std::size_t\
    \ k) const {\n        const auto [l,r] = span(i);\n        if (k == 0 || k > r-l)\
    \ return 0;\n        const auto a = i-l+1, b = r-i;\n        return k - (k > a\
    \ ? k-a : 0) - (k > b ? k-b : 0);\n    }\n\n    // Index k-1 answers for windows\
    \ of length k.\n    std::vector<Window> best_by_length() const {\n        const\
    \ auto n = size();\n        std::vector<std::size_t> top(n,n);\n        auto choose\
    \ = [&](std::size_t& best, std::size_t i) {\n            if (i < n && (best ==\
    \ n || less_(a_[best],a_[i]) ||\n                (i < best && !less_(a_[i],a_[best]))))\
    \ best = i;\n        };\n        for (std::size_t i = 0; i < n; ++i) {\n     \
    \       const auto [l,r] = spans_[i];\n            choose(top[r-l-1],i);\n   \
    \     }\n        std::vector<Window> ans(n);\n        auto best = n;\n       \
    \ for (std::size_t k = n; k != 0; --k) {\n            choose(best,top[k-1]);\n\
    \            // The earliest global minimum has span n, so best now exists.\n\
    \            const auto l = std::max(spans_[best].left, best+1 > k ? best+1-k\
    \ : 0);\n            ans[k-1] = {l,l+k,best};\n        }\n        return ans;\n\
    \    }\n\n    // Project(i,a[i]) is added for each window whose owner is i.\n\
    \    // Sum is an additive abelian group; intermediates must be representable.\n\
    \    template<class Sum, class Project = ValueOnly>\n    std::vector<Sum> sum_by_length(Project\
    \ project = {}, Sum zero = {}) const {\n        const auto n = size();\n     \
    \   std::vector<Sum> diff(n,zero);\n        for (std::size_t i = 0; i < n; ++i)\
    \ {\n            const auto [l,r] = spans_[i];\n            const auto a = i-l+1,\
    \ b = r-i;\n            const Sum w = static_cast<Sum>(std::invoke(project,i,a_[i]));\n\
    \            diff[0] += w;\n            if (a < n) diff[a] -= w;\n           \
    \ if (b < n) diff[b] -= w;\n            if (r-l < n-1) diff[r-l+1] += w;\n   \
    \     }\n        Sum slope = zero, sum = zero;\n        // Keep the arithmetic\
    \ on actual Sum objects, also for proxy containers.\n        for (std::size_t\
    \ k = 0; k < n; ++k) {\n            slope += static_cast<Sum>(diff[k]);\n    \
    \        sum += slope;\n            diff[k] = sum;\n        }\n        return\
    \ diff;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayExtremaProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayExtremaProfile.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Assign each nonempty window\
    \ to its earliest minimum under Less.\ntemplate<class T, class Less = std::less<>>\n\
    class SubarrayExtremaProfile {\npublic:\n    struct Span { std::size_t left, right;\
    \ };\n    struct Window { std::size_t left, right, extremum; };\n\nprivate:\n\
    \    struct ValueOnly {\n        template<class U>\n        const U& operator()(std::size_t,\
    \ const U& x) const { return x; }\n    };\n    std::vector<T> a_;\n    [[no_unique_address]]\
    \ Less less_;\n    std::vector<Span> spans_;\n\npublic:\n    explicit SubarrayExtremaProfile(std::vector<T>\
    \ a, Less less = {})\n        : a_(std::move(a)), less_(std::move(less)), spans_(a_.size())\
    \ {\n        std::vector<std::size_t> stack;\n        stack.reserve(size());\n\
    \        for (std::size_t i = 0; i < size(); ++i) {\n            while (!stack.empty()\
    \ && less_(a_[i],a_[stack.back()])) {\n                spans_[stack.back()].right\
    \ = i;\n                stack.pop_back();\n            }\n            spans_[i]\
    \ = {stack.empty() ? 0 : stack.back()+1, size()};\n            stack.push_back(i);\n\
    \        }\n    }\n\n    std::size_t size() const { return a_.size(); }\n    decltype(auto)\
    \ get(std::size_t i) const { return a_.at(i); }\n    Span span(std::size_t i)\
    \ const { return spans_.at(i); }\n    std::size_t owned_count(std::size_t i, std::size_t\
    \ k) const {\n        const auto [l,r] = span(i);\n        if (k == 0 || k > r-l)\
    \ return 0;\n        const auto a = i-l+1, b = r-i;\n        return k - (k > a\
    \ ? k-a : 0) - (k > b ? k-b : 0);\n    }\n\n    // Index k-1 answers for windows\
    \ of length k.\n    std::vector<Window> best_by_length() const {\n        const\
    \ auto n = size();\n        std::vector<std::size_t> top(n,n);\n        auto choose\
    \ = [&](std::size_t& best, std::size_t i) {\n            if (i < n && (best ==\
    \ n || less_(a_[best],a_[i]) ||\n                (i < best && !less_(a_[i],a_[best]))))\
    \ best = i;\n        };\n        for (std::size_t i = 0; i < n; ++i) {\n     \
    \       const auto [l,r] = spans_[i];\n            choose(top[r-l-1],i);\n   \
    \     }\n        std::vector<Window> ans(n);\n        auto best = n;\n       \
    \ for (std::size_t k = n; k != 0; --k) {\n            choose(best,top[k-1]);\n\
    \            // The earliest global minimum has span n, so best now exists.\n\
    \            const auto l = std::max(spans_[best].left, best+1 > k ? best+1-k\
    \ : 0);\n            ans[k-1] = {l,l+k,best};\n        }\n        return ans;\n\
    \    }\n\n    // Project(i,a[i]) is added for each window whose owner is i.\n\
    \    // Sum is an additive abelian group; intermediates must be representable.\n\
    \    template<class Sum, class Project = ValueOnly>\n    std::vector<Sum> sum_by_length(Project\
    \ project = {}, Sum zero = {}) const {\n        const auto n = size();\n     \
    \   std::vector<Sum> diff(n,zero);\n        for (std::size_t i = 0; i < n; ++i)\
    \ {\n            const auto [l,r] = spans_[i];\n            const auto a = i-l+1,\
    \ b = r-i;\n            const Sum w = static_cast<Sum>(std::invoke(project,i,a_[i]));\n\
    \            diff[0] += w;\n            if (a < n) diff[a] -= w;\n           \
    \ if (b < n) diff[b] -= w;\n            if (r-l < n-1) diff[r-l+1] += w;\n   \
    \     }\n        Sum slope = zero, sum = zero;\n        // Keep the arithmetic\
    \ on actual Sum objects, also for proxy containers.\n        for (std::size_t\
    \ k = 0; k < n; ++k) {\n            slope += static_cast<Sum>(diff[k]);\n    \
    \        sum += slope;\n            diff[k] = sum;\n        }\n        return\
    \ diff;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubarrayExtremaProfile.hpp
  requiredBy:
  - daily/algorithm/HistogramAnchorRectangles.hpp
  - daily/algorithm/MaximumSignedSubarrayMinProduct.hpp
  - tests/sequence_transforms/range2_44.cpp
  - tests/sequence_transforms/range2_52.cpp
  - tests/daily_subarray_extrema_profile.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarrayExtremaProfile.hpp
layout: document
title: "\u5168\u533A\u9593\u9577\u5225\u306E\u533A\u9593\u6700\u5C0F\u5024\u30FB\u6700\
  \u5927\u5024\u306E\u7DCF\u548C\u3068\u6975\u5024"
---

長さ $N$ の列が与えられる。
各長さ $k=1,\dots,N$ に対して、長さ $k$ の連続区間すべての最小値の総和、
またはそれらの最小値の最大値とその区間を求める。

最大値の総和や、最大値の最小値についても、比較を反転して同様に求められる。

## API

- `SubarrayExtremaProfile(values,less)`：静的な列を構築。 `std::less<>` が既定で各区間の最小値、 `std::greater<>` なら最大値を使う。
- `best_by_length()`：各長さ $k$ の最良区間 `{left,right,extremum}` を添字 $k-1$ に返す。区間は半開、 `extremum` は極値を取る元の添字。
- `sum_by_length<Sum>(project,zero)`：各長さの極値の総和を添字 $k-1$ に返す。 `project(i,values[i])` で元添字・値から重みに変換できる。既定では値をそのまま加える。
- `span(i)`：位置 $i$ を極値として採用する区間の最大範囲 `[left,right)`。
- `owned_count(i,k)`：位置 $i$ が採用される長さ $k$ の区間の個数。 $k=0$ や範囲より長い場合は $0$。
- `get(i)`、`size()`：元の値と列長。`span`・`get`・`owned_count` の範囲外の添字は `std::out_of_range`（`owned_count(i,0)` も添字を検査）。

同一の区間で極値となる位置が複数ある場合は最左を採用する。
`best_by_length` で最大化する最小値が同値の場合、採用位置の小さい区間を優先し、それも同じなら区間の左端が小さい方を返す。
最小化する最大値でも同じ順位規則を用いる。比較関数は狭義弱順序で、`best_by_length` からも呼ぶため `const` で呼び出せること。

`Sum` は足し算・引き算ができる可換群とし、 `zero` はその零元。
途中の差分や総和も `Sum` で表現できること。剰余型も指定できる。
空列の場合、長さごとの二つの API は空配列を返す。

## 計算量

構築・領域は $O(N)$。各長さをまとめた計算はそれぞれ $O(N)$。
一位置の範囲・一位置一長さの個数・元の値の取得は $O(1)$。

単調スタックで各位置が担当する最大範囲を求める。
左側・右側の端の選び方をそれぞれ $a,b$ とすると、長さ $k$ ごとの担当区間数は台形状の列になる。
折れ曲がる位置だけ二階差分に加え、累積和を二度取って全長さの総和を得る。
最良区間は担当範囲の長さで候補をまとめ、長い方から順に最良候補を引き継ぐ。

[HackerRank: Min Max Riddle](https://www.hackerrank.com/challenges/min-max-riddle/problem) は、各長さの最小値の最大値を求める問題。
