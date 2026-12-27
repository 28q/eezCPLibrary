---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_14.cpp
    title: tests/multiset_expansion_14.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_14_samples.cpp
    title: tests/multiset_expansion_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PancakeParallelEating.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PancakeParallelEating.hpp
  bundledCode: "#line 2 \"daily/algorithm/PancakeParallelEating.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PancakeParallelEating.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct PancakeFinishTime{std::uint64_t\
    \ minutes,splits;std::uint32_t eating;};\ninline PancakeFinishTime pancake_parallel_eating(std::span<const\
    \ std::uint32_t> piles){\n    if(piles.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"pile count\");\n    std::uint32_t v=0;for(auto x:piles){if(x>1000000)throw\
    \ std::length_error(\"pile size\");v=std::max(v,x);}\n    std::vector<std::uint32_t>\
    \ larger(v+2);for(auto x:piles)++larger[x];\n    for(auto j=v;j;--j)larger[j-1]+=larger[j];\n\
    \    PancakeFinishTime out{v,0,v};for(std::uint32_t m=1;m<v;++m){std::uint64_t\
    \ s=0;for(auto k=m;k<v;k+=m)s+=larger[k+1];\n        if(s+m<out.minutes)out={s+m,s,m};}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PancakeParallelEating.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PancakeParallelEating.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct PancakeFinishTime{std::uint64_t\
    \ minutes,splits;std::uint32_t eating;};\ninline PancakeFinishTime pancake_parallel_eating(std::span<const\
    \ std::uint32_t> piles){\n    if(piles.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"pile count\");\n    std::uint32_t v=0;for(auto x:piles){if(x>1000000)throw\
    \ std::length_error(\"pile size\");v=std::max(v,x);}\n    std::vector<std::uint32_t>\
    \ larger(v+2);for(auto x:piles)++larger[x];\n    for(auto j=v;j;--j)larger[j-1]+=larger[j];\n\
    \    PancakeFinishTime out{v,0,v};for(std::uint32_t m=1;m<v;++m){std::uint64_t\
    \ s=0;for(auto k=m;k<v;k+=m)s+=larger[k+1];\n        if(s+m<out.minutes)out={s+m,s,m};}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PancakeParallelEating.hpp
  requiredBy:
  - tests/multiset_expansion_14_samples.cpp
  - tests/multiset_expansion_14.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PancakeParallelEating.hpp
layout: document
title: "\u5168\u76BF\u306E\u4E00\u6589\u6D88\u8CBB\u3068\u4E00\u76BF\u3060\u3051\u306E\
  \u5206\u5272\u3092\u4F7F\u3063\u3066\u5168\u3066\u3092\u6700\u77ED\u6642\u9593\u3067\
  \u98DF\u3079\u308B"
---

一分ごとに、全員が自分の皿から一枚ずつ食べるか、誰も食べず一つの皿を二皿へ分けるかを選ぶ。新しい人の皿を使える。 空になる最短時間と、その一例で使う分割回数・消費回数を返す。

## API

`pancake_parallel_eating(piles)`。一皿100万枚以下、皿数32ビット以下、空皿も可。`minutes,splits,eating` を返す。

~~~cpp
#include "daily/algorithm/PancakeParallelEating.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{9}; auto v=pancake_parallel_eating(a); assert(v.minutes==5 && v.eating==3);
}
~~~

## 正当性と計算量

消費回数を $m$ と決める。初期の皿 $x$ に由来する最終の皿が $t$ 枚なら、各消費分でその系統から食べられる量は高々 $t$。よって $t\ge\lceil x/m\rceil$、必要な分割回数は $\lfloor(x-1)/m\rfloor$。最初にその通り分割すれば達成する。各候補 $m$ で $m,2m,\ldots$ より大きい皿の数を足すと全分割数が得られる。

最大枚数 $V$ として時間 $O(N+V\log(V+2))$、空間 $O(V)$。
