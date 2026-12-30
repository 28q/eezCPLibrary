---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_17.cpp
    title: tests/sequence_transport/batch2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_17.cpp
    title: tests/sequence_transport/official2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BranchDivisibleServerPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BranchDivisibleServerPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/BranchDivisibleServerPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BranchDivisibleServerPairs.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BranchDivisibleServerPairs.hpp\"\
    \n#include <tuple>\n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<std::uint64_t>\
    \ branch_divisible_server_pairs(const std::vector<int>& p,const std::vector<std::uint32_t>&\
    \ length,std::uint32_t period){\n    using namespace transport_detail;Tree t(p);check(p.size()==length.size()\
    \ && !length[t.root] && period);\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>\
    \ g(t.n);\n    for(int v:t.order)if(v!=t.root){check(length[v]>0);g[v].emplace_back(p[v],length[v]);g[p[v]].emplace_back(v,length[v]);}\n\
    \    std::vector<U> answer(t.n);\n    for(int r=0;r<t.n;++r){U prior=0;\n    \
    \    for(auto [u,w]:g[r]){std::vector<std::tuple<int,int,U>> st{{u,r,w%period}};U\
    \ count=0;\n            while(!st.empty()){auto [v,prev,z]=st.back();st.pop_back();count+=z==0;for(auto\
    \ [j,len]:g[v])if(j!=prev)st.emplace_back(j,v,(z+len)%period);}\n            answer[r]+=prior*count;prior+=count;\n\
    \        }\n    }\n    return answer;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BranchDivisibleServerPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BranchDivisibleServerPairs.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <tuple>\n#include <utility>\n\n\
    namespace eez::daily {\ninline std::vector<std::uint64_t> branch_divisible_server_pairs(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& length,std::uint32_t period){\n\
    \    using namespace transport_detail;Tree t(p);check(p.size()==length.size()\
    \ && !length[t.root] && period);\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>\
    \ g(t.n);\n    for(int v:t.order)if(v!=t.root){check(length[v]>0);g[v].emplace_back(p[v],length[v]);g[p[v]].emplace_back(v,length[v]);}\n\
    \    std::vector<U> answer(t.n);\n    for(int r=0;r<t.n;++r){U prior=0;\n    \
    \    for(auto [u,w]:g[r]){std::vector<std::tuple<int,int,U>> st{{u,r,w%period}};U\
    \ count=0;\n            while(!st.empty()){auto [v,prev,z]=st.back();st.pop_back();count+=z==0;for(auto\
    \ [j,len]:g[v])if(j!=prev)st.emplace_back(j,v,(z+len)%period);}\n            answer[r]+=prior*count;prior+=count;\n\
    \        }\n    }\n    return answer;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BranchDivisibleServerPairs.hpp
  requiredBy:
  - tests/sequence_transport/official2_17.cpp
  - tests/sequence_transport/batch2_17.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BranchDivisibleServerPairs.hpp
layout: document
title: "\u6728\u306E\u5404\u9802\u70B9\u306B\u5BFE\u3059\u308B\u8DDD\u96E2\u304C\u5468\
  \u671F\u306E\u500D\u6570\u3068\u306A\u308B\u7570\u679D\u306E\u7D42\u70B9\u5BFE\u6570"
---

## 問題

正の距離付き木に対し、各中継駅からの距離がともに周期の倍数で、同じ最初の辺を使わない終点対の個数を求める。

## API

`branch_divisible_server_pairs(parent, length, period)`。根の辺長ダミーは 0、他の辺長と周期は正の `uint32_t`。

## 計算量

時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

中継駅から隣の辺を一つ固定すると、その先側の頂点は一つの枝をなす。距離の剰余を DFS で渡し、0 の頂点を枝別に数える。異なる枝にある終点の対だけが辺を共有しないので、既処理の個数との積を足せば各対が一度だけ数えられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BranchDivisibleServerPairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((branch_divisible_server_pairs({-1,0,1},{0,2,4},2)==std::vector<std::uint64_t>{0,1,0}));
}
~~~
{% endraw %}
