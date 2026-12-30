---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_08.cpp
    title: tests/multiset_expansion_08.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_08_samples.cpp
    title: tests/multiset_expansion_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiscardConsecutiveResidues.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiscardConsecutiveResidues.hpp
  bundledCode: "#line 2 \"daily/algorithm/DiscardConsecutiveResidues.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiscardConsecutiveResidues.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::uint64_t minimum_residue_discard_remainder(std::span<const std::uint32_t>\
    \ cards,std::uint32_t m){\n    if(!m)throw std::invalid_argument(\"positive modulus\"\
    );\n    if(cards.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    card count\");\n    std::vector<std::uint32_t>a(cards.begin(),cards.end());if(a.empty())return\
    \ 0;std::sort(a.begin(),a.end());if(a.back()>=m)throw std::out_of_range(\"residue\"\
    );\n    std::vector<std::uint64_t> sums(1);std::uint64_t total=0;for(std::size_t\
    \ i=0;i<a.size();++i){if(i && a[i]-a[i-1]>1)sums.push_back(0);sums.back()+=a[i];total+=a[i];}\n\
    \    auto best=*std::max_element(sums.begin(),sums.end());if(sums.size()>1 &&\
    \ a.front()==0 && a.back()==m-1)best=std::max(best,sums.back()+sums.front());\n\
    \    return total-best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiscardConsecutiveResidues.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DiscardConsecutiveResidues.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::uint64_t minimum_residue_discard_remainder(std::span<const std::uint32_t>\
    \ cards,std::uint32_t m){\n    if(!m)throw std::invalid_argument(\"positive modulus\"\
    );\n    if(cards.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    card count\");\n    std::vector<std::uint32_t>a(cards.begin(),cards.end());if(a.empty())return\
    \ 0;std::sort(a.begin(),a.end());if(a.back()>=m)throw std::out_of_range(\"residue\"\
    );\n    std::vector<std::uint64_t> sums(1);std::uint64_t total=0;for(std::size_t\
    \ i=0;i<a.size();++i){if(i && a[i]-a[i-1]>1)sums.push_back(0);sums.back()+=a[i];total+=a[i];}\n\
    \    auto best=*std::max_element(sums.begin(),sums.end());if(sums.size()>1 &&\
    \ a.front()==0 && a.back()==m-1)best=std::max(best,sums.back()+sums.front());\n\
    \    return total-best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiscardConsecutiveResidues.hpp
  requiredBy:
  - tests/multiset_expansion_08.cpp
  - tests/multiset_expansion_08_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiscardConsecutiveResidues.hpp
layout: document
title: "\u96A3\u63A5\u5270\u4F59\u306E\u524A\u9664\u5217\u3067\u6B8B\u308B\u5024\u306E\
  \u7DCF\u548C\u3092\u6700\u5C0F\u5316"
---

最初は任意の札を捨てる。以後、直前が $x$ なら $x$ または $(x+1)\bmod M$ が描かれた札を一枚捨てられる。 残る札の値の和の最小値を求める。

## API

`minimum_residue_discard_remainder(cards,m)`。正の32ビット法、各札は $[0,M)$、総枚数は32ビット以内。

~~~cpp
#include "daily/algorithm/DiscardConsecutiveResidues.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{0,1,3,5,5}; assert(minimum_residue_discard_remainder(a,6)==3);
}
~~~

## 正当性と計算量

値のない剰余を飛び越せないので、捨てられるのは円環上の一つの連続成分内だけ。一成分は先頭から各値を使い切って一周未満で全て捨てられる。整列して線形の成分重みを集計し、両端が $0,M-1$ のときだけ結合する。

時間 $O(N\log N)$、空間 $O(N)$。
