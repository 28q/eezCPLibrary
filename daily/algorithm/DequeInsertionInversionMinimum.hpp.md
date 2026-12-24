---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_08.cpp
    title: tests/sequence_transforms/range_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DequeInsertionInversionMinimum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DequeInsertionInversionMinimum.hpp
  bundledCode: "#line 2 \"daily/algorithm/DequeInsertionInversionMinimum.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/DequeInsertionInversionMinimum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct InversionDequePlan{std::uint64_t inversions;std::vector<std::size_t>\
    \ original_indices;};\n// Read numbers in fixed order, inserting each at either\
    \ end. Equal keys are not inversions.\ninline InversionDequePlan deque_insertion_inversion_minimum(std::span<const\
    \ int> p){\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()/2))throw\
    \ std::length_error(\"deque length\");\n    std::vector<int> keys(p.begin(),p.end());std::sort(keys.begin(),keys.end());keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \    std::vector<int> bit(keys.size()+1);std::deque<std::size_t> ids;std::uint64_t\
    \ ans=0;\n    auto sum=[&](int x){int s=0;for(;x>0;x-=x&-x)s+=bit[x];return s;};\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        const int k=int(std::lower_bound(keys.begin(),keys.end(),p[i])-keys.begin())+1;\n\
    \        const int less=sum(k-1),greater=int(i)-sum(k);\n        if(less<greater){ans+=less;ids.push_front(i);}else{ans+=greater;ids.push_back(i);}\n\
    \        for(int j=k;j<int(bit.size());j+=j&-j)++bit[j];\n    }return {ans,{ids.begin(),ids.end()}};\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DequeInsertionInversionMinimum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DequeInsertionInversionMinimum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct InversionDequePlan{std::uint64_t inversions;std::vector<std::size_t>\
    \ original_indices;};\n// Read numbers in fixed order, inserting each at either\
    \ end. Equal keys are not inversions.\ninline InversionDequePlan deque_insertion_inversion_minimum(std::span<const\
    \ int> p){\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()/2))throw\
    \ std::length_error(\"deque length\");\n    std::vector<int> keys(p.begin(),p.end());std::sort(keys.begin(),keys.end());keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \    std::vector<int> bit(keys.size()+1);std::deque<std::size_t> ids;std::uint64_t\
    \ ans=0;\n    auto sum=[&](int x){int s=0;for(;x>0;x-=x&-x)s+=bit[x];return s;};\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        const int k=int(std::lower_bound(keys.begin(),keys.end(),p[i])-keys.begin())+1;\n\
    \        const int less=sum(k-1),greater=int(i)-sum(k);\n        if(less<greater){ans+=less;ids.push_front(i);}else{ans+=greater;ids.push_back(i);}\n\
    \        for(int j=k;j<int(bit.size());j+=j&-j)++bit[j];\n    }return {ans,{ids.begin(),ids.end()}};\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DequeInsertionInversionMinimum.hpp
  requiredBy:
  - tests/sequence_transforms/range_08.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DequeInsertionInversionMinimum.hpp
layout: document
title: "\u9806\u756A\u306B\u8AAD\u3093\u3060\u6570\u3092\u524D\u5F8C\u306B\u7F6E\u3044\
  \u3066\u8EE2\u5012\u6570\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

P を左から順に読み、空のデックの先頭または末尾に一個ずつ挿入する。最終転倒数の最小を求める。 最小転倒数と、デックの完成順を表す元添字列。

## API

`eez::daily::deque_insertion_inversion_minimum(p)`

同値同士は転倒に数えない。N≤INT_MAX/2。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DequeInsertionInversionMinimum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,2};
    auto a=deque_insertion_inversion_minimum(p);
    assert(a.inversions==1 && a.original_indices.size()==3);
}
~~~

## 成立する理由

次の値 x を先頭に置いたときに増える転倒は、既出値のうち x 未満の個数。末尾なら x より大きい値の個数。どちらの選択でも将来から見た既出多重集合は変わらないので小さい方を選ぶ。二つの個数は圧縮座標 Fenwick 木で求める。
