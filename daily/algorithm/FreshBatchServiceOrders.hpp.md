---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_12.cpp
    title: tests/multiset_expansion_12.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_12_samples.cpp
    title: tests/multiset_expansion_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FreshBatchServiceOrders.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FreshBatchServiceOrders.hpp
  bundledCode: "#line 2 \"daily/algorithm/FreshBatchServiceOrders.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FreshBatchServiceOrders.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct FreshBatchOrder{std::size_t happy=0;std::vector<std::size_t>\
    \ order;};\ninline FreshBatchOrder fresh_batch_service_orders(std::span<const\
    \ std::uint32_t> sizes,std::uint32_t b,std::size_t state_limit=2000000){\n   \
    \ if(!b||b>64||!state_limit)throw std::invalid_argument(\"box size or state limit\"\
    );\n    if(sizes.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    group count\");\n    std::vector<std::vector<std::size_t>> ids(b);for(std::size_t\
    \ i=0;i<sizes.size();++i){if(!sizes[i])throw std::invalid_argument(\"positive\
    \ group\");ids[sizes[i]%b].push_back(i);}\n    std::vector<std::size_t> stride(b);std::size_t\
    \ states=1;for(std::size_t r=1;r<b;++r){auto radix=ids[r].size()+1;if(!radix||states>state_limit/radix)throw\
    \ std::length_error(\"count-state limit\");stride[r]=states;states*=radix;}\n\
    \    std::vector<std::uint32_t> dp(states);std::vector<std::uint8_t> from(states);for(std::size_t\
    \ s=0;s<states;++s){std::uint64_t sum=0;for(std::size_t r=1;r<b;++r)sum+=(s/stride[r]%(ids[r].size()+1))*r;\n\
    \        for(std::size_t r=1;r<b;++r)if(s/stride[r]%(ids[r].size()+1)<ids[r].size()){auto\
    \ next=s+stride[r];auto v=dp[s]+(sum%b==0);if(!from[next]||v>dp[next]){dp[next]=v;from[next]=std::uint8_t(r);}}}\n\
    \    FreshBatchOrder out{ids[0].size()+dp.back(),ids[0]};std::vector<std::size_t>\
    \ rev;for(std::size_t s=states-1;s;){auto r=from[s];rev.push_back(ids[r].back());ids[r].pop_back();s-=stride[r];}out.order.insert(out.order.end(),rev.rbegin(),rev.rend());return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FreshBatchServiceOrders.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FreshBatchServiceOrders.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct FreshBatchOrder{std::size_t happy=0;std::vector<std::size_t>\
    \ order;};\ninline FreshBatchOrder fresh_batch_service_orders(std::span<const\
    \ std::uint32_t> sizes,std::uint32_t b,std::size_t state_limit=2000000){\n   \
    \ if(!b||b>64||!state_limit)throw std::invalid_argument(\"box size or state limit\"\
    );\n    if(sizes.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    group count\");\n    std::vector<std::vector<std::size_t>> ids(b);for(std::size_t\
    \ i=0;i<sizes.size();++i){if(!sizes[i])throw std::invalid_argument(\"positive\
    \ group\");ids[sizes[i]%b].push_back(i);}\n    std::vector<std::size_t> stride(b);std::size_t\
    \ states=1;for(std::size_t r=1;r<b;++r){auto radix=ids[r].size()+1;if(!radix||states>state_limit/radix)throw\
    \ std::length_error(\"count-state limit\");stride[r]=states;states*=radix;}\n\
    \    std::vector<std::uint32_t> dp(states);std::vector<std::uint8_t> from(states);for(std::size_t\
    \ s=0;s<states;++s){std::uint64_t sum=0;for(std::size_t r=1;r<b;++r)sum+=(s/stride[r]%(ids[r].size()+1))*r;\n\
    \        for(std::size_t r=1;r<b;++r)if(s/stride[r]%(ids[r].size()+1)<ids[r].size()){auto\
    \ next=s+stride[r];auto v=dp[s]+(sum%b==0);if(!from[next]||v>dp[next]){dp[next]=v;from[next]=std::uint8_t(r);}}}\n\
    \    FreshBatchOrder out{ids[0].size()+dp.back(),ids[0]};std::vector<std::size_t>\
    \ rev;for(std::size_t s=states-1;s;){auto r=from[s];rev.push_back(ids[r].back());ids[r].pop_back();s-=stride[r];}out.order.insert(out.order.end(),rev.rbegin(),rev.rend());return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FreshBatchServiceOrders.hpp
  requiredBy:
  - tests/multiset_expansion_12.cpp
  - tests/multiset_expansion_12_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FreshBatchServiceOrders.hpp
layout: document
title: "\u5404\u30D6\u30ED\u30C3\u30AF\u3092\u4E26\u3079\u66FF\u3048\u3066\u7D2F\u7A4D\
  \u548C\u304C B \u306E\u500D\u6570\u3068\u306A\u308B\u5883\u754C\u6570\u3092\u6700\
  \u5927\u5316"
---

一箱には $B$ 個の菓子が入り、空になると次の箱を開ける。グループの客を連続して接客し、グループ順だけを自由に決める。 グループ開始時に箱の残りがない回数の最大値と、その順番を求める。

## API

`fresh_batch_service_orders(sizes,b,state_limit=2000000)`。組人数は正32ビット、箱サイズは1..64。余り別件数の混合基数状態数が上限超なら `length_error`。返値は `happy,order`。

~~~cpp
#include "daily/algorithm/FreshBatchServiceOrders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,2,3,4,5,6}; auto p=fresh_batch_service_orders(a,3); assert(p.happy==4 && p.order.size()==6);
}
~~~

## 正当性と計算量

人数が $B$ の倍数のグループは先頭で全て満足させてよい（後から移しても以後の箱位置は変わらない）。他は人数の余りのみで次の箱位置が決まる。余りごとの使用数を状態にし、使った総人数の剰余が0なら次に置く一組で1点得る。全状態を使用数の増える順に緩和し、最後の追加を逆に辿る。

余り $r$ の件数を $c_r$、$S=\prod_{r=1}^{B-1}(c_r+1)$ として時間 $O(N+BS)$、空間 $O(N+B+S)$。
