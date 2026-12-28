---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_33.cpp
    title: tests/multiset_expansion_33.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_33_samples.cpp
    title: tests/multiset_expansion_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnlabeledCircularGroupCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnlabeledCircularGroupCounts.hpp
  bundledCode: "#line 2 \"daily/algorithm/UnlabeledCircularGroupCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UnlabeledCircularGroupCounts.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t unlabeled_circular_group_counts(std::span<const\
    \ unsigned> v,\n                                                     std::optional<std::uint32_t>\
    \ mod = std::nullopt) {\n    using U = std::uint64_t;\n    unsigned n = 0;\n \
    \   if (mod && !*mod)\n        throw std::invalid_argument(\"mod\");\n    for\
    \ (auto x : v) {\n        if (!x || x > 1000000 - n)\n            throw std::invalid_argument(\"\
    group sizes\");\n        n += x;\n    }\n    if (!mod && n > 20)\n        throw\
    \ std::length_error(\"exact count\");\n    std::vector<unsigned> spf(n + 1), f(n\
    \ + 1);\n    std::vector<int> e(n + 1);\n    for (unsigned i = 2; i <= n; ++i)\n\
    \        if (!spf[i])\n            for (unsigned j = i; j <= n; j += i)\n    \
    \            if (!spf[j])\n                    spf[j] = i;\n    auto factor =\
    \ [&](unsigned x, int s) {\n        while (x > 1) {\n            auto p = spf[x];\n\
    \            e[p] += s;\n            x /= p;\n        }\n    };\n    for (unsigned\
    \ i = 2; i <= n; ++i)\n        factor(i, 1);\n    for (auto x : v) {\n       \
    \ factor(x, -1);\n        ++f[x];\n    }\n    for (auto x : f)\n        for (unsigned\
    \ j = 2; j <= x; ++j)\n            factor(j, -1);\n    U z = mod ? 1 % *mod :\
    \ 1;\n    for (unsigned i = 2; i <= n; ++i)\n        for (int j = 0; j < e[i];\
    \ ++j) {\n            z *= i;\n            if (mod)\n                z %= *mod;\n\
    \        }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnlabeledCircularGroupCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnlabeledCircularGroupCounts.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t unlabeled_circular_group_counts(std::span<const\
    \ unsigned> v,\n                                                     std::optional<std::uint32_t>\
    \ mod = std::nullopt) {\n    using U = std::uint64_t;\n    unsigned n = 0;\n \
    \   if (mod && !*mod)\n        throw std::invalid_argument(\"mod\");\n    for\
    \ (auto x : v) {\n        if (!x || x > 1000000 - n)\n            throw std::invalid_argument(\"\
    group sizes\");\n        n += x;\n    }\n    if (!mod && n > 20)\n        throw\
    \ std::length_error(\"exact count\");\n    std::vector<unsigned> spf(n + 1), f(n\
    \ + 1);\n    std::vector<int> e(n + 1);\n    for (unsigned i = 2; i <= n; ++i)\n\
    \        if (!spf[i])\n            for (unsigned j = i; j <= n; j += i)\n    \
    \            if (!spf[j])\n                    spf[j] = i;\n    auto factor =\
    \ [&](unsigned x, int s) {\n        while (x > 1) {\n            auto p = spf[x];\n\
    \            e[p] += s;\n            x /= p;\n        }\n    };\n    for (unsigned\
    \ i = 2; i <= n; ++i)\n        factor(i, 1);\n    for (auto x : v) {\n       \
    \ factor(x, -1);\n        ++f[x];\n    }\n    for (auto x : f)\n        for (unsigned\
    \ j = 2; j <= x; ++j)\n            factor(j, -1);\n    U z = mod ? 1 % *mod :\
    \ 1;\n    for (unsigned i = 2; i <= n; ++i)\n        for (int j = 0; j < e[i];\
    \ ++j) {\n            z *= i;\n            if (mod)\n                z %= *mod;\n\
    \        }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnlabeledCircularGroupCounts.hpp
  requiredBy:
  - tests/multiset_expansion_33_samples.cpp
  - tests/multiset_expansion_33.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnlabeledCircularGroupCounts.hpp
layout: document
title: "\u6307\u5B9A\u3057\u305F\u4EBA\u6570\u3054\u3068\u306B\u8F2A\u3078\u5206\u3051\
  \u3001\u56DE\u8EE2\u3068\u540C\u30B5\u30A4\u30BA\u306E\u8F2A\u306E\u4EA4\u63DB\u3092\
  \u9664\u3044\u305F\u914D\u7F6E\u6570\u3092\u6C42\u3081\u308B"
---

全員を区別し、各グループの大きさの多重集合を与える。一つの輪の回転、同じ人数の輪の交換は同じ配置として数える。 厳密整数または指定法での配置数を返す。鏡映は区別する。

## API

`unlabeled_circular_group_counts(sizes,mod)`。法なしは20人以下、32ビットの正の法ありは100万人以下。

~~~cpp
#include "daily/algorithm/UnlabeledCircularGroupCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{2,2};assert(unlabeled_circular_group_counts(a)==3 && unlabeled_circular_group_counts(a,2)==1);
}
~~~

## 正当性と計算量

一列に並べた $N!$ 通りを、サイズ $s$ の輪ごとの回転 $s$ 倍、同サイズ $m$ 個の交換 $m!$ 倍で割る。素因数指数で先に差を取れば法が合成数でも逆元は不要。

時間 $O(N\log(N+2))$、空間 $O(N)$。
