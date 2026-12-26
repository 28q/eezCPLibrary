---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_05.cpp
    title: tests/multiset_expansion_05.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_05_samples.cpp
    title: tests/multiset_expansion_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TopPairSumReceipts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TopPairSumReceipts.hpp
  bundledCode: "#line 2 \"daily/algorithm/TopPairSumReceipts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TopPairSumReceipts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> top_pair_sum_total(std::span<const\
    \ std::uint32_t> left,std::span<const std::uint32_t> right,std::uint64_t k){\n\
    \    using U=std::uint64_t;constexpr U limit=std::numeric_limits<U>::max(),maxn=std::numeric_limits<std::uint32_t>::max();\n\
    \    if(left.size()>maxn || right.size()>maxn)throw std::length_error(\"pair bag\"\
    );\n    if(k>U(left.size())*right.size())return std::nullopt;\n    if(!k)return\
    \ 0;\n    std::vector<std::uint32_t> b(right.begin(),right.end());std::sort(b.begin(),b.end());\n\
    \    auto first=[&](U x,U t){return std::size_t(std::lower_bound(b.begin(),b.end(),t>x?t-x:0)-b.begin());};\n\
    \    auto at_least=[&](U t){U cnt=0;for(auto x:left){cnt+=b.size()-first(x,t);if(cnt>=k)return\
    \ true;}return false;};\n    U lo=0,hi=U(*std::max_element(left.begin(),left.end()))+b.back();\n\
    \    while(lo<hi){U t=lo+(hi-lo+1)/2;if(at_least(t))lo=t;else hi=t-1;}\n    std::vector<U>\
    \ sums(b.size()+1);for(std::size_t i=0;i<b.size();++i)sums[i+1]=sums[i]+b[i];\n\
    \    U used=0,total=0;auto add=[&](U amount){if(amount>limit-total)throw std::overflow_error(\"\
    pair total\");total+=amount;};\n    for(U x:left){auto p=first(x,lo+1);U count=b.size()-p;used+=count;add(count*x);add(sums.back()-sums[p]);}\n\
    \    if(k>used && lo>(limit-total)/(k-used))throw std::overflow_error(\"pair total\"\
    );\n    return total+(k-used)*lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TopPairSumReceipts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TopPairSumReceipts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> top_pair_sum_total(std::span<const\
    \ std::uint32_t> left,std::span<const std::uint32_t> right,std::uint64_t k){\n\
    \    using U=std::uint64_t;constexpr U limit=std::numeric_limits<U>::max(),maxn=std::numeric_limits<std::uint32_t>::max();\n\
    \    if(left.size()>maxn || right.size()>maxn)throw std::length_error(\"pair bag\"\
    );\n    if(k>U(left.size())*right.size())return std::nullopt;\n    if(!k)return\
    \ 0;\n    std::vector<std::uint32_t> b(right.begin(),right.end());std::sort(b.begin(),b.end());\n\
    \    auto first=[&](U x,U t){return std::size_t(std::lower_bound(b.begin(),b.end(),t>x?t-x:0)-b.begin());};\n\
    \    auto at_least=[&](U t){U cnt=0;for(auto x:left){cnt+=b.size()-first(x,t);if(cnt>=k)return\
    \ true;}return false;};\n    U lo=0,hi=U(*std::max_element(left.begin(),left.end()))+b.back();\n\
    \    while(lo<hi){U t=lo+(hi-lo+1)/2;if(at_least(t))lo=t;else hi=t-1;}\n    std::vector<U>\
    \ sums(b.size()+1);for(std::size_t i=0;i<b.size();++i)sums[i+1]=sums[i]+b[i];\n\
    \    U used=0,total=0;auto add=[&](U amount){if(amount>limit-total)throw std::overflow_error(\"\
    pair total\");total+=amount;};\n    for(U x:left){auto p=first(x,lo+1);U count=b.size()-p;used+=count;add(count*x);add(sums.back()-sums[p]);}\n\
    \    if(k>used && lo>(limit-total)/(k-used))throw std::overflow_error(\"pair total\"\
    );\n    return total+(k-used)*lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TopPairSumReceipts.hpp
  requiredBy:
  - tests/multiset_expansion_05.cpp
  - tests/multiset_expansion_05_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TopPairSumReceipts.hpp
layout: document
title: "\u7570\u306A\u308B\u5DE6\u53F3\u306E\u7D44\u304B\u3089\u4E0A\u4F4D K \u4EF6\
  \u306E\u548C\u306E\u7DCF\u984D\u3092\u6C42\u3081\u308B"
---

二つの非負整数袋から添字対を選ぶ。組 $(i,j)$ の金額は $a_i+b_j$。同じ値の組でも添字が異なれば別に使える。 ちょうど $K$ 種類の添字対の金額合計を最大化する。

## API

`top_pair_sum_total(a,b,k)` は64ビットの最適合計。左右それぞれ32ビット値・長さ $2^{32}-1$ 以下で、組数不足は `nullopt`、最適額が64ビットを超えれば `overflow_error`。同じ袋を両方に渡すと順序付き・同一添字可。

~~~cpp
#include "daily/algorithm/TopPairSumReceipts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,1}; assert(top_pair_sum_total(a,a,3)==14);
}
~~~

## 正当性と計算量

しきい値 $v$ 以上の組の数は、各 $a_i$ について $b_j\ge v-a_i$ の個数を数えればよい。二分探索で $K$ 番目の金額を求め、それより大きい全組の合計を右袋の累積和から計算する。残る件数にしきい値を掛けて同額の組を必要数だけ足す。

左 $N$・右 $M$ 個、取り得る和の上限 $W$ に対し時間 $O(M\log M+N\log(M+2)\log(W+2))$、空間 $O(M)$。
