---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_15.cpp
    title: tests/sequence_transport/batch2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_15.cpp
    title: tests/sequence_transport/official2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairwiseEquidistantTreeMeetings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairwiseEquidistantTreeMeetings.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairwiseEquidistantTreeMeetings.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairwiseEquidistantTreeMeetings.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/PairwiseEquidistantTreeMeetings.hpp\"\
    \n#include <tuple>\n\nnamespace eez::daily {\ninline std::uint32_t pairwise_equidistant_tree_meetings(const\
    \ std::vector<int>& p,int k,std::uint32_t mod){\n    using namespace transport_detail;\n\
    \    Tree t(p);check(k>=0 && mod);\n    if(k>t.n)return 0;\n    if(k==0)return\
    \ 1%mod;\n    if(k==1)return t.n%mod;\n    if(k==2)return U(t.n)*(t.n-1)/2%mod;\n\
    \    auto adj=t.child;for(int v:t.order)if(v!=t.root)adj[v].push_back(p[v]);\n\
    \    U ans=0;\n    for(int center=0;center<t.n;++center){\n        if(size(adj[center].size())<k)continue;\n\
    \        std::vector<std::vector<int>> by(t.n);\n        for(int u:adj[center]){\n\
    \            std::vector<int> freq(2);std::vector<std::tuple<int,int,int>> stack{{u,center,1}};\n\
    \            while(!stack.empty()){auto [v,prev,d]=stack.back();stack.pop_back();if(d>=size(freq.size()))freq.push_back(0);\n\
    \                ++freq[d];for(int w:adj[v])if(w!=prev)stack.emplace_back(w,v,d+1);}\n\
    \            for(int d=1;d<size(freq.size());++d)by[d].push_back(freq[d]);\n \
    \       }\n        for(const auto& counts:by)if(size(counts.size())>=k){\n   \
    \         std::vector<U> ways(k+1);ways[0]=1%mod;\n            for(int cnt:counts)for(int\
    \ i=k;i>0;--i)ways[i]=(ways[i]+ways[i-1]*U(cnt))%mod;\n            ans=(ans+ways[k])%mod;\n\
    \        }\n    }\n    return static_cast<std::uint32_t>(ans);\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairwiseEquidistantTreeMeetings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairwiseEquidistantTreeMeetings.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <tuple>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t pairwise_equidistant_tree_meetings(const std::vector<int>&\
    \ p,int k,std::uint32_t mod){\n    using namespace transport_detail;\n    Tree\
    \ t(p);check(k>=0 && mod);\n    if(k>t.n)return 0;\n    if(k==0)return 1%mod;\n\
    \    if(k==1)return t.n%mod;\n    if(k==2)return U(t.n)*(t.n-1)/2%mod;\n    auto\
    \ adj=t.child;for(int v:t.order)if(v!=t.root)adj[v].push_back(p[v]);\n    U ans=0;\n\
    \    for(int center=0;center<t.n;++center){\n        if(size(adj[center].size())<k)continue;\n\
    \        std::vector<std::vector<int>> by(t.n);\n        for(int u:adj[center]){\n\
    \            std::vector<int> freq(2);std::vector<std::tuple<int,int,int>> stack{{u,center,1}};\n\
    \            while(!stack.empty()){auto [v,prev,d]=stack.back();stack.pop_back();if(d>=size(freq.size()))freq.push_back(0);\n\
    \                ++freq[d];for(int w:adj[v])if(w!=prev)stack.emplace_back(w,v,d+1);}\n\
    \            for(int d=1;d<size(freq.size());++d)by[d].push_back(freq[d]);\n \
    \       }\n        for(const auto& counts:by)if(size(counts.size())>=k){\n   \
    \         std::vector<U> ways(k+1);ways[0]=1%mod;\n            for(int cnt:counts)for(int\
    \ i=k;i>0;--i)ways[i]=(ways[i]+ways[i-1]*U(cnt))%mod;\n            ans=(ans+ways[k])%mod;\n\
    \        }\n    }\n    return static_cast<std::uint32_t>(ans);\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PairwiseEquidistantTreeMeetings.hpp
  requiredBy:
  - tests/sequence_transport/batch2_15.cpp
  - tests/sequence_transport/official2_15.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairwiseEquidistantTreeMeetings.hpp
layout: document
title: "\u6728\u3067\u4EFB\u610F\u4E8C\u9802\u70B9\u304C\u540C\u8DDD\u96E2\u3068\u306A\
  \u308B K \u9802\u70B9\u96C6\u5408\u306E\u500B\u6570"
---

## 問題

木と K に対し、異なる K 駅からなる集合で、どの二駅間の距離も等しいものを数える。

## API

`pairwise_equidistant_tree_meetings(parent, k, mod)`。`k` 非負、法は正の `uint32_t`。空集合は 1 通り。

## 計算量

$K\ge3$ では時間 $O(N^2K)$、補助空間 $O(N+K)$。

## なぜ正しいか

三駅以上が互いに等距離なら、それらの三経路の分岐点から全駅は等距離で、各駅は異なる枝にある。逆に、中心・半径を固定して異なる $K$ 本の枝から 1 駅ずつ選べば条件を満たす。枝ごとの個数の基本対称式を DP で足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PairwiseEquidistantTreeMeetings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(pairwise_equidistant_tree_meetings({-1,0,0,0,0},3,1000)==4);
}
~~~
{% endraw %}
