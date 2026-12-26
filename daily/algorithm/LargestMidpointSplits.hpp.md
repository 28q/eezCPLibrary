---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_04.cpp
    title: tests/multiset_expansion_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LargestMidpointSplits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestMidpointSplits.hpp
  bundledCode: "#line 2 \"daily/algorithm/LargestMidpointSplits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestMidpointSplits.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <map>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,std::uint64_t>>\
    \ kth_largest_midpoint_split(std::span<const std::uint64_t> lengths,std::uint64_t\
    \ k){\n    using U=std::uint64_t;if(!k)throw std::invalid_argument(\"one-based\
    \ rank\");\n    std::map<U,U,std::greater<>> groups;\n    auto add=[&](U len,U\
    \ n){if(!len)return;auto& c=groups[len];c+=std::min(n,k-std::min(k,c));};\n  \
    \  for(auto x:lengths)add(x,1);\n    while(!groups.empty()){\n        auto [x,c]=*groups.begin();groups.erase(groups.begin());const\
    \ U a=x/2,b=(x-1)/2;\n        if(k<=c)return std::pair{a,b};\n        k-=c;add(a,c);add(b,c);\n\
    \    }return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestMidpointSplits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LargestMidpointSplits.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <map>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,std::uint64_t>>\
    \ kth_largest_midpoint_split(std::span<const std::uint64_t> lengths,std::uint64_t\
    \ k){\n    using U=std::uint64_t;if(!k)throw std::invalid_argument(\"one-based\
    \ rank\");\n    std::map<U,U,std::greater<>> groups;\n    auto add=[&](U len,U\
    \ n){if(!len)return;auto& c=groups[len];c+=std::min(n,k-std::min(k,c));};\n  \
    \  for(auto x:lengths)add(x,1);\n    while(!groups.empty()){\n        auto [x,c]=*groups.begin();groups.erase(groups.begin());const\
    \ U a=x/2,b=(x-1)/2;\n        if(k<=c)return std::pair{a,b};\n        k-=c;add(a,c);add(b,c);\n\
    \    }return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LargestMidpointSplits.hpp
  requiredBy:
  - tests/multiset_expansion_04.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LargestMidpointSplits.hpp
layout: document
title: "\u6700\u5927\u306E\u7A7A\u533A\u9593\u304B\u3089\u4E2D\u592E\u3092\u4F7F\u3046\
  \u7B2C K \u56DE\u306E\u5DE6\u53F3\u9577\u3092\u6C42\u3081\u308B"
---

独立な空区間の長さが複数与えられる。各回、現在最長の区間から中央 1 箇所を消費して左右 2 区間に分ける。 第 $K$ 回に残る長い側と短い側の長さを求める。

## API

`kth_largest_midpoint_split(lengths,k)` は `(長い側,短い側)` または `nullopt`。$K$ は1始まり。長さ 0 は無視する。

~~~cpp
#include "daily/algorithm/LargestMidpointSplits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{6}; auto p=kth_largest_midpoint_split(a,2); assert(p && p->first==1 && p->second==1);
}
~~~

## 正当性と計算量

同じ長さ $x$ の区間は選択順によらず $\lfloor x/2\rfloor$ と $\lfloor(x-1)/2\rfloor$ を生み、共に元より短い。従って最大長の全区間をバケット一つとして処理する。残り順位を超えた個数は区別不要。

異なる処理長の総数を $D$、初期区間数を $N$ として時間 $O((N+D)\log(D+N+2))$、空間 $O(N+D)$。$K$ 回分の個別出力は作らない。
