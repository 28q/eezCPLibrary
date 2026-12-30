---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeSieve.hpp
    title: "\u7D20\u6570\u7BE9\u30FB\u6700\u5C0F\u7D20\u56E0\u6570"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_41.cpp
    title: tests/sequence_transport/batch2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_41.cpp
    title: tests/sequence_transport/official2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CommonDivisorTreeTrip.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonDivisorTreeTrip.hpp
  bundledCode: "#line 2 \"daily/algorithm/CommonDivisorTreeTrip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonDivisorTreeTrip.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/math/PrimeSieve.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PrimeSieve.hpp.html\n\n#include\
    \ <cassert>\n#include <cstddef>\n#line 8 \"daily/math/PrimeSieve.hpp\"\n#include\
    \ <utility>\n#line 10 \"daily/math/PrimeSieve.hpp\"\n\nnamespace eez::daily {\n\
    \nclass PrimeSieve {\n    std::vector<std::uint32_t> least_, primes_;\n\npublic:\n\
    \    explicit PrimeSieve(std::uint32_t n) {\n        if (n >= least_.max_size())\
    \ throw std::length_error(\"prime sieve too large\");\n        least_.resize(std::size_t(n)\
    \ + 1);\n        if (n >= 1) least_[1] = 1;\n        for (std::uint64_t i = 2;\
    \ i <= n; ++i) {\n            const auto x = static_cast<std::uint32_t>(i);\n\
    \            if (!least_[x]) {\n                least_[x] = x;\n             \
    \   primes_.push_back(x);\n            }\n            for (auto p : primes_) {\n\
    \                const std::uint64_t y = i * p;\n                if (y > n) break;\n\
    \                least_[y] = p;\n                if (p == least_[x]) break;\n\
    \            }\n        }\n    }\n\n    std::uint32_t limit() const { return static_cast<std::uint32_t>(least_.size()\
    \ - 1); }\n    const std::vector<std::uint32_t>& primes() const { return primes_;\
    \ }\n    std::uint32_t least_factor(std::uint32_t x) const {\n        assert(x\
    \ <= limit());\n        return least_[x];\n    }\n    bool is_prime(std::uint32_t\
    \ x) const { return x >= 2 && least_factor(x) == x; }\n\n    std::vector<std::pair<std::uint32_t,\
    \ int>> factorize(std::uint32_t x) const {\n        assert(1 <= x && x <= limit());\n\
    \        std::vector<std::pair<std::uint32_t, int>> result;\n        while (x\
    \ > 1) {\n            const auto p = least_[x];\n            if (result.empty()\
    \ || result.back().first != p) result.emplace_back(p, 0);\n            ++result.back().second;\n\
    \            x /= p;\n        }\n        return result;\n    }\n\n    std::vector<std::uint32_t>\
    \ totients() const {\n        std::vector<std::uint32_t> phi(least_.size());\n\
    \        if (limit() >= 1) phi[1] = 1;\n        for (std::size_t x = 2; x < phi.size();\
    \ ++x) {\n            const auto p = least_[x];\n            const auto q = x\
    \ / p;\n            phi[x] = phi[q] * (least_[q] == p ? p : p - 1);\n        }\n\
    \        return phi;\n    }\n\n    std::vector<int> mobius() const {\n       \
    \ std::vector<int> mu(least_.size());\n        if (limit() >= 1) mu[1] = 1;\n\
    \        for (std::size_t x = 2; x < mu.size(); ++x) {\n            const auto\
    \ p = least_[x];\n            const auto q = x / p;\n            mu[x] = least_[q]\
    \ == p ? 0 : -mu[q];\n        }\n        return mu;\n    }\n};\n\n}  // namespace\
    \ eez::daily\n#line 5 \"daily/algorithm/CommonDivisorTreeTrip.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct CommonDivisorTreeTrip {\n    static int longest(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& a){\n        transport_detail::Tree t(p);transport_detail::check(p.size()==a.size());for(auto\
    \ x:a)transport_detail::check(x>0);\n        PrimeSieve sieve(*std::max_element(a.begin(),a.end()));struct\
    \ State{std::uint32_t prime;int len;};\n        std::vector<std::vector<State>>\
    \ ends(t.n);int best=0;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ u=*it;for(auto f:sieve.factorize(a[u]))ends[u].push_back({f.first,1});\n   \
    \         if(!ends[u].empty())best=std::max(best,1);\n            for(int v:t.child[u]){std::size_t\
    \ i=0,j=0;while(i<ends[u].size()&&j<ends[v].size()){auto& x=ends[u][i];auto y=ends[v][j];\n\
    \                if(x.prime<y.prime)++i;else if(y.prime<x.prime)++j;else{best=std::max(best,x.len+y.len);x.len=std::max(x.len,y.len+1);++i;++j;}}}}\n\
    \        return best;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonDivisorTreeTrip.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CommonDivisorTreeTrip.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../math/PrimeSieve.hpp\"\n\n\
    namespace eez::daily {\nstruct CommonDivisorTreeTrip {\n    static int longest(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& a){\n        transport_detail::Tree\
    \ t(p);transport_detail::check(p.size()==a.size());for(auto x:a)transport_detail::check(x>0);\n\
    \        PrimeSieve sieve(*std::max_element(a.begin(),a.end()));struct State{std::uint32_t\
    \ prime;int len;};\n        std::vector<std::vector<State>> ends(t.n);int best=0;\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int u=*it;for(auto\
    \ f:sieve.factorize(a[u]))ends[u].push_back({f.first,1});\n            if(!ends[u].empty())best=std::max(best,1);\n\
    \            for(int v:t.child[u]){std::size_t i=0,j=0;while(i<ends[u].size()&&j<ends[v].size()){auto&\
    \ x=ends[u][i];auto y=ends[v][j];\n                if(x.prime<y.prime)++i;else\
    \ if(y.prime<x.prime)++j;else{best=std::max(best,x.len+y.len);x.len=std::max(x.len,y.len+1);++i;++j;}}}}\n\
    \        return best;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/math/PrimeSieve.hpp
  isVerificationFile: false
  path: daily/algorithm/CommonDivisorTreeTrip.hpp
  requiredBy:
  - tests/sequence_transport/official2_41.cpp
  - tests/sequence_transport/batch2_41.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CommonDivisorTreeTrip.hpp
layout: document
title: "\u9802\u70B9\u5024\u306E GCD \u304C1\u3088\u308A\u5927\u304D\u3044\u6728\u30D1\
  \u30B9\u306E\u6700\u5927\u9577"
---

## 問題

正整数の駅ラベルが与えられる。経路上の全ラベルの最大公約数が1を超える最長単純路の頂点数を求める。

## API

`longest(parent,value)`。値は正の `uint32_t`。最大値まで篩を作るため中程度の値向け。該当なしは 0。

## 計算量

最大値 $A$、一値の異なる素因数数の最大 $R$ に対し時間 $O(A+N(\log A+R))$、空間 $O(A+NR)$。

## なぜ正しいか

条件は全駅を割る共通の素因数の存在と同値。各頂点で出現する素因数別に、子から伸びる最長の鎖を持つ。素因数が一致する二つの枝を結べば、最も浅い頂点を決めた全ての経路を評価できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CommonDivisorTreeTrip.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(CommonDivisorTreeTrip::longest({-1,0,1,2},{6,10,14,15})==3);
}
~~~
{% endraw %}
