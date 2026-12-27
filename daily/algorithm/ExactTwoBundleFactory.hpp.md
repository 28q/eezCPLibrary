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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactTwoBundleFactory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactTwoBundleFactory.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactTwoBundleFactory.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactTwoBundleFactory.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct TwoBundleFactoryPlan {\n\
    \    std::uint64_t cost, singles, bundles_a, bundles_b;\n};\ninline TwoBundleFactoryPlan\
    \ exact_two_bundle_factory(std::uint64_t n, std::uint64_t unit, std::uint64_t\
    \ a,\n                                                     std::uint64_t ca, std::uint64_t\
    \ b, std::uint64_t cb) {\n    using U = std::uint64_t;\n    if (!a || !b || std::max({n,\
    \ unit, a, ca, b, cb}) > 1000000000)\n        throw std::out_of_range(\"factory\
    \ bounds\");\n    bool flip = ca * b > cb * a;\n    if (flip) {\n        std::swap(a,\
    \ b);\n        std::swap(ca, cb);\n    }\n    TwoBundleFactoryPlan best{unit *\
    \ n, n, 0, 0};\n    auto tryit = [&](U x, U y) {\n        U left = n - x * a -\
    \ y * b, v = left * unit + x * ca + y * cb;\n        if (v < best.cost)\n    \
    \        best = {v, left, flip ? y : x, flip ? x : y};\n    };\n    U bound =\
    \ std::min(n / b, a / std::gcd(a, b) - 1);\n    if (n / a < bound) {\n       \
    \ for (U x = 0; x <= n / a; ++x)\n            tryit(x, cb < b * unit ? (n - x\
    \ * a) / b : 0);\n    } else {\n        for (U y = 0; y <= bound; ++y)\n     \
    \       tryit(ca < a * unit ? (n - y * b) / a : 0, y);\n    }\n    return best;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactTwoBundleFactory.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactTwoBundleFactory.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct TwoBundleFactoryPlan {\n\
    \    std::uint64_t cost, singles, bundles_a, bundles_b;\n};\ninline TwoBundleFactoryPlan\
    \ exact_two_bundle_factory(std::uint64_t n, std::uint64_t unit, std::uint64_t\
    \ a,\n                                                     std::uint64_t ca, std::uint64_t\
    \ b, std::uint64_t cb) {\n    using U = std::uint64_t;\n    if (!a || !b || std::max({n,\
    \ unit, a, ca, b, cb}) > 1000000000)\n        throw std::out_of_range(\"factory\
    \ bounds\");\n    bool flip = ca * b > cb * a;\n    if (flip) {\n        std::swap(a,\
    \ b);\n        std::swap(ca, cb);\n    }\n    TwoBundleFactoryPlan best{unit *\
    \ n, n, 0, 0};\n    auto tryit = [&](U x, U y) {\n        U left = n - x * a -\
    \ y * b, v = left * unit + x * ca + y * cb;\n        if (v < best.cost)\n    \
    \        best = {v, left, flip ? y : x, flip ? x : y};\n    };\n    U bound =\
    \ std::min(n / b, a / std::gcd(a, b) - 1);\n    if (n / a < bound) {\n       \
    \ for (U x = 0; x <= n / a; ++x)\n            tryit(x, cb < b * unit ? (n - x\
    \ * a) / b : 0);\n    } else {\n        for (U y = 0; y <= bound; ++y)\n     \
    \       tryit(ca < a * unit ? (n - y * b) / a : 0, y);\n    }\n    return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactTwoBundleFactory.hpp
  requiredBy:
  - tests/multiset_expansion_20.cpp
  - tests/multiset_expansion_20_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactTwoBundleFactory.hpp
layout: document
title: "\u5358\u54C1\u3068\u4E8C\u3064\u306E\u56FA\u5B9A\u30B5\u30A4\u30BA\u306E\u30BB\
  \u30C3\u30C8\u3067\u76EE\u6A19\u500B\u6570\u3092\u3061\u3087\u3046\u3069\u4F5C\u308B\
  \u8CFC\u5165\u8CBB\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

単品の単価と二種類のセットの個数・価格が与えられ、どの種類も無制限に利用できる。目標個数を超えて購入することは禁止する。 最少費用と各セット・単品の使用個数を返す。

## API

`exact_two_bundle_factory(n,single,a,price_a,b,price_b)`。目標個数・サイズ・各価格は $10^9$ 以下、セットサイズは正。目標・価格0にも対応。

~~~cpp
#include "daily/algorithm/ExactTwoBundleFactory.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=exact_two_bundle_factory(11,5,4,9,3,8); assert(z.cost==26 && z.bundles_a==2 && z.bundles_b==1);
}
~~~

## 正当性と計算量

単位費の安いセットを $A$（サイズ $a$）、もう一種を $B$（サイズ $b$）とする。$B$ を $a/\gcd(a,b)$ 組使った分は同じ個数の $A$ 群で置き換えられるため、その未満に絞れる。$A$ の個数を全列挙した方が速ければそちらを使う。一方の個数を固定すれば他方のセットは単品より安い間だけ最大個数買えばよい。

時間 $O(1+\min(\lfloor N/a\rfloor,\lfloor N/b\rfloor,a/\gcd(a,b)))$、空間 $O(1)$。特に $O(\sqrt N+1)$。
