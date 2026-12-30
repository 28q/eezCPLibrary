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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ClippedLightsOutLine.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClippedLightsOutLine.hpp
  bundledCode: "#line 2 \"daily/algorithm/ClippedLightsOutLine.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ClippedLightsOutLine.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ClippedLightsOutAnswer { std::int64_t cost; std::vector<std::size_t>\
    \ centers; };\n// Press c toggles bit c and each in-bounds neighbor. -1 denotes\
    \ a broken switch.\ninline std::optional<ClippedLightsOutAnswer> clipped_lights_out_line(\n\
    \        std::span<const int> p, std::span<const int> q, std::span<const int>\
    \ price) {\n    const auto n=p.size();\n    if (n!=q.size() || n!=price.size())\
    \ return std::nullopt;\n    if (n>std::size_t(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"sequence too long\");\n    for (std::size_t i=0;i<n;++i)\n\
    \        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)||price[i]<-1) return std::nullopt;\n\
    \    if (!n) return ClippedLightsOutAnswer{0,{}};\n    std::optional<ClippedLightsOutAnswer>\
    \ best;\n    for (int first:{0,1}) {\n        int prev=0,cur=first;\n        ClippedLightsOutAnswer\
    \ ans{0,{}};\n        bool legal=true;\n        for (std::size_t i=0;i<n;++i)\
    \ {\n            if (cur) {\n                if (price[i]<0) {legal=false;break;}\n\
    \                ans.cost+=price[i]; ans.centers.push_back(i);\n            }\n\
    \            const int next=p[i]^q[i]^prev^cur;\n            prev=cur;cur=next;\n\
    \        }\n        if (legal && !cur && (!best || ans.cost<best->cost)) best=ans;\n\
    \    }\n    return best;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClippedLightsOutLine.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ClippedLightsOutLine.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ClippedLightsOutAnswer { std::int64_t cost; std::vector<std::size_t>\
    \ centers; };\n// Press c toggles bit c and each in-bounds neighbor. -1 denotes\
    \ a broken switch.\ninline std::optional<ClippedLightsOutAnswer> clipped_lights_out_line(\n\
    \        std::span<const int> p, std::span<const int> q, std::span<const int>\
    \ price) {\n    const auto n=p.size();\n    if (n!=q.size() || n!=price.size())\
    \ return std::nullopt;\n    if (n>std::size_t(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"sequence too long\");\n    for (std::size_t i=0;i<n;++i)\n\
    \        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)||price[i]<-1) return std::nullopt;\n\
    \    if (!n) return ClippedLightsOutAnswer{0,{}};\n    std::optional<ClippedLightsOutAnswer>\
    \ best;\n    for (int first:{0,1}) {\n        int prev=0,cur=first;\n        ClippedLightsOutAnswer\
    \ ans{0,{}};\n        bool legal=true;\n        for (std::size_t i=0;i<n;++i)\
    \ {\n            if (cur) {\n                if (price[i]<0) {legal=false;break;}\n\
    \                ans.cost+=price[i]; ans.centers.push_back(i);\n            }\n\
    \            const int next=p[i]^q[i]^prev^cur;\n            prev=cur;cur=next;\n\
    \        }\n        if (legal && !cur && (!best || ans.cost<best->cost)) best=ans;\n\
    \    }\n    return best;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ClippedLightsOutLine.hpp
  requiredBy:
  - tests/sequence_transforms/range_01.cpp
  timestamp: '2026-12-25 01:47:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ClippedLightsOutLine.hpp
layout: document
title: "\u4E2D\u5FC3\u3068\u4E21\u96A3\u306E\u30D3\u30C3\u30C8\u53CD\u8EE2\u306B\u3088\
  \u308B\u6700\u5C0F\u8CBB\u7528\u5909\u63DB\uFF08\u7981\u6B62\u6DFB\u5B57\u3042\u308A\
  \uFF09"
---

直線状の二値列 $P,Q$ が与えられる。許可された添字 $i$ を選び、$i$ と存在する両隣のビットを一斉に反転する。添字別の操作費用が与えられたとき、$P$ を $Q$ にする最小費用を求める。

## API

`eez::daily::clipped_lights_out_line(p,q,price)`

price[i] は非負の費用。−1 は使用不可であり、−2 以下は不正。端のスイッチの効果は列外に回り込まない。非二値・長さ違い・不正価格・到達不能は `std::nullopt`。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ClippedLightsOutLine.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0}, q{1,1,1}, price{1,7,1};
    auto a=clipped_lights_out_line(p,q,price);
    assert(a && a->cost==7 && a->centers.size()==1);
}
~~~

## 成立する理由

先頭スイッチを押すかだけ仮定する。左から順に位置 $i$ を目標へ合わせるには、次に $i+1$ を押すかが一意に決まる。終端の外側のスイッチを押さずに済む候補だけ残す。費用が非負なので一つのスイッチを二度押す必要はない。故障位置を除いた二候補の安い方が最適。
