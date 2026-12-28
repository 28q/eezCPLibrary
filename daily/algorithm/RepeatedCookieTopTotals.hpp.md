---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_29.cpp
    title: tests/multiset_expansion_29.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_29_samples.cpp
    title: tests/multiset_expansion_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedCookieTopTotals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedCookieTopTotals.hpp
  bundledCode: "#line 2 \"daily/algorithm/RepeatedCookieTopTotals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedCookieTopTotals.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t> repeated_cookie_top_totals(std::span<const\
    \ std::int32_t> values,\n                                                    \
    \        std::uint32_t k, std::size_t x) {\n    using S = std::int64_t;\n    if\
    \ (x > 1000000)\n        throw std::length_error(\"output limit\");\n    if (!x)\n\
    \        return {};\n    if (!k)\n        return {0};\n    if (values.empty())\n\
    \        return {};\n    std::vector<std::int32_t> a(values.begin(), values.end());\n\
    \    std::sort(a.begin(), a.end(), std::greater<>());\n    using T = std::tuple<S,\
    \ std::size_t, std::uint32_t>;\n    std::priority_queue<T> q;\n    q.emplace(S(k)\
    \ * a[0], 0, 0);\n    std::vector<S> z;\n    while (!q.empty() && z.size() < x)\
    \ {\n        auto [s, i, h] = q.top();\n        q.pop();\n        z.push_back(s);\n\
    \        if (!h) {\n            if (a.size() > 1)\n                q.emplace(s\
    \ + (S(a[1]) - a[0]), 1, 1);\n        } else {\n            if (i + 1 < a.size())\n\
    \                q.emplace(s + (S(a[i + 1]) - a[i]), i + 1, h);\n            if\
    \ (h < k)\n                q.emplace(s + (S(a[i]) - a[0]), i, h + 1);\n      \
    \  }\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedCookieTopTotals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedCookieTopTotals.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t> repeated_cookie_top_totals(std::span<const\
    \ std::int32_t> values,\n                                                    \
    \        std::uint32_t k, std::size_t x) {\n    using S = std::int64_t;\n    if\
    \ (x > 1000000)\n        throw std::length_error(\"output limit\");\n    if (!x)\n\
    \        return {};\n    if (!k)\n        return {0};\n    if (values.empty())\n\
    \        return {};\n    std::vector<std::int32_t> a(values.begin(), values.end());\n\
    \    std::sort(a.begin(), a.end(), std::greater<>());\n    using T = std::tuple<S,\
    \ std::size_t, std::uint32_t>;\n    std::priority_queue<T> q;\n    q.emplace(S(k)\
    \ * a[0], 0, 0);\n    std::vector<S> z;\n    while (!q.empty() && z.size() < x)\
    \ {\n        auto [s, i, h] = q.top();\n        q.pop();\n        z.push_back(s);\n\
    \        if (!h) {\n            if (a.size() > 1)\n                q.emplace(s\
    \ + (S(a[1]) - a[0]), 1, 1);\n        } else {\n            if (i + 1 < a.size())\n\
    \                q.emplace(s + (S(a[i + 1]) - a[i]), i + 1, h);\n            if\
    \ (h < k)\n                q.emplace(s + (S(a[i]) - a[0]), i, h + 1);\n      \
    \  }\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepeatedCookieTopTotals.hpp
  requiredBy:
  - tests/multiset_expansion_29_samples.cpp
  - tests/multiset_expansion_29.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedCookieTopTotals.hpp
layout: document
title: "\u3061\u3087\u3046\u3069K\u500B\u3092\u91CD\u8907\u53EF\u3067\u9078\u3076\u5168\
  \u591A\u91CD\u96C6\u5408\u306E\u4E0A\u4F4DX\u500B\u306E\u8A55\u4FA1\u5408\u8A08\u3092\
  \u6C42\u3081\u308B"
---

各品種には評価値があり、同一品種を何個でも選べる。個数がちょうど $K$ の選び方は品種ごとの個数だけで区別する。 評価合計の降順上位 $X$ 個を返す。同点でも異なる品種個数なら重複して返し、全通りより多い要求は全て返す。

## API

`repeated_cookie_top_totals(values,k,x)`。kは非負32ビット。出力上限100万。K=0は空の選び方一つ。

~~~cpp
#include "daily/algorithm/RepeatedCookieTopTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{20,10};auto z=repeated_cookie_top_totals(a,4,3);assert((z==std::vector<std::int64_t>{80,70,60}));
}
~~~

## 正当性と計算量

評価降順0位の品を基準に、残りの品種番号だけを非減少な列にする。最後の番号を一つ増やすか最後と同番号を一つ足すと、評価は増えない。非空列の親は、最後が直前と同じなら末尾を消す、異なれば末尾を減らす（単独の番号1だけは空へ）ことで一意。優先キューで高い順に列挙できる。

品種数 $N$、実出力件数 $T$ で時間 $O(N\log N+T\log(T+2))$、空間 $O(N+T)$。
