---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_26.cpp
    title: tests/multiset_expansion_26.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_26_samples.cpp
    title: tests/multiset_expansion_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoAndThreePointLine.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoAndThreePointLine.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoAndThreePointLine.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoAndThreePointLine.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct BasketballPointLine {\n    unsigned threshold;\n    std::int64_t first,\
    \ second;\n};\ninline BasketballPointLine two_and_three_point_line(std::span<const\
    \ unsigned> a,\n                                                    std::span<const\
    \ unsigned> b) {\n    using S = std::int64_t;\n    if (a.size() > 1000000 || b.size()\
    \ > 1000000)\n        throw std::length_error(\"shot count\");\n    std::vector<std::pair<unsigned,\
    \ unsigned>> e;\n    S x = 3 * S(a.size()), y = 3 * S(b.size());\n    for (auto\
    \ v : a) {\n        if (v)\n            e.emplace_back(v, 0);\n        else\n\
    \            --x;\n    }\n    for (auto v : b) {\n        if (v)\n           \
    \ e.emplace_back(v, 1);\n        else\n            --y;\n    }\n    BasketballPointLine\
    \ z{0, x, y};\n    std::sort(e.begin(), e.end());\n    for (std::size_t i = 0;\
    \ i < e.size();) {\n        auto t = e[i].first;\n        do {\n            if\
    \ (e[i].second)\n                --y;\n            else\n                --x;\n\
    \            ++i;\n        } while (i < e.size() && e[i].first == t);\n      \
    \  if (std::pair{x - y, x} > std::pair{z.first - z.second, z.first})\n       \
    \     z = {t, x, y};\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoAndThreePointLine.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoAndThreePointLine.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct BasketballPointLine {\n    unsigned threshold;\n    std::int64_t first,\
    \ second;\n};\ninline BasketballPointLine two_and_three_point_line(std::span<const\
    \ unsigned> a,\n                                                    std::span<const\
    \ unsigned> b) {\n    using S = std::int64_t;\n    if (a.size() > 1000000 || b.size()\
    \ > 1000000)\n        throw std::length_error(\"shot count\");\n    std::vector<std::pair<unsigned,\
    \ unsigned>> e;\n    S x = 3 * S(a.size()), y = 3 * S(b.size());\n    for (auto\
    \ v : a) {\n        if (v)\n            e.emplace_back(v, 0);\n        else\n\
    \            --x;\n    }\n    for (auto v : b) {\n        if (v)\n           \
    \ e.emplace_back(v, 1);\n        else\n            --y;\n    }\n    BasketballPointLine\
    \ z{0, x, y};\n    std::sort(e.begin(), e.end());\n    for (std::size_t i = 0;\
    \ i < e.size();) {\n        auto t = e[i].first;\n        do {\n            if\
    \ (e[i].second)\n                --y;\n            else\n                --x;\n\
    \            ++i;\n        } while (i < e.size() && e[i].first == t);\n      \
    \  if (std::pair{x - y, x} > std::pair{z.first - z.second, z.first})\n       \
    \     z = {t, x, y};\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoAndThreePointLine.hpp
  requiredBy:
  - tests/multiset_expansion_26_samples.cpp
  - tests/multiset_expansion_26.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoAndThreePointLine.hpp
layout: document
title: "\u30B7\u30E5\u30FC\u30C8\u8DDD\u96E2\u3092\u4E8C\u70B9\u30FB\u4E09\u70B9\u306B\
  \u5206\u3051\u3001\u5F97\u70B9\u5DEE\u304C\u6700\u5927\u306B\u306A\u308B\u30E9\u30A4\
  \u30F3\u3092\u9078\u3076"
---

二チームの成功したシュート距離を与える。非負の整数距離 $D$ までを2点、これより遠ければ3点とする。 第一チームの得点差を最大化し、同差なら第一得点を最大化する。閾値と両得点を返す。

## API

`two_and_three_point_line(first,second)`。距離は非負32ビット、各100万件以下。

~~~cpp
#include "daily/algorithm/TwoAndThreePointLine.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned> a{1,2,3},b{5,6}; auto z=two_and_three_point_line(a,b); assert(z.first==9 && z.second==6);
}
~~~

## 正当性と計算量

閾値を動かしても成功シュート距離を超えた時だけ得点が変わる。0での両得点から開始し、正の距離を小さい順に同距離まとめて二点へ移す。全候補を差と第一得点の辞書順で比較する。

時間 $O(N\log N)$、空間 $O(N)$（全シュート数 $N$）。
