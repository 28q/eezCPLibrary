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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneRangeOffsetFrequency.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneRangeOffsetFrequency.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneRangeOffsetFrequency.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneRangeOffsetFrequency.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <span>\n\nnamespace eez::daily {\nstruct RangeOffsetFrequency{std::size_t\
    \ frequency,left,right;std::int64_t offset;};\n// Add one signed constant on one\
    \ half-open interval, or skip it.\ninline RangeOffsetFrequency one_range_offset_frequency(std::span<const\
    \ int> p,int target){\n    struct State{std::size_t gain=0,targets=0,left=0;};\n\
    \    std::map<int,State> state;std::size_t total=0,best=0;RangeOffsetFrequency\
    \ ans{};\n    for(std::size_t i=0;i<p.size();++i){\n        if(p[i]==target){++total;continue;}\n\
    \        auto& s=state[p[i]];const auto lost=total-s.targets;\n        if(s.gain<=lost){s.gain=1;s.left=i;}else{s.gain=s.gain-lost+1;}s.targets=total;\n\
    \        if(s.gain>best){best=s.gain;ans.left=s.left;ans.right=i+1;ans.offset=std::int64_t(target)-p[i];}\n\
    \    }\n    ans.frequency=total+best;return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneRangeOffsetFrequency.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneRangeOffsetFrequency.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <span>\n\nnamespace eez::daily {\nstruct RangeOffsetFrequency{std::size_t\
    \ frequency,left,right;std::int64_t offset;};\n// Add one signed constant on one\
    \ half-open interval, or skip it.\ninline RangeOffsetFrequency one_range_offset_frequency(std::span<const\
    \ int> p,int target){\n    struct State{std::size_t gain=0,targets=0,left=0;};\n\
    \    std::map<int,State> state;std::size_t total=0,best=0;RangeOffsetFrequency\
    \ ans{};\n    for(std::size_t i=0;i<p.size();++i){\n        if(p[i]==target){++total;continue;}\n\
    \        auto& s=state[p[i]];const auto lost=total-s.targets;\n        if(s.gain<=lost){s.gain=1;s.left=i;}else{s.gain=s.gain-lost+1;}s.targets=total;\n\
    \        if(s.gain>best){best=s.gain;ans.left=s.left;ans.right=i+1;ans.offset=std::int64_t(target)-p[i];}\n\
    \    }\n    ans.frequency=total+best;return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneRangeOffsetFrequency.hpp
  requiredBy:
  - tests/sequence_transforms/range_07.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneRangeOffsetFrequency.hpp
layout: document
title: "\u4E00\u533A\u9593\u306B\u540C\u3058\u5024\u3092\u52A0\u3048\u3066\u76EE\u6A19\
  \u5024\u306E\u51FA\u73FE\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数列 P の高々一つの連続区間に任意整数を加え、指定値 T の個数を最大にする。 最大個数、半開区間と加算量。

## API

`eez::daily::one_range_offset_frequency(p,target)`

空区間は無操作。入力は int、加算量は差が入る int64_t。

**計算量：** 相異値数 $U$ として $O(N\log(U+2))$ 時間、$O(U)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneRangeOffsetFrequency.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,1,2,2};
    auto a=one_range_offset_frequency(p,1);
    assert(a.frequency==3 && a.offset==-1);
}
~~~

## 成立する理由

利得が正ならある値 x を T に移す手であり、区間での利得は x の個数から元々 T の個数を引いた値。各 x の出現時だけ Kadane の状態を更新し、前回の出現との間にいくつ T が入ったかを累積カウンタ一つで差し引く。
