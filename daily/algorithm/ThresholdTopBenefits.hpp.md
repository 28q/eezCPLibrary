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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdTopBenefits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdTopBenefits.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThresholdTopBenefits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdTopBenefits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <queue>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint64_t>\
    \ threshold_top_benefits(std::span<const std::pair<std::int32_t,std::int32_t>>\
    \ items,std::size_t k){\n    using U=std::uint64_t;if(items.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"number of items\");std::vector<std::size_t> ids(items.size());\n\
    \    std::iota(ids.begin(),ids.end(),std::size_t(0));std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return items[i].first<items[j].first;});\n    std::vector<U> ans(items.size());std::priority_queue<std::int32_t,std::vector<std::int32_t>,std::greater<>>\
    \ top;U total=0;\n    for(std::size_t l=0;l<ids.size();){std::size_t r=l;while(r<ids.size()&&items[ids[l]].first==items[ids[r]].first)ans[ids[r++]]=total;\n\
    \        for(auto i=l;i<r;++i){auto x=items[ids[i]].second;if(x<=0)continue;top.push(x);total+=U(x);if(top.size()>k){total-=U(top.top());top.pop();}}l=r;}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdTopBenefits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdTopBenefits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <queue>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint64_t>\
    \ threshold_top_benefits(std::span<const std::pair<std::int32_t,std::int32_t>>\
    \ items,std::size_t k){\n    using U=std::uint64_t;if(items.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"number of items\");std::vector<std::size_t> ids(items.size());\n\
    \    std::iota(ids.begin(),ids.end(),std::size_t(0));std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return items[i].first<items[j].first;});\n    std::vector<U> ans(items.size());std::priority_queue<std::int32_t,std::vector<std::int32_t>,std::greater<>>\
    \ top;U total=0;\n    for(std::size_t l=0;l<ids.size();){std::size_t r=l;while(r<ids.size()&&items[ids[l]].first==items[ids[r]].first)ans[ids[r++]]=total;\n\
    \        for(auto i=l;i<r;++i){auto x=items[ids[i]].second;if(x<=0)continue;top.push(x);total+=U(x);if(top.size()>k){total-=U(top.top());top.pop();}}l=r;}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThresholdTopBenefits.hpp
  requiredBy:
  - tests/multiset_expansion_09.cpp
  - tests/multiset_expansion_09_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThresholdTopBenefits.hpp
layout: document
title: "\u5404\u8981\u7D20\u3088\u308A\u6761\u4EF6\u5024\u304C\u5C0F\u3055\u3044\u5019\
  \u88DC\u304B\u3089\u9AD8\u3005 K \u500B\u306E\u6700\u5927\u5229\u5F97\u548C"
---

各品には条件値 $a_i$ と利得 $b_i$ がある。品 $i$ の候補は $a_j<a_i$ となる品に限る。 各品ごとに候補から高々 $K$ 個を選んで得られる最大利得総和を元順で返す。

## API

`threshold_top_benefits(items,k)` は各品の（条件値,利得）の列に対し64ビット和を返す。両方符号付き32ビット、品数は32ビット以内。負の利得は選ばなくてよい。

~~~cpp
#include "daily/algorithm/ThresholdTopBenefits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> a{ {1,4},{1,6},{3,2} }; assert((threshold_top_benefits(a,1)==std::vector<std::uint64_t>{0,0,6}));
}
~~~

## 正当性と計算量

条件値の昇順に同値ブロックをまとめる。従前に登録した正の利得のうち上位 $K$ 個を最小ヒープと総和で保つ。ブロック内の全回答を記録してから当該ブロックを一括登録するため、不等号が厳密に保たれる。

時間 $O(N\log N)$、空間 $O(N)$。
