---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_30.cpp
    title: tests/multiset_expansion_30.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_30_samples.cpp
    title: tests/multiset_expansion_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedEightCoinVend.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedEightCoinVend.hpp
  bundledCode: "#line 2 \"daily/algorithm/RepeatedEightCoinVend.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedEightCoinVend.hpp.html\n\
    #include <algorithm>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<unsigned> repeated_eight_coin_vend(unsigned\
    \ count, unsigned ones, unsigned fives,\n                                    \
    \                    unsigned tens) {\n    if (count > 150 || ones > 500 || fives\
    \ > 100 || tens > 50)\n        throw std::out_of_range(\"vend limits\");\n   \
    \ unsigned value = ones + 5 * fives + 10 * tens;\n    if (value < 8 * count)\n\
    \        return std::nullopt;\n    unsigned nf = fives + count + 1, nt = tens\
    \ + 1, inf = 1000000;\n    std::vector<unsigned> d(nf * nt, inf), e(d);\n    d[fives\
    \ * nt + tens] = 0;\n    for (unsigned t = 0; t < count; ++t) {\n        std::fill(e.begin(),\
    \ e.end(), inf);\n        for (unsigned f = 0; f < nf; ++f)\n            for (unsigned\
    \ h = 0; h < nt; ++h)\n                if (d[f * nt + h] < inf) {\n          \
    \          unsigned w = value - 8 * t - 5 * f - 10 * h;\n                    auto\
    \ set = [&](unsigned ff, unsigned hh, unsigned cost) {\n                     \
    \   auto &v = e[ff * nt + hh];\n                        v = std::min(v, d[f *\
    \ nt + h] + cost);\n                    };\n                    if (w >= 8)\n\
    \                        set(f, h, 8);\n                    if (f && w >= 3)\n\
    \                        set(f - 1, h, 4);\n                    if (f >= 2)\n\
    \                        set(f - 2, h, 2);\n                    if (h) {\n   \
    \                     set(f, h - 1, 1);\n                        if (w >= 3)\n\
    \                            set(f + 1, h - 1, 4);\n                    }\n  \
    \              }\n        d.swap(e);\n    }\n    auto ans = *std::min_element(d.begin(),\
    \ d.end());\n    if (ans == inf)\n        return std::nullopt;\n    return ans;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedEightCoinVend.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedEightCoinVend.hpp.html\n\
    #include <algorithm>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<unsigned> repeated_eight_coin_vend(unsigned\
    \ count, unsigned ones, unsigned fives,\n                                    \
    \                    unsigned tens) {\n    if (count > 150 || ones > 500 || fives\
    \ > 100 || tens > 50)\n        throw std::out_of_range(\"vend limits\");\n   \
    \ unsigned value = ones + 5 * fives + 10 * tens;\n    if (value < 8 * count)\n\
    \        return std::nullopt;\n    unsigned nf = fives + count + 1, nt = tens\
    \ + 1, inf = 1000000;\n    std::vector<unsigned> d(nf * nt, inf), e(d);\n    d[fives\
    \ * nt + tens] = 0;\n    for (unsigned t = 0; t < count; ++t) {\n        std::fill(e.begin(),\
    \ e.end(), inf);\n        for (unsigned f = 0; f < nf; ++f)\n            for (unsigned\
    \ h = 0; h < nt; ++h)\n                if (d[f * nt + h] < inf) {\n          \
    \          unsigned w = value - 8 * t - 5 * f - 10 * h;\n                    auto\
    \ set = [&](unsigned ff, unsigned hh, unsigned cost) {\n                     \
    \   auto &v = e[ff * nt + hh];\n                        v = std::min(v, d[f *\
    \ nt + h] + cost);\n                    };\n                    if (w >= 8)\n\
    \                        set(f, h, 8);\n                    if (f && w >= 3)\n\
    \                        set(f - 1, h, 4);\n                    if (f >= 2)\n\
    \                        set(f - 2, h, 2);\n                    if (h) {\n   \
    \                     set(f, h - 1, 1);\n                        if (w >= 3)\n\
    \                            set(f + 1, h - 1, 4);\n                    }\n  \
    \              }\n        d.swap(e);\n    }\n    auto ans = *std::min_element(d.begin(),\
    \ d.end());\n    if (ans == inf)\n        return std::nullopt;\n    return ans;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepeatedEightCoinVend.hpp
  requiredBy:
  - tests/multiset_expansion_30_samples.cpp
  - tests/multiset_expansion_30.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedEightCoinVend.hpp
layout: document
title: "1\u30FB5\u30FB10\u984D\u9762\u3067\u4FA1\u683C8\u306E\u8CB7\u7269\u3092\u7E70\
  \u308A\u8FD4\u3057\u3001\u6295\u5165\u3059\u308B\u786C\u8CA8\u306E\u7DCF\u679A\u6570\
  \u3092\u6700\u5C0F\u5316\u3059\u308B"
---

初期財布の額面別個数が与えられる。価格8の品を一個ずつ買い、機械は最少枚数で釣銭を返す。受け取った硬貨も次回以降に使える。 指定個数を買うのに必要な投入枚数の最小値を返す。資金不足なら解なし。

## API

`repeated_eight_coin_vend(count,ones,fives,tens)`。個数上限は順に150,500,100,50。料金に届いた時点で精算。返却枚数は費用に含めない。

~~~cpp
#include "daily/algorithm/RepeatedEightCoinVend.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(repeated_eight_coin_vend(2,2,1,1)==5);
}
~~~

## 正当性と計算量

一回の支払と釣銭の共通硬貨を相殺すると、8枚の1、5と1三枚、5二枚、10一枚、10と1三枚の五形態で十分。最後だけ釣銭として5を得る。購入数が定まると総残金が決まるので、5と10の残数だけを状態にし最少投入枚数を更新する。

購入数 $C$、初期5・10硬貨数 $F,T$ として時間 $O(C(F+C+1)(T+1))$、空間 $O((F+C+1)(T+1))$。
