---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WidelySpacedSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WidelySpacedSelection.hpp
  bundledCode: "#line 2 \"daily/algorithm/WidelySpacedSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WidelySpacedSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<std::uint32_t,std::vector<std::size_t>>\
    \ widely_spaced_selection(std::span<const std::int32_t> coords,std::size_t k){\n\
    \    if(k<2||k>coords.size())throw std::invalid_argument(\"selection size\");\n\
    \    std::vector<std::size_t> ids(coords.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return coords[i]<coords[j];});\n\
    \    auto fill=[&](std::uint64_t d,std::vector<std::size_t>* path){\n        std::int64_t\
    \ last=coords[ids[0]];std::size_t used=1;if(path)path->push_back(ids[0]);\n  \
    \      for(std::size_t i=1;i<ids.size() && used<k;++i)if(std::uint64_t(std::int64_t(coords[ids[i]])-last)>=d){\n\
    \            last=coords[ids[i]];++used;if(path)path->push_back(ids[i]);}\n  \
    \      return used==k;\n    };\n    std::uint64_t lo=0,hi=std::int64_t(coords[ids.back()])-coords[ids.front()];\n\
    \    while(lo<hi){auto mid=(lo+hi+1)/2;if(fill(mid,nullptr))lo=mid;else hi=mid-1;}\n\
    \    std::vector<std::size_t> out;fill(lo,&out);return {std::uint32_t(lo),std::move(out)};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WidelySpacedSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WidelySpacedSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<std::uint32_t,std::vector<std::size_t>>\
    \ widely_spaced_selection(std::span<const std::int32_t> coords,std::size_t k){\n\
    \    if(k<2||k>coords.size())throw std::invalid_argument(\"selection size\");\n\
    \    std::vector<std::size_t> ids(coords.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return coords[i]<coords[j];});\n\
    \    auto fill=[&](std::uint64_t d,std::vector<std::size_t>* path){\n        std::int64_t\
    \ last=coords[ids[0]];std::size_t used=1;if(path)path->push_back(ids[0]);\n  \
    \      for(std::size_t i=1;i<ids.size() && used<k;++i)if(std::uint64_t(std::int64_t(coords[ids[i]])-last)>=d){\n\
    \            last=coords[ids[i]];++used;if(path)path->push_back(ids[i]);}\n  \
    \      return used==k;\n    };\n    std::uint64_t lo=0,hi=std::int64_t(coords[ids.back()])-coords[ids.front()];\n\
    \    while(lo<hi){auto mid=(lo+hi+1)/2;if(fill(mid,nullptr))lo=mid;else hi=mid-1;}\n\
    \    std::vector<std::size_t> out;fill(lo,&out);return {std::uint32_t(lo),std::move(out)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WidelySpacedSelection.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WidelySpacedSelection.hpp
layout: document
title: "\u5019\u88DC\u5EA7\u6A19\u304B\u3089\u4E92\u3044\u306B\u96E2\u308C\u305F\u3082\
  \u306E\u3092\u9078\u3076"
---

整数直線上の候補座標から添字の異なる $K$ 点を選ぶ。 任意の二点間の最小距離が最大となる選択と、その距離を求める。

## API

`widely_spaced_selection(coords,k)` は `(distance,indices)`。$2\le K\le N$。座標は符号付き32ビット、重複可、距離は符号なし32ビット。

~~~cpp
#include "daily/algorithm/WidelySpacedSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{1,2,3,4,7}; auto [d,p]=widely_spaced_selection(a,3); assert(d==3 && p.size()==3);
}
~~~

## 正当性と計算量

距離 $d$ を固定する。各点を可能な限り左に置くと、どの合法配置の対応する点より右へ行かない（帰納法）。よって左詰めの貪欲で $K$ 点置けるかが分かる。$d$ に関する単調性で最大値を二分探索する。

座標幅 $W$ として時間 $O(N\log N+N\log(W+2))$、空間 $O(N)$。
