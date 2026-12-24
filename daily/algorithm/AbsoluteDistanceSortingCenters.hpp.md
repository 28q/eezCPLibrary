---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_07.cpp
    title: tests/sequence_transforms/range_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AbsoluteDistanceSortingCenters.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsoluteDistanceSortingCenters.hpp
  bundledCode: "#line 2 \"daily/algorithm/AbsoluteDistanceSortingCenters.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/AbsoluteDistanceSortingCenters.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <utility>\n\nnamespace eez::daily {\n// Choose one integer\
    \ x in [lo,hi]; replace every p[i] by its distance from x.\ninline std::optional<std::pair<std::int64_t,std::int64_t>>\
    \ absolute_distance_sorting_centers(\n        std::span<const int> p,std::int64_t\
    \ lo,std::int64_t hi){\n    for(std::size_t i=1;i<p.size();++i){\n        const\
    \ auto s=std::int64_t(p[i-1])+p[i];\n        if(p[i-1]<p[i])hi=std::min(hi,s/2-std::int64_t(s%2<0));\n\
    \        if(p[i-1]>p[i])lo=std::max(lo,s/2+std::int64_t(s%2>0));\n    }\n    if(lo>hi)return\
    \ std::nullopt;\n    return std::pair{lo,hi};\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsoluteDistanceSortingCenters.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AbsoluteDistanceSortingCenters.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <utility>\n\nnamespace eez::daily {\n// Choose one integer\
    \ x in [lo,hi]; replace every p[i] by its distance from x.\ninline std::optional<std::pair<std::int64_t,std::int64_t>>\
    \ absolute_distance_sorting_centers(\n        std::span<const int> p,std::int64_t\
    \ lo,std::int64_t hi){\n    for(std::size_t i=1;i<p.size();++i){\n        const\
    \ auto s=std::int64_t(p[i-1])+p[i];\n        if(p[i-1]<p[i])hi=std::min(hi,s/2-std::int64_t(s%2<0));\n\
    \        if(p[i-1]>p[i])lo=std::max(lo,s/2+std::int64_t(s%2>0));\n    }\n    if(lo>hi)return\
    \ std::nullopt;\n    return std::pair{lo,hi};\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AbsoluteDistanceSortingCenters.hpp
  requiredBy:
  - tests/sequence_transforms/range_07.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AbsoluteDistanceSortingCenters.hpp
layout: document
title: "\u4E00\u3064\u306E\u4E2D\u5FC3\u304B\u3089\u306E\u7D76\u5BFE\u8DDD\u96E2\u3092\
  \u975E\u6E1B\u5C11\u9806\u306B\u3059\u308B"
---

全要素を一度だけ同じ整数 x からの絶対距離に置換し、できた列を非減少にする。 指定閉区間内の可能な x の全範囲。

## API

`eez::daily::absolute_distance_sorting_centers(p,lo,hi)`

P は int。x の指定範囲は符号付き 64 ビット。該当中心が無ければ std::nullopt。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AbsoluteDistanceSortingCenters.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,5};
    auto a=absolute_distance_sorting_centers(p,-20,20);
    assert(a && a->first==2 && a->second==3);
}
~~~

## 成立する理由

隣り合う a,b の距離の大小は二点の中点だけで切り替わる。a<b なら $2x\le a+b$、a>b ならその逆。等しい二点は条件を与えない。負の奇数も切上げ・切捨てを区別して各条件を区間に交差させる。
