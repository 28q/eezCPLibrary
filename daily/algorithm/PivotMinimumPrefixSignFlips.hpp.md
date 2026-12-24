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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PivotMinimumPrefixSignFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PivotMinimumPrefixSignFlips.hpp
  bundledCode: "#line 2 \"daily/algorithm/PivotMinimumPrefixSignFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PivotMinimumPrefixSignFlips.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Flip signs at selected points\
    \ so prefix length k has minimum sum among prefix lengths 0..n.\ninline std::optional<std::vector<std::size_t>>\
    \ pivot_minimum_prefix_sign_flips(std::span<const int> p,std::size_t k){\n   \
    \ if(k>p.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"prefix length\");\n    using Pair=std::pair<std::int64_t,std::size_t>;\n\
    \    std::priority_queue<Pair> heap;std::int64_t s=0;std::vector<std::size_t>\
    \ out;\n    for(auto j=k;j>0;){--j;s+=p[j];if(p[j]>0)heap.emplace(p[j],j);\n \
    \       if(s>0){const auto [v,i]=heap.top();heap.pop();s-=2*v;out.push_back(i);}}\n\
    \    heap={};s=0;\n    for(auto j=k;j<p.size();++j){s+=p[j];if(p[j]<0)heap.emplace(-std::int64_t(p[j]),j);\n\
    \        if(s<0){const auto [v,i]=heap.top();heap.pop();s+=2*v;out.push_back(i);}}\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PivotMinimumPrefixSignFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PivotMinimumPrefixSignFlips.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Flip signs at selected points\
    \ so prefix length k has minimum sum among prefix lengths 0..n.\ninline std::optional<std::vector<std::size_t>>\
    \ pivot_minimum_prefix_sign_flips(std::span<const int> p,std::size_t k){\n   \
    \ if(k>p.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"prefix length\");\n    using Pair=std::pair<std::int64_t,std::size_t>;\n\
    \    std::priority_queue<Pair> heap;std::int64_t s=0;std::vector<std::size_t>\
    \ out;\n    for(auto j=k;j>0;){--j;s+=p[j];if(p[j]>0)heap.emplace(p[j],j);\n \
    \       if(s>0){const auto [v,i]=heap.top();heap.pop();s-=2*v;out.push_back(i);}}\n\
    \    heap={};s=0;\n    for(auto j=k;j<p.size();++j){s+=p[j];if(p[j]<0)heap.emplace(-std::int64_t(p[j]),j);\n\
    \        if(s<0){const auto [v,i]=heap.top();heap.pop();s+=2*v;out.push_back(i);}}\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PivotMinimumPrefixSignFlips.hpp
  requiredBy:
  - tests/sequence_transforms/range_08.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PivotMinimumPrefixSignFlips.hpp
layout: document
title: "\u7B26\u53F7\u53CD\u8EE2\u3067\u6307\u5B9A\u63A5\u982D\u8F9E\u3092\u5168\u63A5\
  \u982D\u8F9E\u548C\u306E\u6700\u5C0F\u306B\u3059\u308B"
---

列中の任意の点の符号を変え、長さ K の接頭辞の和を空接頭辞を含む全接頭辞和の最小にする。 最少回の符号反転位置。

## API

`eez::daily::pivot_minimum_prefix_sign_flips(p,k)`

K は接頭辞の長さで 0≤K≤N。同率最小で可。CF1779C の空接頭辞を比較しない版には先頭値を除いて対応する。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PivotMinimumPrefixSignFlips.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,3,-4};
    auto a=pivot_minimum_prefix_sign_flips(p,2);
    assert(a && a->size()==2);
}
~~~

## 成立する理由

K の左側は右から累積した和が正にならないこと、右側は左から累積した和が負にならないことが必要十分。各側を順に見て条件が破れた時だけ、すでに見た中で改善幅が最大の項を反転する。どの解もその時までに一個は反転する必要があり、最大幅への交換は以降を不利にしない。
