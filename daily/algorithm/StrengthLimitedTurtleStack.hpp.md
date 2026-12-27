---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_27.cpp
    title: tests/multiset_expansion_27.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_27_samples.cpp
    title: tests/multiset_expansion_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrengthLimitedTurtleStack.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrengthLimitedTurtleStack.hpp
  bundledCode: "#line 2 \"daily/algorithm/StrengthLimitedTurtleStack.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StrengthLimitedTurtleStack.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::size_t strength_limited_turtle_stack(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> a) {\n    using U = std::uint64_t;\n\
    \    if (a.size() > 10000)\n        throw std::length_error(\"stack size\");\n\
    \    std::vector<std::pair<unsigned, unsigned>> p(a.begin(), a.end());\n    std::sort(p.begin(),\
    \ p.end(), [](auto x, auto y) { return x.second < y.second; });\n    std::vector<U>\
    \ d(a.size() + 1, std::numeric_limits<U>::max());\n    d[0] = 0;\n    std::size_t\
    \ h = 0;\n    for (auto [w, s] : p) {\n        auto old = h;\n        for (std::size_t\
    \ j = old + 1; j--;)\n            if (d[j] <= s && w <= s - d[j]) {\n        \
    \        d[j + 1] = std::min(d[j + 1], d[j] + w);\n                h = std::max(h,\
    \ j + 1);\n            }\n    }\n    return h;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrengthLimitedTurtleStack.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrengthLimitedTurtleStack.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::size_t strength_limited_turtle_stack(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> a) {\n    using U = std::uint64_t;\n\
    \    if (a.size() > 10000)\n        throw std::length_error(\"stack size\");\n\
    \    std::vector<std::pair<unsigned, unsigned>> p(a.begin(), a.end());\n    std::sort(p.begin(),\
    \ p.end(), [](auto x, auto y) { return x.second < y.second; });\n    std::vector<U>\
    \ d(a.size() + 1, std::numeric_limits<U>::max());\n    d[0] = 0;\n    std::size_t\
    \ h = 0;\n    for (auto [w, s] : p) {\n        auto old = h;\n        for (std::size_t\
    \ j = old + 1; j--;)\n            if (d[j] <= s && w <= s - d[j]) {\n        \
    \        d[j + 1] = std::min(d[j + 1], d[j] + w);\n                h = std::max(h,\
    \ j + 1);\n            }\n    }\n    return h;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrengthLimitedTurtleStack.hpp
  requiredBy:
  - tests/multiset_expansion_27_samples.cpp
  - tests/multiset_expansion_27.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrengthLimitedTurtleStack.hpp
layout: document
title: "\u5404\u90E8\u54C1\u306E\u81EA\u91CD\u3092\u542B\u3093\u3060\u8010\u8377\u91CD\
  \u3092\u5B88\u3063\u3066\u3001\u7A4D\u3081\u308B\u90E8\u54C1\u6570\u3092\u6700\u5927\
  \u5316\u3059\u308B"
---

各部品の重さと、自分を含めて支えられる総重量が与えられる。任意の部分集合を自由な順序で一本の塔に積む。 全ての部品の耐荷重を満たす最大段数を返す。

## API

`strength_limited_turtle_stack(items)`。重さ・耐荷重は非負32ビット、件数1万以下。

~~~cpp
#include "daily/algorithm/StrengthLimitedTurtleStack.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> v{ {30,60},{20,50},{5,5} }; assert(strength_limited_turtle_stack(v)==3);
}
~~~

## 正当性と計算量

上の部品の耐荷重の方が大きい隣接対は入れ替えてよい。入替後の下は元の下以上の耐荷重を持ち、上は総重量が軽くなる。そこで耐荷重順に次を最下段へ足す。段数ごとの最小総重量だけを保持すれば、同じ段数でそれ以上に重い塔には利点がない。

最大段数 $H$ として時間 $O(N\log N+N(H+1))$、空間 $O(N)$。
