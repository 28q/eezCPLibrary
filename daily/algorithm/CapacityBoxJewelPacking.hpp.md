---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_13.cpp
    title: tests/multiset_expansion_13.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_13_samples.cpp
    title: tests/multiset_expansion_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityBoxJewelPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CapacityBoxJewelPacking.hpp
  bundledCode: "#line 2 \"daily/algorithm/CapacityBoxJewelPacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityBoxJewelPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct CapacityBoxPacking{std::uint64_t value=0;std::vector<std::optional<std::size_t>>\
    \ item_at_box;};\ninline CapacityBoxPacking capacity_box_jewel_packing(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> items,std::span<const std::uint32_t>\
    \ capacity){\n    if(items.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"item count\");\n    std::vector<std::size_t> ix(items.size()),bx(capacity.size());std::iota(ix.begin(),ix.end(),std::size_t(0));std::iota(bx.begin(),bx.end(),std::size_t(0));\n\
    \    std::sort(ix.begin(),ix.end(),[&](auto i,auto j){return items[i].first<items[j].first;});std::sort(bx.begin(),bx.end(),[&](auto\
    \ i,auto j){return capacity[i]<capacity[j];});\n    std::priority_queue<std::pair<std::uint32_t,std::size_t>>\
    \ q;std::size_t k=0;CapacityBoxPacking out;out.item_at_box.resize(bx.size());\n\
    \    for(auto b:bx){while(k<ix.size()&&items[ix[k]].first<=capacity[b]){auto j=ix[k++];q.emplace(items[j].second,j);}if(!q.empty()){auto\
    \ [v,j]=q.top();q.pop();out.item_at_box[b]=j;out.value+=v;}}return out;\n}\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CapacityBoxJewelPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityBoxJewelPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct CapacityBoxPacking{std::uint64_t value=0;std::vector<std::optional<std::size_t>>\
    \ item_at_box;};\ninline CapacityBoxPacking capacity_box_jewel_packing(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> items,std::span<const std::uint32_t>\
    \ capacity){\n    if(items.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"item count\");\n    std::vector<std::size_t> ix(items.size()),bx(capacity.size());std::iota(ix.begin(),ix.end(),std::size_t(0));std::iota(bx.begin(),bx.end(),std::size_t(0));\n\
    \    std::sort(ix.begin(),ix.end(),[&](auto i,auto j){return items[i].first<items[j].first;});std::sort(bx.begin(),bx.end(),[&](auto\
    \ i,auto j){return capacity[i]<capacity[j];});\n    std::priority_queue<std::pair<std::uint32_t,std::size_t>>\
    \ q;std::size_t k=0;CapacityBoxPacking out;out.item_at_box.resize(bx.size());\n\
    \    for(auto b:bx){while(k<ix.size()&&items[ix[k]].first<=capacity[b]){auto j=ix[k++];q.emplace(items[j].second,j);}if(!q.empty()){auto\
    \ [v,j]=q.top();q.pop();out.item_at_box[b]=j;out.value+=v;}}return out;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CapacityBoxJewelPacking.hpp
  requiredBy:
  - tests/multiset_expansion_13.cpp
  - tests/multiset_expansion_13_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CapacityBoxJewelPacking.hpp
layout: document
title: "\u5BB9\u91CF\u306E\u7570\u306A\u308B\u7BB1\u306B\u4E92\u3044\u306B\u5225\u306E\
  \u54C1\u3092\u4E00\u3064\u305A\u3064\u5165\u308C\u3066\u4FA1\u5024\u306E\u5408\u8A08\
  \u3092\u6700\u5927\u306B\u3059\u308B"
---

品には重さと価値があり、各品は高々一度使える。異なる容量の各箱に容量以下の重さの品を高々一つ入れる。 価値の最大合計と各箱の品番号を求める。

## API

`capacity_box_jewel_packing(items,capacity)`。品は32ビット非負の `{weight,value}`、32ビット件数以下。結果 `value,item_at_box` の空箱は `nullopt`。

~~~cpp
#include "daily/algorithm/CapacityBoxJewelPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {2,9},{1,4},{3,8} }; std::vector<std::uint32_t> b{3,1}; assert(capacity_box_jewel_packing(a,b).value==13);
}
~~~

## 正当性と計算量

容量の小さい箱から扱い、その箱に入る未使用品の最大価値を選ぶ。最適解でその品が後ろの箱にあるなら現在の品と取り替えられ、後ろの箱はより大きいので適合性を保つ。選ばれていない場合もこの箱の品に代えると得点は下がらない。

品数 $N$・箱数 $B$ に対して時間 $O((N+B)\log(N+B+2))$、空間 $O(N+B)$。
