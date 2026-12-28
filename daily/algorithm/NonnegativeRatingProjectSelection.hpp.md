---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_37.cpp
    title: tests/multiset_expansion_37.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_37_samples.cpp
    title: tests/multiset_expansion_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NonnegativeRatingProjectSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonnegativeRatingProjectSelection.hpp
  bundledCode: "#line 2 \"daily/algorithm/NonnegativeRatingProjectSelection.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NonnegativeRatingProjectSelection.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline unsigned\n\
    nonnegative_rating_project_selection(std::span<const std::pair<std::uint32_t,\
    \ std::int32_t>> a,\n                                     std::uint32_t initial)\
    \ {\n    using I = std::int64_t;\n    using T = std::pair<I, I>;\n    if (a.size()\
    \ > 5000)\n        throw std::length_error(\"quadratic negative-project DP\");\n\
    \    std::vector<T> pos, neg;\n    for (auto [x, y] : a)\n        if (y >= 0)\n\
    \            pos.emplace_back(x, y);\n        else\n            neg.emplace_back(std::max<I>(x,\
    \ -I(y)), y);\n    std::sort(pos.begin(), pos.end());\n    std::sort(neg.begin(),\
    \ neg.end(), [](T x, T y) { return x.first + x.second > y.first + y.second; });\n\
    \    I current = initial;\n    unsigned used = 0;\n    for (auto [r, b] : pos)\
    \ {\n        if (r > current)\n            break;\n        current += b;\n   \
    \     ++used;\n    }\n    std::vector<I> d(neg.size() + 1, -1);\n    d[0] = current;\n\
    \    unsigned k = 0;\n    for (auto [r, b] : neg) {\n        for (unsigned i =\
    \ k + 1; i > 0; --i)\n            if (d[i - 1] >= r)\n                d[i] = std::max(d[i],\
    \ d[i - 1] + b);\n        if (d[k + 1] >= 0)\n            ++k;\n    }\n    return\
    \ used + k;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonnegativeRatingProjectSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NonnegativeRatingProjectSelection.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline unsigned\n\
    nonnegative_rating_project_selection(std::span<const std::pair<std::uint32_t,\
    \ std::int32_t>> a,\n                                     std::uint32_t initial)\
    \ {\n    using I = std::int64_t;\n    using T = std::pair<I, I>;\n    if (a.size()\
    \ > 5000)\n        throw std::length_error(\"quadratic negative-project DP\");\n\
    \    std::vector<T> pos, neg;\n    for (auto [x, y] : a)\n        if (y >= 0)\n\
    \            pos.emplace_back(x, y);\n        else\n            neg.emplace_back(std::max<I>(x,\
    \ -I(y)), y);\n    std::sort(pos.begin(), pos.end());\n    std::sort(neg.begin(),\
    \ neg.end(), [](T x, T y) { return x.first + x.second > y.first + y.second; });\n\
    \    I current = initial;\n    unsigned used = 0;\n    for (auto [r, b] : pos)\
    \ {\n        if (r > current)\n            break;\n        current += b;\n   \
    \     ++used;\n    }\n    std::vector<I> d(neg.size() + 1, -1);\n    d[0] = current;\n\
    \    unsigned k = 0;\n    for (auto [r, b] : neg) {\n        for (unsigned i =\
    \ k + 1; i > 0; --i)\n            if (d[i - 1] >= r)\n                d[i] = std::max(d[i],\
    \ d[i - 1] + b);\n        if (d[k + 1] >= 0)\n            ++k;\n    }\n    return\
    \ used + k;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NonnegativeRatingProjectSelection.hpp
  requiredBy:
  - tests/multiset_expansion_37.cpp
  - tests/multiset_expansion_37_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NonnegativeRatingProjectSelection.hpp
layout: document
title: "\u524D\u63D0\u70B9\u3068\u6B63\u8CA0\u306E\u5897\u6E1B\u3092\u6301\u3064\u4ED5\
  \u4E8B\u304B\u3089\u3001\u7121\u7406\u306A\u304F\u5B8C\u4E86\u3067\u304D\u308B\u6700\
  \u5927\u4EF6\u6570\u3092\u6C42\u3081\u308B"
---

初期点が与えられ、各仕事は一度まで実行できる。開始時の点はその仕事の下限以上、実行後の点は非負でなければならない。 自由な順で完了できる最大件数を返す。

## API

`nonnegative_rating_project_selection(jobs,initial)`。組は(非負の前提点,符号付き得点変化)。$N\le5000$。

~~~cpp
#include "daily/algorithm/NonnegativeRatingProjectSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::int32_t>>a{ {1,4},{5,-3},{2,-2} };assert(nonnegative_rating_project_selection(a,1)==3);
}
~~~

## 正当性と計算量

非負増分の仕事は前提点順に可能なものを先に全て行える。負増分 $b$ の前提点を $r=\max(a,-b)$ と置く。二件の必要初期点を比較すると、$r+b$ の降順に交換しても必要点は増えない。以降は件数別に残せる最大点をDPする。

時間 $O(N\log N+L^2)$、空間 $O(N)$。$L$ は負増分の仕事数。
