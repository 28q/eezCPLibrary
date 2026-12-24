---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_06.cpp
    title: tests/sequence_transforms/range_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedBitFloorHalving.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedBitFloorHalving.hpp
  bundledCode: "#line 2 \"daily/algorithm/SharedBitFloorHalving.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedBitFloorHalving.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\n// Every step chooses\
    \ b in {0,1} and simultaneously writes floor((x+b)/2).\ninline std::optional<std::vector<int>>\
    \ shared_bit_floor_halving(\n        std::span<const std::uint32_t> p,std::span<const\
    \ std::uint32_t> q){\n    if(p.size()!=q.size())return std::nullopt;\n    for(int\
    \ k=0;k<=32;++k){\n        const std::uint64_t d=std::uint64_t(1)<<k;std::uint64_t\
    \ lo=0,hi=d-1;\n        for(std::size_t i=0;i<p.size();++i){\n            const\
    \ auto y=std::uint64_t(q[i])*d;\n            if(y>std::uint64_t(p[i])+d-1){lo=1;hi=0;break;}\n\
    \            if(y+d-1<p[i]){lo=1;hi=0;break;}\n            if(y>p[i])lo=std::max(lo,y-p[i]);\n\
    \            hi=std::min(hi,y+d-1-p[i]);\n        }\n        if(lo<=hi){\n   \
    \         std::vector<int> ans;for(int t=0;t<k;++t)ans.push_back(int((lo>>t)&1));\n\
    \            return ans;\n        }\n    }\n    return std::nullopt;\n}\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedBitFloorHalving.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedBitFloorHalving.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\n// Every step chooses\
    \ b in {0,1} and simultaneously writes floor((x+b)/2).\ninline std::optional<std::vector<int>>\
    \ shared_bit_floor_halving(\n        std::span<const std::uint32_t> p,std::span<const\
    \ std::uint32_t> q){\n    if(p.size()!=q.size())return std::nullopt;\n    for(int\
    \ k=0;k<=32;++k){\n        const std::uint64_t d=std::uint64_t(1)<<k;std::uint64_t\
    \ lo=0,hi=d-1;\n        for(std::size_t i=0;i<p.size();++i){\n            const\
    \ auto y=std::uint64_t(q[i])*d;\n            if(y>std::uint64_t(p[i])+d-1){lo=1;hi=0;break;}\n\
    \            if(y+d-1<p[i]){lo=1;hi=0;break;}\n            if(y>p[i])lo=std::max(lo,y-p[i]);\n\
    \            hi=std::min(hi,y+d-1-p[i]);\n        }\n        if(lo<=hi){\n   \
    \         std::vector<int> ans;for(int t=0;t<k;++t)ans.push_back(int((lo>>t)&1));\n\
    \            return ans;\n        }\n    }\n    return std::nullopt;\n}\n}  //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SharedBitFloorHalving.hpp
  requiredBy:
  - tests/sequence_transforms/range_06.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedBitFloorHalving.hpp
layout: document
title: "\u5168\u8981\u7D20\u306B\u540C\u3058\u30D3\u30C3\u30C8\u3092\u8DB3\u3057\u3066\
  \u304B\u3089\u534A\u6E1B\u3059\u308B"
---

非負 32 ビット整数列 P の全要素に同じ 0 または 1 を足して切り捨て半減し、指定列 Q にする。 最短の共通ビット操作列。

## API

`eez::daily::shared_bit_floor_halving(p,q)`

各回の加算は数学的整数として行い、32 ビットで折り返さない。不可能なら `std::nullopt`。

**計算量：** $O(NW)$ 時間、出力以外 $O(1)$ 空間、$W=32$。

## 使用例

~~~cpp
#include "daily/algorithm/SharedBitFloorHalving.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> p{1,2,4},q{1,1,2};
    auto a=shared_bit_floor_halving(p,q);
    assert(a && a->size()==1 && a->front()==1);
}
~~~

## 成立する理由

k 手の効果は一つの $0\le B<2^k$ を用いて $x\mapsto\lfloor(x+B)/2^k\rfloor$。最初のビットが B の最下位に対応する。各位置の目標から B の許容区間を作って全交差を取り、最初に空でない k を選ぶ。32 手以降は値が 0 または 1 で、元値に対する一つの閾値でしか分かれない。0 を必ず 0 にする全てのこの閾値は 32 手で既に表現できる。
