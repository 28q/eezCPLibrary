---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_02.cpp
    title: tests/sequence_transforms/range_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RangeMinimumErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeMinimumErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/RangeMinimumErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RangeMinimumErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct RangeMinimumErasureStep {std::size_t\
    \ left,right;int value;};\n// Choose a nonempty interval and set every occurrence\
    \ of its CURRENT minimum\n// to zero; zero is not ignored. Positions may remain\
    \ positive in the target.\ninline std::optional<std::vector<RangeMinimumErasureStep>>\
    \ range_minimum_erasure(\n        std::span<const int> p,std::span<const int>\
    \ q){\n    if(p.size()!=q.size())return std::nullopt;\n    std::vector<RangeMinimumErasureStep>\
    \ out;std::vector<std::size_t> stack;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        const int h=p[i];\n        if(h<0 || (q[i]!=0 && q[i]!=h))return std::nullopt;\n\
    \        while(!stack.empty() && out[stack.back()].value>h)stack.pop_back();\n\
    \        const bool equal=!stack.empty() && out[stack.back()].value==h;\n    \
    \    if(q[i]==h){if(equal)stack.pop_back();continue;}\n        if(equal)out[stack.back()].right=i+1;\n\
    \        else{stack.push_back(out.size());out.push_back({i,i+1,h});}\n    }\n\
    \    std::sort(out.begin(),out.end(),[](const auto&a,const auto&b){\n        return\
    \ a.value==b.value?a.left<b.left:a.value<b.value;});\n    return out;\n}\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeMinimumErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RangeMinimumErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct RangeMinimumErasureStep {std::size_t\
    \ left,right;int value;};\n// Choose a nonempty interval and set every occurrence\
    \ of its CURRENT minimum\n// to zero; zero is not ignored. Positions may remain\
    \ positive in the target.\ninline std::optional<std::vector<RangeMinimumErasureStep>>\
    \ range_minimum_erasure(\n        std::span<const int> p,std::span<const int>\
    \ q){\n    if(p.size()!=q.size())return std::nullopt;\n    std::vector<RangeMinimumErasureStep>\
    \ out;std::vector<std::size_t> stack;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        const int h=p[i];\n        if(h<0 || (q[i]!=0 && q[i]!=h))return std::nullopt;\n\
    \        while(!stack.empty() && out[stack.back()].value>h)stack.pop_back();\n\
    \        const bool equal=!stack.empty() && out[stack.back()].value==h;\n    \
    \    if(q[i]==h){if(equal)stack.pop_back();continue;}\n        if(equal)out[stack.back()].right=i+1;\n\
    \        else{stack.push_back(out.size());out.push_back({i,i+1,h});}\n    }\n\
    \    std::sort(out.begin(),out.end(),[](const auto&a,const auto&b){\n        return\
    \ a.value==b.value?a.left<b.left:a.value<b.value;});\n    return out;\n}\n}  //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RangeMinimumErasure.hpp
  requiredBy:
  - tests/sequence_transforms/range_02.cpp
  timestamp: '2026-12-25 01:54:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RangeMinimumErasure.hpp
layout: document
title: "\u533A\u9593\u6700\u5C0F\u306E\u5168\u51FA\u73FE\u3060\u3051\u3092 0 \u306B\
  \u3059\u308B"
---

非負列から区間を選び、その時点の最小値に等しい要素を全て 0 にして指定した列にする。 最短の区間・消す値。残す正の値を指定できる。

## API

`eez::daily::range_minimum_erasure(p,q)`

最小値の計算で 0 は除外しない。各目標は元の値か 0 のみ。範囲外・長さ不一致は `std::nullopt`。

**計算量：** グループ数を $G$ とすると $O(N+G\log(G+1))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RangeMinimumErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,2,1}, q(4);
    assert(range_minimum_erasure(p,q)->size()==3);
}
~~~

## 成立する理由

値 $h>0$ の二位置を同時に消すには、間に元から $h$ 未満の位置も、最終的に $h$ を残す位置も置けない。この境界で分かれる各グループに一手以上が必要。小さい値のグループから順に、その最初と最後を結ぶ区間を選べば、その区間の最小は依然 $h$ でグループ全体を消せる。単調スタックで開いている末尾グループを管理し、手順を値順に並べる。

**関連問題：** [LeetCode 3542](https://leetcode.com/problems/minimum-operations-to-convert-all-elements-to-zero/)（目標が全 0）
