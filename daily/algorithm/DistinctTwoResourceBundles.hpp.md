---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_19.cpp
    title: tests/multiset_expansion_19.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_19_samples.cpp
    title: tests/multiset_expansion_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctTwoResourceBundles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctTwoResourceBundles.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctTwoResourceBundles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctTwoResourceBundles.hpp.html\n\
    #include <algorithm>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass DistinctTwoResourceBundles {\n    unsigned R_,\
    \ B_;\n    std::vector<unsigned> d;\n\n  public:\n    DistinctTwoResourceBundles(unsigned\
    \ red, unsigned blue) : R_(red), B_(blue) {\n        if (red > 500 || blue > 500)\n\
    \            throw std::out_of_range(\"bundle caps <=500\");\n        auto width\
    \ = blue + 1;\n        d.assign((red + 1) * width, 0);\n        for (unsigned\
    \ x = 0; x * (x + 1) / 2 <= red; ++x) {\n            std::vector<std::pair<unsigned,\
    \ unsigned>> options;\n            for (unsigned t = 1;; ++t) {\n            \
    \    unsigned r = x * t, b = t * (t - 1) / 2 + (x == 0 ? t : 0);\n           \
    \     if (r > red || b > blue)\n                    break;\n                options.emplace_back(r,\
    \ b);\n            }\n            for (unsigned ri = red + 1; ri-- > 0;) {\n \
    \               for (unsigned bi = blue + 1; bi-- > 0;) {\n                  \
    \  auto &cur = d[ri * width + bi];\n                    for (unsigned j = 0; j\
    \ < options.size(); ++j) {\n                        auto [r, b] = options[j];\n\
    \                        if (r > ri || b > bi)\n                            break;\n\
    \                        cur = std::max(cur, d[(ri - r) * width + bi - b] + j\
    \ + 1);\n                    }\n                }\n            }\n        }\n\
    \    }\n    unsigned max_groups(unsigned r, unsigned b) const {\n        if (r\
    \ > R_ || b > B_)\n            throw std::out_of_range(\"outside precomputed bundle\
    \ caps\");\n        return d[r * (B_ + 1) + b];\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctTwoResourceBundles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctTwoResourceBundles.hpp.html\n\
    #include <algorithm>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass DistinctTwoResourceBundles {\n    unsigned R_,\
    \ B_;\n    std::vector<unsigned> d;\n\n  public:\n    DistinctTwoResourceBundles(unsigned\
    \ red, unsigned blue) : R_(red), B_(blue) {\n        if (red > 500 || blue > 500)\n\
    \            throw std::out_of_range(\"bundle caps <=500\");\n        auto width\
    \ = blue + 1;\n        d.assign((red + 1) * width, 0);\n        for (unsigned\
    \ x = 0; x * (x + 1) / 2 <= red; ++x) {\n            std::vector<std::pair<unsigned,\
    \ unsigned>> options;\n            for (unsigned t = 1;; ++t) {\n            \
    \    unsigned r = x * t, b = t * (t - 1) / 2 + (x == 0 ? t : 0);\n           \
    \     if (r > red || b > blue)\n                    break;\n                options.emplace_back(r,\
    \ b);\n            }\n            for (unsigned ri = red + 1; ri-- > 0;) {\n \
    \               for (unsigned bi = blue + 1; bi-- > 0;) {\n                  \
    \  auto &cur = d[ri * width + bi];\n                    for (unsigned j = 0; j\
    \ < options.size(); ++j) {\n                        auto [r, b] = options[j];\n\
    \                        if (r > ri || b > bi)\n                            break;\n\
    \                        cur = std::max(cur, d[(ri - r) * width + bi - b] + j\
    \ + 1);\n                    }\n                }\n            }\n        }\n\
    \    }\n    unsigned max_groups(unsigned r, unsigned b) const {\n        if (r\
    \ > R_ || b > B_)\n            throw std::out_of_range(\"outside precomputed bundle\
    \ caps\");\n        return d[r * (B_ + 1) + b];\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctTwoResourceBundles.hpp
  requiredBy:
  - tests/multiset_expansion_19.cpp
  - tests/multiset_expansion_19_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctTwoResourceBundles.hpp
layout: document
title: "\u4E8C\u8272\u306E\u54C1\u3092\u4F7F\u3044\u5207\u3063\u3066\u3001\u8272\u3054\
  \u3068\u306E\u500B\u6570\u306E\u7D44\u304C\u3059\u3079\u3066\u7570\u306A\u308B\u975E\
  \u7A7A\u675F\u3092\u6700\u5927\u6570\u4F5C\u308B"
---

同じ色どうしは区別しない赤品 $R$ 個と青品 $B$ 個がある。各束に少なくとも一品入れ、どの二束も赤・青の個数の組が一致しないようにする。 作れる束数の最大値を返す。指定上限までの複数質問を一度の前計算で扱う。

## API

`DistinctTwoResourceBundles(max_red,max_blue)` を作り `max_groups(r,b)` で問い合わせる。両上限は0..500。両方0なら0。

~~~cpp
#include "daily/algorithm/DistinctTwoResourceBundles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DistinctTwoResourceBundles f(3,3); assert(f.max_groups(2,2)==3 && f.max_groups(0,3)==2);
}
~~~

## 正当性と計算量

赤個数 $x$ が同じ束が $t$ 個あるとき、最小青合計は $0+\cdots+(t-1)$（$x=0$ は $1+\cdots+t$）。使う正の赤個数を小さい順に1,2,…へ圧縮できるため、試す最大 $x$ は $x(x+1)/2\le R$ まで。各 $x$ ごとに二次元容量DPを一回更新する。残量がある場合は辞書順最大の既存束に全部足しても別の束と一致せず、容量以下から全量使用へ移せる。

 $U=R+1,V=B+1$ として前処理時間 $O(UV\sqrt{UV})$、空間 $O(UV)$、質問 $O(1)$。
