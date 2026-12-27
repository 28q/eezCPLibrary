---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTasteMealStopping.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTasteMealStopping.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoTasteMealStopping.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTasteMealStopping.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nusing TwoTasteDish = std::pair<std::uint32_t, std::uint32_t>;\ninline std::size_t\
    \ minimum_two_taste_meals(std::span<const TwoTasteDish> d, std::uint64_t x,\n\
    \                                           std::uint64_t y) {\n    auto one =\
    \ [&](bool second, std::uint64_t left) {\n        std::vector<std::uint32_t> v;\n\
    \        for (auto a : d)\n            v.push_back(second ? a.second : a.first);\n\
    \        std::sort(v.rbegin(), v.rend());\n        for (std::size_t i = 0; i <\
    \ v.size(); ++i) {\n            if (v[i] > left)\n                return i + 1;\n\
    \            left -= v[i];\n        }\n        return v.size();\n    };\n    return\
    \ std::min(one(false, x), one(true, y));\n}\ninline std::size_t maximum_two_taste_meals(std::span<const\
    \ TwoTasteDish> d, std::uint32_t x, std::uint32_t y,\n                       \
    \                    std::size_t cell_cap = 5000000) {\n    using U = std::uint64_t;\n\
    \    if (d.empty())\n        return 0;\n    bool swap = x > y;\n    if (swap)\n\
    \        std::swap(x, y);\n    U width = U(x) + 1;\n    if (width > cell_cap ||\
    \ d.size() >= cell_cap / width)\n        throw std::length_error(\"meal DP cell\
    \ cap\");\n    U inf = U(y) + 1;\n    std::vector<U> dp((d.size() + 1) * static_cast<std::size_t>(width),\
    \ inf);\n    dp[0] = 0;\n    std::size_t best = 0;\n    for (auto [a, b] : d)\
    \ {\n        if (swap)\n            std::swap(a, b);\n        if (a > x || b >\
    \ y)\n            continue;\n        for (std::size_t count = best + 1; count--\
    \ > 0;) {\n            for (U w = 0; w + a < width; ++w) {\n                auto\
    \ src = dp[count * width + w];\n                if (src > y - b)\n           \
    \         continue;\n                auto &dest = dp[(count + 1) * width + w +\
    \ a];\n                dest = std::min(dest, src + b);\n                best =\
    \ std::max(best, count + 1);\n            }\n        }\n    }\n    return std::min(d.size(),\
    \ best + 1);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTasteMealStopping.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTasteMealStopping.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nusing TwoTasteDish = std::pair<std::uint32_t, std::uint32_t>;\ninline std::size_t\
    \ minimum_two_taste_meals(std::span<const TwoTasteDish> d, std::uint64_t x,\n\
    \                                           std::uint64_t y) {\n    auto one =\
    \ [&](bool second, std::uint64_t left) {\n        std::vector<std::uint32_t> v;\n\
    \        for (auto a : d)\n            v.push_back(second ? a.second : a.first);\n\
    \        std::sort(v.rbegin(), v.rend());\n        for (std::size_t i = 0; i <\
    \ v.size(); ++i) {\n            if (v[i] > left)\n                return i + 1;\n\
    \            left -= v[i];\n        }\n        return v.size();\n    };\n    return\
    \ std::min(one(false, x), one(true, y));\n}\ninline std::size_t maximum_two_taste_meals(std::span<const\
    \ TwoTasteDish> d, std::uint32_t x, std::uint32_t y,\n                       \
    \                    std::size_t cell_cap = 5000000) {\n    using U = std::uint64_t;\n\
    \    if (d.empty())\n        return 0;\n    bool swap = x > y;\n    if (swap)\n\
    \        std::swap(x, y);\n    U width = U(x) + 1;\n    if (width > cell_cap ||\
    \ d.size() >= cell_cap / width)\n        throw std::length_error(\"meal DP cell\
    \ cap\");\n    U inf = U(y) + 1;\n    std::vector<U> dp((d.size() + 1) * static_cast<std::size_t>(width),\
    \ inf);\n    dp[0] = 0;\n    std::size_t best = 0;\n    for (auto [a, b] : d)\
    \ {\n        if (swap)\n            std::swap(a, b);\n        if (a > x || b >\
    \ y)\n            continue;\n        for (std::size_t count = best + 1; count--\
    \ > 0;) {\n            for (U w = 0; w + a < width; ++w) {\n                auto\
    \ src = dp[count * width + w];\n                if (src > y - b)\n           \
    \         continue;\n                auto &dest = dp[(count + 1) * width + w +\
    \ a];\n                dest = std::min(dest, src + b);\n                best =\
    \ std::max(best, count + 1);\n            }\n        }\n    }\n    return std::min(d.size(),\
    \ best + 1);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoTasteMealStopping.hpp
  requiredBy:
  - tests/multiset_expansion_20.cpp
  - tests/multiset_expansion_20_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoTasteMealStopping.hpp
layout: document
title: "\u4E8C\u3064\u306E\u5473\u306E\u7D2F\u8A08\u304C\u4E0A\u9650\u3092\u521D\u3081\
  \u3066\u8D85\u3048\u308B\u307E\u3067\u3001\u4F55\u76BF\u98DF\u3079\u308B\u304B\u306E\
  \u6700\u5C0F\u5024\u3068\u6700\u5927\u5024\u3092\u6C42\u3081\u308B"
---

各皿に非負の甘さと塩味がある。自由に並べ替えた食事を先頭から食べ、どちらかの累計が上限を初めて超えた皿までで終了する。 食べる皿数の最小値と最大値をそれぞれ別APIで返す。

## API

`minimum_two_taste_meals(dishes,x,y)` は各上限を64ビットで受ける。最大版 `maximum_two_taste_meals(dishes,x,y,cell_cap)` は小さい側の上限を使う擬多項式DPで、セル数上限超過は例外。両APIとも超えた皿を含み、全皿が上限内なら皿数を返す。

~~~cpp
#include "daily/algorithm/TwoTasteMealStopping.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<TwoTasteDish>d{ {4,0},{0,4},{2,2} }; assert(minimum_two_taste_meals(d,3,3)==1 && maximum_two_taste_meals(d,3,3)==2);
}
~~~

## 正当性と計算量

最も早い超過は、どちらか一方だけに注目し値の大きい順に食べれば達成できる。最も遅い超過は、二属性とも上限内で食べられる部分集合の最大要素数に、残りがあれば1を足す。皿数と一方の総量を状態にし、もう一方の最小総量を0-1 DPで求める。

皿数 $N$ と小さい側の上限 $S$ に対し、最小版は時間 $O(N\log N)$・空間 $O(N)$。最大版は時間 $O(N^2(S+1))$・空間 $O(N(S+1))$。
