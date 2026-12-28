---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_63.cpp
    title: tests/sequence_transforms/range2_63.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDualDiscounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDualDiscounts.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedDualDiscounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDualDiscounts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t two_discount_minimum(std::span<const std::uint32_t>\
    \ prices,std::uint32_t k,std::size_t a,std::size_t b){\n    using U=std::uint64_t;constexpr\
    \ U inf=std::numeric_limits<U>::max();U sum=0;\n    for(U x:prices){if(x>=inf-sum)throw\
    \ std::overflow_error(\"sum\");sum+=x;}\n    a=std::min(a,prices.size());b=std::min(b,prices.size());\n\
    \    if(a==std::numeric_limits<std::size_t>::max()||b==std::numeric_limits<std::size_t>::max()||(a+1)>std::vector<U>().max_size()/(b+1))throw\
    \ std::length_error(\"discount states\");\n    const auto stride=b+1;std::vector<U>\
    \ dp((a+1)*stride,inf),next(dp);dp[0]=0;\n    for(U x:prices){\n        U half=(x+1)/2;\n\
    \        std::fill(next.begin(),next.end(),inf);\n        for(std::size_t i=0;i<=a;++i)for(std::size_t\
    \ j=0;j<=b;++j){\n            auto p=i*stride+j;const auto v=dp[p];if(v==inf)continue;\n\
    \            auto relax=[&](auto q,U w){next[q]=std::min(next[q],v+w);};\n   \
    \         relax(p,x);if(i<a)relax(p+stride,half);if(j<b && x>=k)relax(p+1,x-k);\n\
    \            if(i<a && j<b && x>=k){auto best=(x-k+1)/2;if(half>=k)best=std::min(best,half-k);relax(p+stride+1,best);}\n\
    \        }\n        dp.swap(next);\n    }\n    return *std::min_element(dp.begin(),dp.end());\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDualDiscounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDualDiscounts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t two_discount_minimum(std::span<const std::uint32_t>\
    \ prices,std::uint32_t k,std::size_t a,std::size_t b){\n    using U=std::uint64_t;constexpr\
    \ U inf=std::numeric_limits<U>::max();U sum=0;\n    for(U x:prices){if(x>=inf-sum)throw\
    \ std::overflow_error(\"sum\");sum+=x;}\n    a=std::min(a,prices.size());b=std::min(b,prices.size());\n\
    \    if(a==std::numeric_limits<std::size_t>::max()||b==std::numeric_limits<std::size_t>::max()||(a+1)>std::vector<U>().max_size()/(b+1))throw\
    \ std::length_error(\"discount states\");\n    const auto stride=b+1;std::vector<U>\
    \ dp((a+1)*stride,inf),next(dp);dp[0]=0;\n    for(U x:prices){\n        U half=(x+1)/2;\n\
    \        std::fill(next.begin(),next.end(),inf);\n        for(std::size_t i=0;i<=a;++i)for(std::size_t\
    \ j=0;j<=b;++j){\n            auto p=i*stride+j;const auto v=dp[p];if(v==inf)continue;\n\
    \            auto relax=[&](auto q,U w){next[q]=std::min(next[q],v+w);};\n   \
    \         relax(p,x);if(i<a)relax(p+stride,half);if(j<b && x>=k)relax(p+1,x-k);\n\
    \            if(i<a && j<b && x>=k){auto best=(x-k+1)/2;if(half>=k)best=std::min(best,half-k);relax(p+stride+1,best);}\n\
    \        }\n        dp.swap(next);\n    }\n    return *std::min_element(dp.begin(),dp.end());\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedDualDiscounts.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  - tests/sequence_transforms/range2_63.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedDualDiscounts.hpp
layout: document
title: "\u534A\u984D\u3068\u5B9A\u984D\u5F15\u304D\u3092\u54C1\u3054\u3068\u306B\u9806\
  \u5E8F\u3092\u9078\u3093\u3067\u9069\u7528\u3059\u308B"
---

各品には切り上げ半額と、価格が $K$ 以上のときの $K$ 引きをそれぞれ最大 1 回使える。同じ品で両方使うときの順は任意。 全体の使用上限 $A,B$ を守って合計価格を最小にする。

## API

`two_discount_minimum(prices,k,a,b)` は64ビット最小合計。各価格・$K$ は非負32ビット。入力総和は64ビット未満。DPのメモリは上限を品数でクリップして確保する。

~~~cpp
#include "daily/algorithm/OrderedDualDiscounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,8,3,19,3}; assert(two_discount_minimum(a,3,1,1)==23);
}
~~~

## 正当性と計算量

各品に対し何もしない、各一方、両方の最大 4 種の券消費量を検討する。両方なら順序を 2 通り試し、合法で最も安い値を使う。以後に影響するのは残存券数のみなので、使用数対ごとの最小費用が十分。

時間 $O(N(A+1)(B+1))$、空間 $O((A+1)(B+1))$。券が 0 枚でも入力を読む。
