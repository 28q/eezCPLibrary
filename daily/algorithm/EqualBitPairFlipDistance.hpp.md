---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_01.cpp
    title: tests/sequence_transforms/range_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualBitPairFlipDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualBitPairFlipDistance.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualBitPairFlipDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualBitPairFlipDistance.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n// One move: 00 <-> 11 on adjacent\
    \ positions; 01 and 10 cannot be selected.\ninline std::optional<std::int64_t>\
    \ equal_bit_pair_flip_distance(\n        std::span<const int> p, std::span<const\
    \ int> q) {\n    if (p.size()!=q.size()) return std::nullopt;\n    if (p.size()>std::size_t(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"sequence too long\");\n    std::int64_t balance=0,cost=0;\n\
    \    for (std::size_t i=0;i<p.size();++i) {\n        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1)) return std::nullopt;\n        const int parity=int(i%2);\n    \
    \    balance+=(p[i]^parity)-(q[i]^parity);\n        cost+=balance<0?-balance:balance;\n\
    \    }\n    return balance?std::nullopt:std::optional{cost};\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualBitPairFlipDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualBitPairFlipDistance.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n// One move: 00 <-> 11 on adjacent\
    \ positions; 01 and 10 cannot be selected.\ninline std::optional<std::int64_t>\
    \ equal_bit_pair_flip_distance(\n        std::span<const int> p, std::span<const\
    \ int> q) {\n    if (p.size()!=q.size()) return std::nullopt;\n    if (p.size()>std::size_t(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"sequence too long\");\n    std::int64_t balance=0,cost=0;\n\
    \    for (std::size_t i=0;i<p.size();++i) {\n        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1)) return std::nullopt;\n        const int parity=int(i%2);\n    \
    \    balance+=(p[i]^parity)-(q[i]^parity);\n        cost+=balance<0?-balance:balance;\n\
    \    }\n    return balance?std::nullopt:std::optional{cost};\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualBitPairFlipDistance.hpp
  requiredBy:
  - tests/sequence_transforms/range_01.cpp
  timestamp: '2026-12-25 01:47:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualBitPairFlipDistance.hpp
layout: document
title: "\u96A3\u63A5\u3059\u308B 00\u219411 \u306E\u7F6E\u63DB\u306B\u3088\u308B\u4E8C\
  \u5024\u5217\u5909\u63DB"
---

二値列 $P,Q$ に対し、隣接する $00$ と $11$ の置き換えだけで一致させる最小回数を求める。

## API

`eez::daily::equal_bit_pair_flip_distance(p,q)`

隣接する 01,10 は選べない。二値でない入力・長さ違い・到達不能は `std::nullopt`。数値は int64_t。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualBitPairFlipDistance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,1}, q{1,0,0};
    assert(equal_bit_pair_flip_distance(p,q)==2);
}
~~~

## 成立する理由

奇数番目のビットだけを反転してから見ると、一手は異なる隣接ビットの交換になる。$1$ の個数が同じことが必要十分。各境界を越えなければならない $1$ の個数は、両列の左側の $1$ の個数差の絶対値。左から同順位の $1$ 同士を対応させれば、この下界を全境界で同時に達成する。
