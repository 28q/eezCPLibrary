---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_16.cpp
    title: tests/multiset_expansion_16.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_16_samples.cpp
    title: tests/multiset_expansion_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumIncrementProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumIncrementProduct.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaximumIncrementProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumIncrementProduct.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct IncrementProductResult{std::uint32_t product=1;std::vector<std::uint64_t>\
    \ values;};\ninline IncrementProductResult maximum_increment_product(std::span<const\
    \ std::uint32_t>a,std::uint32_t k){\n    if(a.empty()){if(k)throw std::invalid_argument(\"\
    no value to increase\");return {};}\n    std::vector<std::size_t> ids(a.size());std::iota(ids.begin(),ids.end(),std::size_t(0));std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return a[i]!=a[j]?a[i]<a[j]:i<j;});\n    using U=std::uint64_t;U level=a[ids.front()],left=k;std::size_t\
    \ count=1;\n    while(count<a.size()){auto delta=U(a[ids[count]])-level;if(delta>left/count)break;left-=delta*count;level+=delta;++count;}\n\
    \    level+=left/count;auto extra=left%count;IncrementProductResult out{1,{a.begin(),a.end()}};for(std::size_t\
    \ j=0;j<count;++j)out.values[ids[j]]=level+(j<extra);\n    constexpr U p=1000000007;for(auto\
    \ x:out.values)out.product=std::uint32_t(out.product*(x%p)%p);return out;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumIncrementProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumIncrementProduct.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct IncrementProductResult{std::uint32_t product=1;std::vector<std::uint64_t>\
    \ values;};\ninline IncrementProductResult maximum_increment_product(std::span<const\
    \ std::uint32_t>a,std::uint32_t k){\n    if(a.empty()){if(k)throw std::invalid_argument(\"\
    no value to increase\");return {};}\n    std::vector<std::size_t> ids(a.size());std::iota(ids.begin(),ids.end(),std::size_t(0));std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return a[i]!=a[j]?a[i]<a[j]:i<j;});\n    using U=std::uint64_t;U level=a[ids.front()],left=k;std::size_t\
    \ count=1;\n    while(count<a.size()){auto delta=U(a[ids[count]])-level;if(delta>left/count)break;left-=delta*count;level+=delta;++count;}\n\
    \    level+=left/count;auto extra=left%count;IncrementProductResult out{1,{a.begin(),a.end()}};for(std::size_t\
    \ j=0;j<count;++j)out.values[ids[j]]=level+(j<extra);\n    constexpr U p=1000000007;for(auto\
    \ x:out.values)out.product=std::uint32_t(out.product*(x%p)%p);return out;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaximumIncrementProduct.hpp
  requiredBy:
  - tests/multiset_expansion_16_samples.cpp
  - tests/multiset_expansion_16.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumIncrementProduct.hpp
layout: document
title: "\u4E00\u56DE\u306B\u4E00\u54C1\u3092\u4E00\u3060\u3051\u5897\u3084\u3057\u3001\
  \u7A4D\u3092\u6700\u5927\u306B\u3059\u308B\u5897\u52A0\u5F8C\u306E\u914D\u7F6E\u3092\
  \u6C42\u3081\u308B"
---

非負整数の列がある。指定回数 $K$ だけ、一つの要素を選び1増やす。増加回数を各品に自由に割り当てる。 積を最大化する最終列と、その積の法1,000,000,007での値を返す。

## API

`maximum_increment_product(a,k)`。入力・手数は非負32ビット、結果列の各値は64ビット。空列は0手のときのみ可能（空積は1）。

~~~cpp
#include "daily/algorithm/MaximumIncrementProduct.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{0,4}; auto z=maximum_increment_product(a,5); assert(z.product==20);
}
~~~

## 正当性と計算量

現在値 $x\le y$ に対し、1を小さい側へ足した積 $(x+1)y$ は $x(y+1)$ 以上。他の要素は非負なので、この交換を繰り返して最小群から埋める配分が最適になる。整列した値の次の高さまでの全増分を一括で計算し、最後の端数だけ一部を1高くする。

時間 $O(N\log N)$、空間 $O(N)$。
