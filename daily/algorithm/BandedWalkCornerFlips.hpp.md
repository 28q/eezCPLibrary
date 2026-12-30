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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BandedWalkCornerFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BandedWalkCornerFlips.hpp
  bundledCode: "#line 2 \"daily/algorithm/BandedWalkCornerFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BandedWalkCornerFlips.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n// A corner height between equal neighbors is reflected by +/-2; all heights\n\
    // must stay within the closed per-position corridor [low[i],high[i]].\ninline\
    \ std::optional<std::int64_t> banded_walk_corner_flip_distance(\n        std::span<const\
    \ int> p,std::span<const int> q,std::span<const int> low,std::span<const int>\
    \ high){\n    const auto n=p.size();if(n!=q.size() || n!=low.size() || n!=high.size())return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    if(n && (p.front()!=q.front() || p.back()!=q.back()))return\
    \ std::nullopt;\n    auto absdiff=[](int a,int b){return a>b?std::int64_t(a)-b:std::int64_t(b)-a;};\n\
    \    std::int64_t moves=0;\n    for(std::size_t i=0;i<n;++i){\n        if(std::min(p[i],q[i])<low[i]\
    \ || std::max(p[i],q[i])>high[i])return std::nullopt;\n        if(i && (absdiff(p[i],p[i-1])!=1\
    \ || absdiff(q[i],q[i-1])!=1))return std::nullopt;\n        moves+=absdiff(p[i],q[i])/2;\n\
    \    }\n    return moves;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BandedWalkCornerFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BandedWalkCornerFlips.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n// A corner height between equal neighbors is reflected by +/-2; all heights\n\
    // must stay within the closed per-position corridor [low[i],high[i]].\ninline\
    \ std::optional<std::int64_t> banded_walk_corner_flip_distance(\n        std::span<const\
    \ int> p,std::span<const int> q,std::span<const int> low,std::span<const int>\
    \ high){\n    const auto n=p.size();if(n!=q.size() || n!=low.size() || n!=high.size())return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    if(n && (p.front()!=q.front() || p.back()!=q.back()))return\
    \ std::nullopt;\n    auto absdiff=[](int a,int b){return a>b?std::int64_t(a)-b:std::int64_t(b)-a;};\n\
    \    std::int64_t moves=0;\n    for(std::size_t i=0;i<n;++i){\n        if(std::min(p[i],q[i])<low[i]\
    \ || std::max(p[i],q[i])>high[i])return std::nullopt;\n        if(i && (absdiff(p[i],p[i-1])!=1\
    \ || absdiff(q[i],q[i-1])!=1))return std::nullopt;\n        moves+=absdiff(p[i],q[i])/2;\n\
    \    }\n    return moves;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BandedWalkCornerFlips.hpp
  requiredBy:
  - tests/sequence_transforms/range_03.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BandedWalkCornerFlips.hpp
layout: document
title: "\u96A3\u63A5\u5DEE\xB11\u30FB\u5404\u70B9\u4E0A\u4E0B\u9650\u4ED8\u304D\u306E\
  \u5C40\u6240\u6975\u5024\u53CD\u8EE2\u306B\u3088\u308B\u5217\u5909\u63DB"
---

各歩幅が ±1 の高度列を、各点の許容高度帯から出ずに内側の山と谷を入れ替えて変形する。 最小反転数。端点は固定。

## API

`eez::daily::banded_walk_corner_flip_distance(p,q,low,high)`

左右の隣が同じ高さの点を反射し、その高さだけ ±2。端点違い、不正な歩道・帯・長さ違いは `std::nullopt`。上下限は両端を含む。 N が INT_MAX を超えると `std::length_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BandedWalkCornerFlips.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,0}, q{0,-1,0}, lo(3,-1), hi(3,1);
    assert(banded_walk_corner_flip_distance(p,q,lo,hi)==1);
}
~~~

## 成立する理由

一手で一か所だけ 2 動くため、絶対高度差の総和の半分が下界。二道の各点の低いほうを取った道も歩幅 ±1 で、帯内にある。現在の道がこの低い道より高い点のうち、現在高度が最大の点は山：より高い隣があればその隣でも低い道との差が正となり、最大性に反する。山を下げて低い道に合わせ、もう片方からの操作を逆にたどる。差が 2 ずつ縮み、帯も破らない。
