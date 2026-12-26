---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_02.cpp
    title: tests/multiset_expansion_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReviewCitationIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReviewCitationIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReviewCitationIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReviewCitationIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::uint32_t maximum_review_h_index(std::span<const\
    \ std::uint32_t> citations,std::uint32_t k,std::uint32_t l){\n    if(citations.size()>=UINT32_MAX)throw\
    \ std::length_error(\"too many papers\");\n    std::vector<std::uint32_t> c(citations.begin(),citations.end());std::sort(c.begin(),c.end(),std::greater<>{});\n\
    \    std::uint32_t lo=0,hi=static_cast<std::uint32_t>(c.size());\n    const auto\
    \ quota=std::uint64_t(k)*l;\n    while(lo<hi){\n        auto h=lo+(hi-lo+1)/2;std::uint64_t\
    \ total=0;bool ok=true;\n        for(std::uint32_t i=0;i<h;++i)if(c[i]<h){auto\
    \ d=h-c[i];total+=d;if(d>k||total>quota){ok=false;break;}}\n        if(ok)lo=h;else\
    \ hi=h-1;\n    }return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReviewCitationIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReviewCitationIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::uint32_t maximum_review_h_index(std::span<const\
    \ std::uint32_t> citations,std::uint32_t k,std::uint32_t l){\n    if(citations.size()>=UINT32_MAX)throw\
    \ std::length_error(\"too many papers\");\n    std::vector<std::uint32_t> c(citations.begin(),citations.end());std::sort(c.begin(),c.end(),std::greater<>{});\n\
    \    std::uint32_t lo=0,hi=static_cast<std::uint32_t>(c.size());\n    const auto\
    \ quota=std::uint64_t(k)*l;\n    while(lo<hi){\n        auto h=lo+(hi-lo+1)/2;std::uint64_t\
    \ total=0;bool ok=true;\n        for(std::uint32_t i=0;i<h;++i)if(c[i]<h){auto\
    \ d=h-c[i];total+=d;if(d>k||total>quota){ok=false;break;}}\n        if(ok)lo=h;else\
    \ hi=h-1;\n    }return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReviewCitationIndex.hpp
  requiredBy:
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReviewCitationIndex.hpp
layout: document
title: "\u4E00\u3064\u306E\u30EC\u30D3\u30E5\u30FC\u304C\u540C\u3058\u8AD6\u6587\u3092\
  \u4E8C\u5EA6\u5F15\u7528\u3057\u306A\u3044\u6761\u4EF6\u3067 H \u6307\u6570\u3092\
  \u4E0A\u3052\u308B"
---

論文の現在引用数と、追加レビュー $K$ 本が与えられる。各レビューは相異なる論文を高々 $L$ 本選び、それぞれを一度引用する。 実現できる最大の H 指数を求める。

## API

`maximum_review_h_index(citations,k,l)` は最大の $h$（少なくとも $h$ 本が $h$ 引用以上）を返す。入力は非負32ビット、論文数は $2^{32}-1$ 未満。

~~~cpp
#include "daily/algorithm/ReviewCitationIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> c{1,2,2,0};
    assert(maximum_review_h_index(c,2,2)==3);
}
~~~

## 正当性と計算量

目標 $h$ には上位 $h$ 本を使えば不足が最も少ない。各論文の不足数が $K$ 以下、かつ不足総数が $KL$ 以下であることが必要。十分性は不足引用を論文ごとに連続して $K$ 本のレビューへ巡回配分すればよい。1 論文の長さは $K$ 以下なので同じレビューと重複せず、全レビューの本数差は最大 1 で上限を満たす。

論文数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
