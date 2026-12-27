---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_03_samples.cpp
    title: tests/multiset_expansion_03_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SignedProductSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedProductSelection.hpp
  bundledCode: "#line 2 \"daily/algorithm/SignedProductSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedProductSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t> max_product_indices(std::span<const\
    \ std::int32_t> a,std::size_t k){\n    if(k>a.size())throw std::invalid_argument(\"\
    selection size\");\n    std::vector<std::size_t> ids(a.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    auto mag=[&](auto id)->std::uint64_t{auto x=std::int64_t(a[id]);return x<0?-x:x;};\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return mag(i)>mag(j);});\n\
    \    bool neg=false;std::optional<std::size_t> out[2],in[2],zero;\n    for(std::size_t\
    \ i=0;i<ids.size();++i){\n        const auto x=a[ids[i]];if(i<k){neg^=(x<0);out[x<0]=i;}\n\
    \        else if(!x)zero=i;else if(!in[x<0])in[x<0]=i;\n    }\n    if(k && a[ids[k-1]]!=0\
    \ && neg){\n        std::optional<std::pair<std::size_t,std::size_t>> best;\n\
    \        for(int s=0;s<2;++s)if(out[s] && in[1-s]){\n            auto i=*out[s],j=*in[1-s];\n\
    \            if(!best || mag(ids[j])*mag(ids[best->first])>mag(ids[best->second])*mag(ids[i]))best=std::pair{i,j};\n\
    \        }\n        if(best)std::swap(ids[best->first],ids[best->second]);\n \
    \       else if(zero)std::swap(ids[k-1],ids[*zero]);\n        else std::reverse(ids.begin(),ids.end());\n\
    \    }\n    ids.resize(k);return ids;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedProductSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SignedProductSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t> max_product_indices(std::span<const\
    \ std::int32_t> a,std::size_t k){\n    if(k>a.size())throw std::invalid_argument(\"\
    selection size\");\n    std::vector<std::size_t> ids(a.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    auto mag=[&](auto id)->std::uint64_t{auto x=std::int64_t(a[id]);return x<0?-x:x;};\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return mag(i)>mag(j);});\n\
    \    bool neg=false;std::optional<std::size_t> out[2],in[2],zero;\n    for(std::size_t\
    \ i=0;i<ids.size();++i){\n        const auto x=a[ids[i]];if(i<k){neg^=(x<0);out[x<0]=i;}\n\
    \        else if(!x)zero=i;else if(!in[x<0])in[x<0]=i;\n    }\n    if(k && a[ids[k-1]]!=0\
    \ && neg){\n        std::optional<std::pair<std::size_t,std::size_t>> best;\n\
    \        for(int s=0;s<2;++s)if(out[s] && in[1-s]){\n            auto i=*out[s],j=*in[1-s];\n\
    \            if(!best || mag(ids[j])*mag(ids[best->first])>mag(ids[best->second])*mag(ids[i]))best=std::pair{i,j};\n\
    \        }\n        if(best)std::swap(ids[best->first],ids[best->second]);\n \
    \       else if(zero)std::swap(ids[k-1],ids[*zero]);\n        else std::reverse(ids.begin(),ids.end());\n\
    \    }\n    ids.resize(k);return ids;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SignedProductSelection.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  - tests/multiset_expansion_03_samples.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SignedProductSelection.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D\u6574\u6570\u304B\u3089\u6307\u5B9A\u500B\u6570\u3092\
  \u9078\u3073\u7A4D\u3092\u6700\u5927\u306B\u3059\u308B"
---

符号付き整数が入った袋と $K$ が与えられる。添字の重複なくちょうど $K$ 個を選ぶ。 通常の整数として積を最大にする添字を、巨大な積を実際に作らず求める。

## API

`max_product_indices(a,k)` は元添字。入力は符号付き32ビット、$0\le K\le N$。剰余が必要なら選んだ後で計算できる。

~~~cpp
#include "daily/algorithm/SignedProductSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{-10,-9,8,3};
    auto v=max_product_indices(a,3); assert(1LL*a[v[0]]*a[v[1]]*a[v[2]]==720);
}
~~~

## 正当性と計算量

絶対値上位 $K$ 個の積が非負なら最適。負なら符号を変える交換のうち絶対値の損失比が最小の 1 交換を選ぶ。正積の任意の解との差分には異符号同士の交換が奇数個あり、どの交換も絶対値を増やさないので、最良の 1 交換で十分。比は32ビットの絶対値 2 個の交差積で比較できる。正積にできず未選択の 0 があれば 0、なければ全積候補が負なので絶対値の小さい方から取る。

時間 $O(N\log N)$、空間 $O(N)$。
