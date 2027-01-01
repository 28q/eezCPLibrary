---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportRootIndex.hpp
    title: daily/algorithm/detail/TransportRootIndex.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwiceTraversableTreeRewards.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwiceTraversableTreeRewards.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwiceTraversableTreeRewards.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwiceTraversableTreeRewards.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportRootIndex.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportPreorder.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\nstruct Preorder{\n\
    \    std::vector<int> first,past,at;\n    explicit Preorder(const Tree& t):first(t.n),past(t.n){\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n#include <bit>\n\
    \nnamespace eez::daily::transport_detail {\n// Rooted order, subtree intervals,\
    \ LCA and upward jumps in a single index.\nstruct RootIndex {\n    Tree tree;Preorder\
    \ po;std::vector<std::vector<int>> up;\n    explicit RootIndex(std::span<const\
    \ int> p):tree(p),po(tree){\n        up.emplace_back(p.begin(),p.end());up[0][tree.root]=tree.root;\n\
    \        for(int j=1;j<static_cast<int>(std::bit_width(unsigned(tree.n)));++j){\n\
    \            const auto& prev=up.back();std::vector<int> a(tree.n);\n        \
    \    for(int i=0;i<tree.n;++i)a[i]=prev[prev[i]];\n            up.push_back(std::move(a));\n\
    \        }\n    }\n    int jump(int u,int k)const{for(int j=0;k;++j,k>>=1)if(k&1)u=up[j][u];return\
    \ u;}\n    int lca(int a,int b)const{if(po.contains(a,b))return a;if(po.contains(b,a))return\
    \ b;\n        for(int i=size(up.size());i-->0;)if(!po.contains(up[i][a],b))a=up[i][a];\n\
    \        return up[0][a];}\n    int distance(int a,int b)const{int p=lca(a,b);return\
    \ (tree.depth[a]-tree.depth[p])+(tree.depth[b]-tree.depth[p]);}\n};\n} // namespace\
    \ eez::daily::transport_detail\n#line 4 \"daily/algorithm/TwiceTraversableTreeRewards.hpp\"\
    \n\nnamespace eez::daily {\nclass TwiceTraversableTreeRewards {\n    using I=std::int64_t;transport_detail::RootIndex\
    \ q;std::vector<I> closed,up,down;\npublic:\n    TwiceTraversableTreeRewards(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& fare,const std::vector<std::uint32_t>&\
    \ reward)\n        :q(p),closed(p.size()),up(p.size()),down(p.size()){\n     \
    \   transport_detail::check(fare.size()==p.size()&&reward.size()==p.size());const\
    \ auto& t=q.tree;\n        std::vector<I> side(reward.begin(),reward.end());\n\
    \        for(auto j=t.order.rbegin();j!=t.order.rend();++j){int v=*j;if(p[v]>=0)side[p[v]]+=std::max<I>(0,side[v]-2*I(fare[v]));}\n\
    \        closed[t.root]=side[t.root];for(int u:t.order)for(int v:t.child[u]){\n\
    \            I w=fare[v],other=closed[u]-std::max<I>(0,side[v]-2*w);\n       \
    \     closed[v]=side[v]+std::max<I>(0,other-2*w);\n            up[v]=up[u]+(std::min(other,2*w)-w);down[v]=down[u]+(std::min(side[v],2*w)-w);\n\
    \        }\n    }\n    I profit(int s,int t)const{transport_detail::check(s>=0&&t>=0&&s<q.tree.n&&t<q.tree.n);\n\
    \        int l=q.lca(s,t);return closed[s]+(up[s]-up[l])+(down[t]-down[l]);}\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwiceTraversableTreeRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwiceTraversableTreeRewards.hpp.html\n\
    #include \"detail/TransportRootIndex.hpp\"\n\nnamespace eez::daily {\nclass TwiceTraversableTreeRewards\
    \ {\n    using I=std::int64_t;transport_detail::RootIndex q;std::vector<I> closed,up,down;\n\
    public:\n    TwiceTraversableTreeRewards(const std::vector<int>& p,const std::vector<std::uint32_t>&\
    \ fare,const std::vector<std::uint32_t>& reward)\n        :q(p),closed(p.size()),up(p.size()),down(p.size()){\n\
    \        transport_detail::check(fare.size()==p.size()&&reward.size()==p.size());const\
    \ auto& t=q.tree;\n        std::vector<I> side(reward.begin(),reward.end());\n\
    \        for(auto j=t.order.rbegin();j!=t.order.rend();++j){int v=*j;if(p[v]>=0)side[p[v]]+=std::max<I>(0,side[v]-2*I(fare[v]));}\n\
    \        closed[t.root]=side[t.root];for(int u:t.order)for(int v:t.child[u]){\n\
    \            I w=fare[v],other=closed[u]-std::max<I>(0,side[v]-2*w);\n       \
    \     closed[v]=side[v]+std::max<I>(0,other-2*w);\n            up[v]=up[u]+(std::min(other,2*w)-w);down[v]=down[u]+(std::min(side[v],2*w)-w);\n\
    \        }\n    }\n    I profit(int s,int t)const{transport_detail::check(s>=0&&t>=0&&s<q.tree.n&&t<q.tree.n);\n\
    \        int l=q.lca(s,t);return closed[s]+(up[s]-up[l])+(down[t]-down[l]);}\n\
    };\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportRootIndex.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwiceTraversableTreeRewards.hpp
  requiredBy:
  - tests/sequence_transport/batch2_41.cpp
  - tests/sequence_transport/official2_41.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwiceTraversableTreeRewards.hpp
layout: document
title: "\u5404\u8FBA\u9AD8\u3005\u4E8C\u56DE\u306E\u6728\u6B69\u9053\u3067\u521D\u56DE\
  \u9802\u70B9\u5831\u916C\u2212\u8FBA\u8CBB\u7528\u306E\u6700\u5927\u5024"
---

## 問題

駅には初回報酬、道路には片道料金がある。各辺高々二回の制限で、指定二駅間で稼げる最大利益を求める。

## API

`TwiceTraversableTreeRewards(parent,fare,reward)` は親への運賃と頂点報酬をとる。全て非負。`profit(s,t)` は同駅発着も可。

## 計算量

構築時間・空間 $O(N\log N)$、照会 $O(\log N)$。

## なぜ正しいか

幹の外の枝は往復するか使わないかである。枝の向こうの、そこから出て戻る報酬を $B$、運賃を $w$ とするとその枝の寄与は $\max(0,B-2w)$。終点を隣へ進めると $B-w$ に変わり、差は $\min(B,2w)-w$。各向きの $B$ を木 DP で求め、差の和を LCA で合成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwiceTraversableTreeRewards.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    TwiceTraversableTreeRewards q({-1,0,0},{0,2,1},{3,4,7});
    assert(q.profit(1,2)==11 && q.profit(0,0)==8);
}
~~~
{% endraw %}
