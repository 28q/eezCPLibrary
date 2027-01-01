---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_42.cpp
    title: tests/sequence_transport/batch2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_42.cpp
    title: tests/sequence_transport/official2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp
  bundledCode: "#line 2 \"daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct GuaranteedPrecedencePromotionQuotas\
    \ {\n    struct Result{std::vector<int> earliest,latest,certain,impossible;};\n\
    \    static Result analyze(int n,const std::vector<std::pair<int,int>>& rules){\n\
    \        using transport_detail::check;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);\n        for(auto[u,v]:rules){check(u>=0&&u<n&&v>=0&&v<n&&u!=v);g[u].push_back(v);}\n\
    \        Result r{std::vector<int>(n,1),std::vector<int>(n,n),std::vector<int>(std::size_t(n)+1),std::vector<int>(std::size_t(n)+1)};\n\
    \        std::vector<int> seen(n,-1);\n        for(int s=0;s<n;++s){std::vector<int>\
    \ q{s};seen[s]=s;\n            for(std::size_t j=0;j<q.size();++j)for(int v:g[q[j]]){check(v!=s);if(seen[v]!=s){seen[v]=s;++r.earliest[v];--r.latest[s];q.push_back(v);}}}\n\
    \        for(int v=0;v<n;++v){++r.certain[r.latest[v]];++r.impossible[r.earliest[v]];}\n\
    \        int possible=0;for(std::size_t k=0;k<=std::size_t(n);++k){if(k)r.certain[k]+=r.certain[k-1];possible+=r.impossible[k];r.impossible[k]=n-possible;}\n\
    \        return r;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct GuaranteedPrecedencePromotionQuotas {\n    struct Result{std::vector<int>\
    \ earliest,latest,certain,impossible;};\n    static Result analyze(int n,const\
    \ std::vector<std::pair<int,int>>& rules){\n        using transport_detail::check;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);\n        for(auto[u,v]:rules){check(u>=0&&u<n&&v>=0&&v<n&&u!=v);g[u].push_back(v);}\n\
    \        Result r{std::vector<int>(n,1),std::vector<int>(n,n),std::vector<int>(std::size_t(n)+1),std::vector<int>(std::size_t(n)+1)};\n\
    \        std::vector<int> seen(n,-1);\n        for(int s=0;s<n;++s){std::vector<int>\
    \ q{s};seen[s]=s;\n            for(std::size_t j=0;j<q.size();++j)for(int v:g[q[j]]){check(v!=s);if(seen[v]!=s){seen[v]=s;++r.earliest[v];--r.latest[s];q.push_back(v);}}}\n\
    \        for(int v=0;v<n;++v){++r.certain[r.latest[v]];++r.impossible[r.earliest[v]];}\n\
    \        int possible=0;for(std::size_t k=0;k<=std::size_t(n);++k){if(k)r.certain[k]+=r.certain[k-1];possible+=r.impossible[k];r.impossible[k]=n-possible;}\n\
    \        return r;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp
  requiredBy:
  - tests/sequence_transport/batch2_42.cpp
  - tests/sequence_transport/official2_42.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp
layout: document
title: "\u534A\u9806\u5E8F\u5236\u7D04\u4E0B\u306E\u5404\u8981\u7D20\u306E\u53EF\u80FD\
  \u9806\u4F4D\u533A\u9593\u3068\u9806\u4F4D\u95BE\u5024\u306E\u78BA\u5B9A\u6570"
---

## 問題

矛盾のない優先関係が与えられる。全員の最善・最悪順位と、各選抜枠で確定する人数・入れない人数を求める。

## API

`analyze(n,precedence)`。辺 `(u,v)` は $u$ が先。`earliest[v],latest[v]` は 1 始まり順位、`certain[k],impossible[k]` は上位 $k$ 人の場合の集計。閉路は例外。

## 計算量

時間 $O(N(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

ある人より先にすべき全員を先頭に置いてから本人を置けば最善順位、後にすべき全員を末尾に置けば最悪順位に達する。到達関係を始点ごとに探索して上下界を得て、順位別頻度の累積和で各定員の人数をまとめる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=GuaranteedPrecedencePromotionQuotas::analyze(3,{{0,1},{0,2}});
    assert(a.certain[1]==1 && a.impossible[1]==2);
}
~~~
{% endraw %}
