---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_09.cpp
    title: tests/multiset_expansion_09.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_09_samples.cpp
    title: tests/multiset_expansion_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AnchorDistanceAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnchorDistanceAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/AnchorDistanceAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AnchorDistanceAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct AnchorAllocations{std::uint64_t count=0;std::vector<std::pair<std::int64_t,std::int64_t>>\
    \ intervals;};\ninline AnchorAllocations anchor_distance_allocation(std::span<const\
    \ std::int64_t> points,std::span<const std::int64_t> limits){\n    using W=std::int64_t;constexpr\
    \ W bound=1000000000000000000LL;std::size_t n=points.size();if(!n||limits.size()!=n)throw\
    \ std::invalid_argument(\"nonempty equal lengths\");\n    std::vector<W> ls(limits.begin(),limits.end());for(auto\
    \ x:ls)if(x<0||x>bound)throw std::out_of_range(\"distance limit\");std::sort(ls.begin(),ls.end());\n\
    \    std::vector<std::tuple<W,std::size_t,bool>> event;for(auto x:points){if(x<\
    \ -bound||x>bound)throw std::out_of_range(\"point\");\n        for(std::size_t\
    \ j=0;j<n;++j){event.emplace_back(x-ls[j],j,true);event.emplace_back(x+ls[j]+1,j,false);}}\n\
    \    std::sort(event.begin(),event.end());std::vector<std::size_t> inside(n);std::size_t\
    \ bad=n;AnchorAllocations out;\n    for(std::size_t i=0;i<event.size();){auto\
    \ x=std::get<0>(event[i]);while(i<event.size()&&std::get<0>(event[i])==x){auto\
    \ [pos,j,add]=event[i++];(void)pos;\n            if(add){if(inside[j]++==j)--bad;}else{if(--inside[j]==j)++bad;}}\n\
    \        if(!bad && i<event.size()){auto end=std::get<0>(event[i])-1;out.count+=std::uint64_t(end-x+1);if(!out.intervals.empty()&&out.intervals.back().second+1==x)out.intervals.back().second=end;else\
    \ out.intervals.emplace_back(x,end);}}\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnchorDistanceAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AnchorDistanceAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct AnchorAllocations{std::uint64_t count=0;std::vector<std::pair<std::int64_t,std::int64_t>>\
    \ intervals;};\ninline AnchorAllocations anchor_distance_allocation(std::span<const\
    \ std::int64_t> points,std::span<const std::int64_t> limits){\n    using W=std::int64_t;constexpr\
    \ W bound=1000000000000000000LL;std::size_t n=points.size();if(!n||limits.size()!=n)throw\
    \ std::invalid_argument(\"nonempty equal lengths\");\n    std::vector<W> ls(limits.begin(),limits.end());for(auto\
    \ x:ls)if(x<0||x>bound)throw std::out_of_range(\"distance limit\");std::sort(ls.begin(),ls.end());\n\
    \    std::vector<std::tuple<W,std::size_t,bool>> event;for(auto x:points){if(x<\
    \ -bound||x>bound)throw std::out_of_range(\"point\");\n        for(std::size_t\
    \ j=0;j<n;++j){event.emplace_back(x-ls[j],j,true);event.emplace_back(x+ls[j]+1,j,false);}}\n\
    \    std::sort(event.begin(),event.end());std::vector<std::size_t> inside(n);std::size_t\
    \ bad=n;AnchorAllocations out;\n    for(std::size_t i=0;i<event.size();){auto\
    \ x=std::get<0>(event[i]);while(i<event.size()&&std::get<0>(event[i])==x){auto\
    \ [pos,j,add]=event[i++];(void)pos;\n            if(add){if(inside[j]++==j)--bad;}else{if(--inside[j]==j)++bad;}}\n\
    \        if(!bad && i<event.size()){auto end=std::get<0>(event[i])-1;out.count+=std::uint64_t(end-x+1);if(!out.intervals.empty()&&out.intervals.back().second+1==x)out.intervals.back().second=end;else\
    \ out.intervals.emplace_back(x,end);}}\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AnchorDistanceAllocation.hpp
  requiredBy:
  - tests/multiset_expansion_09.cpp
  - tests/multiset_expansion_09_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AnchorDistanceAllocation.hpp
layout: document
title: "\u8DDD\u96E2\u4E0A\u9650\u5217\u3068\u306E\u5168\u70B9\u30DE\u30C3\u30C1\u30F3\
  \u30B0\u3092\u53EF\u80FD\u306B\u3059\u308B\u6574\u6570\u5EA7\u6A19\u306E\u96C6\u5408"
---

数直線上の品の座標と、各品に一つずつ配る距離上限の袋がある。拠点を整数 $x$ とし、品と距離枠の対応は自由に決める。 全ての品が割当枠に収まる拠点の個数と、連続する拠点の閉区間を返す。

## API

`anchor_distance_allocation(points,limits)` は `count,intervals` を返す。非空かつ同じ長さで、座標の絶対値と非負の距離上限はいずれも $10^{18}$ 以下。

~~~cpp
#include "daily/algorithm/AnchorDistanceAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t> p{0,4},l{1,3}; auto r=anchor_distance_allocation(p,l); assert(r.count==2 && r.intervals.front().first==1);
}
~~~

## 正当性と計算量

上限を昇順に並べる。$j$ 番目の上限内にある品が少なくとも $j+1$ 個あれば、小さい上限から貪欲に未使用品を一つずつ割り当てられる。これは必要条件でもある。品 $p$ が上限 $l_j$ を満たす拠点は閉区間 $[p-l_j,p+l_j]$。これらの端点を掃引し、各枠での品数と違反枠の総数を更新する。

時間 $O(N^2\log N)$、空間 $O(N^2)$。
