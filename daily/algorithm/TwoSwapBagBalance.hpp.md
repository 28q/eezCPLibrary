---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_28.cpp
    title: tests/multiset_expansion_28.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_28_samples.cpp
    title: tests/multiset_expansion_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSwapBagBalance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSwapBagBalance.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoSwapBagBalance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSwapBagBalance.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <iterator>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TwoSwapBagPlan {\n    std::int64_t\
    \ gap;\n    std::vector<std::pair<unsigned, unsigned>> swaps;\n};\ninline TwoSwapBagPlan\
    \ two_swap_bag_balance(std::span<const std::int32_t> a, std::span<const std::int32_t>\
    \ b) {\n    using S = std::int64_t;\n    using T = std::tuple<S, unsigned, unsigned>;\n\
    \    if (a.size() > 2000 || b.size() > 2000)\n        throw std::length_error(\"\
    pair table\");\n    S delta = std::accumulate(a.begin(), a.end(), S{}) - std::accumulate(b.begin(),\
    \ b.end(), S{});\n    auto mag = [](S x) { return x < 0 ? -x : x; };\n    TwoSwapBagPlan\
    \ z{mag(delta), {}};\n    for (unsigned i = 0; i < a.size(); ++i)\n        for\
    \ (unsigned j = 0; j < b.size(); ++j) {\n            auto g = mag(delta + 2 *\
    \ (S(b[j]) - a[i]));\n            if (g < z.gap)\n                z = {g, {std::pair{i,\
    \ j}}};\n        }\n    if (!z.gap || a.size() < 2 || b.size() < 2)\n        return\
    \ z;\n    std::vector<T> p;\n    p.reserve(b.size() * (b.size() - 1) / 2);\n \
    \   for (unsigned j = 0; j < b.size(); ++j)\n        for (unsigned l = 0; l <\
    \ j; ++l)\n            p.emplace_back(2 * (S(b[l]) + b[j]), l, j);\n    std::sort(p.begin(),\
    \ p.end());\n    for (unsigned i = 0; i < a.size(); ++i)\n        for (unsigned\
    \ h = 0; h < i; ++h) {\n            auto target = 2 * (S(a[h]) + a[i]) - delta;\n\
    \            auto it = std::lower_bound(p.begin(), p.end(), T{target, 0, 0});\n\
    \            auto try_one = [&](const T &v) {\n                auto [s, j, l]\
    \ = v;\n                auto g = mag(s - target);\n                if (g < z.gap)\n\
    \                    z = {g, {std::pair{h, j}, std::pair{i, l}}};\n          \
    \  };\n            if (it != p.end())\n                try_one(*it);\n       \
    \     if (it != p.begin())\n                try_one(*std::prev(it));\n       \
    \     if (!z.gap)\n                return z;\n        }\n    return z;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSwapBagBalance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSwapBagBalance.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <iterator>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TwoSwapBagPlan {\n    std::int64_t\
    \ gap;\n    std::vector<std::pair<unsigned, unsigned>> swaps;\n};\ninline TwoSwapBagPlan\
    \ two_swap_bag_balance(std::span<const std::int32_t> a, std::span<const std::int32_t>\
    \ b) {\n    using S = std::int64_t;\n    using T = std::tuple<S, unsigned, unsigned>;\n\
    \    if (a.size() > 2000 || b.size() > 2000)\n        throw std::length_error(\"\
    pair table\");\n    S delta = std::accumulate(a.begin(), a.end(), S{}) - std::accumulate(b.begin(),\
    \ b.end(), S{});\n    auto mag = [](S x) { return x < 0 ? -x : x; };\n    TwoSwapBagPlan\
    \ z{mag(delta), {}};\n    for (unsigned i = 0; i < a.size(); ++i)\n        for\
    \ (unsigned j = 0; j < b.size(); ++j) {\n            auto g = mag(delta + 2 *\
    \ (S(b[j]) - a[i]));\n            if (g < z.gap)\n                z = {g, {std::pair{i,\
    \ j}}};\n        }\n    if (!z.gap || a.size() < 2 || b.size() < 2)\n        return\
    \ z;\n    std::vector<T> p;\n    p.reserve(b.size() * (b.size() - 1) / 2);\n \
    \   for (unsigned j = 0; j < b.size(); ++j)\n        for (unsigned l = 0; l <\
    \ j; ++l)\n            p.emplace_back(2 * (S(b[l]) + b[j]), l, j);\n    std::sort(p.begin(),\
    \ p.end());\n    for (unsigned i = 0; i < a.size(); ++i)\n        for (unsigned\
    \ h = 0; h < i; ++h) {\n            auto target = 2 * (S(a[h]) + a[i]) - delta;\n\
    \            auto it = std::lower_bound(p.begin(), p.end(), T{target, 0, 0});\n\
    \            auto try_one = [&](const T &v) {\n                auto [s, j, l]\
    \ = v;\n                auto g = mag(s - target);\n                if (g < z.gap)\n\
    \                    z = {g, {std::pair{h, j}, std::pair{i, l}}};\n          \
    \  };\n            if (it != p.end())\n                try_one(*it);\n       \
    \     if (it != p.begin())\n                try_one(*std::prev(it));\n       \
    \     if (!z.gap)\n                return z;\n        }\n    return z;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoSwapBagBalance.hpp
  requiredBy:
  - tests/multiset_expansion_28.cpp
  - tests/multiset_expansion_28_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoSwapBagBalance.hpp
layout: document
title: "\u4E8C\u888B\u9593\u3092\u9AD8\u3005\u4E8C\u56DE\u4EA4\u63DB\u3057\u3066\u3001\
  \u888B\u3054\u3068\u306E\u7DCF\u548C\u306E\u5DEE\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

整数を持つ二袋があり、一手で両方から一個ずつ選び交換できる。各袋の個数を変えず、交換は高々二回とする。 最小の絶対総和差と、それを実現する交換元の添字対を返す。

## API

`two_swap_bag_balance(a,b)`。各袋2000要素以下の符号付き32ビット整数。0始まりの添字、空袋も可。

~~~cpp
#include "daily/algorithm/TwoSwapBagBalance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{5,4,3,2,1},b{1,1,1,1}; assert(two_swap_bag_balance(a,b).gap==1);
}
~~~

## 正当性と計算量

最終的に所属袋が変わる元要素は各袋で同じ数で、高々二個。重複添字の交換は同じ所属を持つ0回か1回に置換できる。一方の二個和を整列し、もう一方の二個和から理想の差に最も近い左右の候補を試す。

二袋の大きさ $N,M$ として時間 $O(NM+(N^2+M^2)\log(M+2))$、空間 $O(M^2)$。
