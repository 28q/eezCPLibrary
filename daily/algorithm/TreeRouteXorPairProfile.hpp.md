---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_33.cpp
    title: tests/sequence_transport/batch2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_33.cpp
    title: tests/sequence_transport/official2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreeRouteXorPairProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeRouteXorPairProfile.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreeRouteXorPairProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeRouteXorPairProfile.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TreeRouteXorPairProfile.hpp\"\
    \n#include <array>\n\nnamespace eez::daily {\nstruct TreeRouteXorPairProfile {\n\
    \    using U=std::uint64_t;struct Result{std::array<U,64> one_pairs{};\n     \
    \   std::uint32_t sum_mod(std::uint32_t mod)const{transport_detail::check(mod>0);U\
    \ a=0;\n            for(int i=64;i-->0;)a=(2*a+one_pairs[i]%mod)%mod;\n      \
    \      return static_cast<std::uint32_t>(a);}};\n    static Result profile(std::span<const\
    \ int> p,std::span<const U> weight){\n        transport_detail::Tree t(p);transport_detail::check(p.size()==weight.size());Result\
    \ a;std::vector<U> val(t.n);\n        for(int v:t.order){if(p[v]>=0)val[v]=val[p[v]]^weight[v];for(int\
    \ i=0;i<64;++i)a.one_pairs[i]+=(val[v]>>i)&1;}\n        for(auto& c:a.one_pairs)c*=U(t.n)-c;\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeRouteXorPairProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreeRouteXorPairProfile.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n\nnamespace eez::daily\
    \ {\nstruct TreeRouteXorPairProfile {\n    using U=std::uint64_t;struct Result{std::array<U,64>\
    \ one_pairs{};\n        std::uint32_t sum_mod(std::uint32_t mod)const{transport_detail::check(mod>0);U\
    \ a=0;\n            for(int i=64;i-->0;)a=(2*a+one_pairs[i]%mod)%mod;\n      \
    \      return static_cast<std::uint32_t>(a);}};\n    static Result profile(std::span<const\
    \ int> p,std::span<const U> weight){\n        transport_detail::Tree t(p);transport_detail::check(p.size()==weight.size());Result\
    \ a;std::vector<U> val(t.n);\n        for(int v:t.order){if(p[v]>=0)val[v]=val[p[v]]^weight[v];for(int\
    \ i=0;i<64;++i)a.one_pairs[i]+=(val[v]>>i)&1;}\n        for(auto& c:a.one_pairs)c*=U(t.n)-c;\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreeRouteXorPairProfile.hpp
  requiredBy:
  - tests/sequence_transport/batch2_33.cpp
  - tests/sequence_transport/official2_33.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreeRouteXorPairProfile.hpp
layout: document
title: "\u6728\u306E\u8DEF\u7DDA\u30E9\u30D9\u30EB\u306E\u6392\u4ED6\u7684\u8AD6\u7406\
  \u548C\u3092\u5168\u99C5\u5BFE\u3067\u96C6\u8A08"
---

## 問題

各辺に非負整数ラベルがある木が与えられる。全ての順序なし駅対の経路ラベル XOR について、各ビットが立つ対数と XOR 値の総和の剰余を求める。

## API

`profile(parent, label)` に根で `-1` の親と、各非根駅から親への辺ラベル（64 ビット）を渡す。`Result.one_pairs[bit]` は該当対数、`Result.sum_mod(m)` は正の 32 ビット法での総和。根のラベルは無視する。

## 計算量

幅を $B=64$ として時間 $O(NB)$、空間 $O(N+B)$。

## なぜ正しいか

根から $v$ までのラベル XOR を $x_v$ とすると、二駅間の XOR は $x_u\mathbin{\mathrm{xor}}x_v$。根から共通の部分が二回現れて消えるためである。ビットごとに一の駅を $c$ 個とすれば、そのビットが立つ順序なし対は $c(N-c)$ 個である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeRouteXorPairProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0};std::vector<std::uint64_t> w{0,1,3};
    auto a=TreeRouteXorPairProfile::profile(p,w);assert(a.one_pairs[0]==2 && a.sum_mod(100)==6);
}
~~~
{% endraw %}
