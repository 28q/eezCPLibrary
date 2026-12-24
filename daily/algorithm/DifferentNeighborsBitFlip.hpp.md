---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_03.cpp
    title: tests/sequence_transforms/range_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentNeighborsBitFlip.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DifferentNeighborsBitFlip.hpp
  bundledCode: "#line 2 \"daily/algorithm/DifferentNeighborsBitFlip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentNeighborsBitFlip.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\n// An interior\
    \ bit can be flipped iff its left and right neighbors disagree.\ninline std::optional<std::int64_t>\
    \ different_neighbors_bit_flip_distance(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size();if(n!=q.size())return std::nullopt;\n  \
    \  if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    std::int64_t flow=0,ans=0;\n    for(std::size_t i=0;i<n;++i){\n\
    \        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;\n\
    \        if(i){flow+=int(p[i]!=p[i-1])-int(q[i]!=q[i-1]);ans+=flow<0?-flow:flow;}\n\
    \    }\n    if(flow || (n && p.front()!=q.front()))return std::nullopt;\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DifferentNeighborsBitFlip.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentNeighborsBitFlip.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\n// An interior\
    \ bit can be flipped iff its left and right neighbors disagree.\ninline std::optional<std::int64_t>\
    \ different_neighbors_bit_flip_distance(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size();if(n!=q.size())return std::nullopt;\n  \
    \  if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    std::int64_t flow=0,ans=0;\n    for(std::size_t i=0;i<n;++i){\n\
    \        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;\n\
    \        if(i){flow+=int(p[i]!=p[i-1])-int(q[i]!=q[i-1]);ans+=flow<0?-flow:flow;}\n\
    \    }\n    if(flow || (n && p.front()!=q.front()))return std::nullopt;\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DifferentNeighborsBitFlip.hpp
  requiredBy:
  - tests/sequence_transforms/range_03.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DifferentNeighborsBitFlip.hpp
layout: document
title: "\u5DE6\u53F3\u306E\u5024\u304C\u7570\u306A\u308B\u3068\u304D\u3060\u3051\u4E2D\
  \u592E\u3092\u53CD\u8EE2\u3059\u308B"
---

二値列の内部で、左隣と右隣が異なる場合だけ中央を反転し、指定列にする。 最小反転回数。両端は動かない。

## API

`eez::daily::different_neighbors_bit_flip_distance(p,q)`

長さ違い・非二値・到達不能は `std::nullopt`。単発の「左右も同時に押す」操作ではない。 N が INT_MAX を超えると `std::length_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DifferentNeighborsBitFlip.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,1},q{0,1,1};
    assert(different_neighbors_bit_flip_distance(p,q)==1);
}
~~~

## 成立する理由

隣接ビットが異なる境界を 1 として境界列を作る。合法な操作はその列の隣り合う 0,1 の交換とちょうど対応する。先頭ビットと境界数が一致することが必要十分。各境界の左側にある 1 の個数差の絶対値を足すと、1 が渡らなければならない距離の総和になる。左から同じ順位の 1 を対応させて順序を保つと達成できる。
