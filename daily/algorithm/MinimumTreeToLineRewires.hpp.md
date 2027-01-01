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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumTreeToLineRewires.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumTreeToLineRewires.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumTreeToLineRewires.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumTreeToLineRewires.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MinimumTreeToLineRewires.hpp\"\
    \n#include <array>\n#include <tuple>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct RewireToLine {int old_u,old_v,new_u,new_v;};\ninline std::vector<RewireToLine>\
    \ minimum_tree_to_line_rewires(const std::vector<int>& p){\n    using namespace\
    \ transport_detail;\n    Tree t(p);std::vector<std::array<int,2>> dp(t.n),pick(t.n,{-1,-1});\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,base=0,k=0;\n\
    \        for(int u:t.child[v]){base+=dp[u][0];int gain=1+dp[u][1]-dp[u][0];\n\
    \            if(gain>0 && k<2)pick[v][k++]=u;}\n        dp[v]={base+k,base+(k>0)};\n\
    \    }\n    std::vector<int> kept(t.n);std::vector<std::vector<int>> path(t.n);\n\
    \    for(int v:t.order){int cap=2-kept[v];for(int j=0;j<cap;++j){\n        int\
    \ u=pick[v][j];if(u<0)break;kept[u]=1;path[v].push_back(u);path[u].push_back(v);\n\
    \    }}\n    using P=std::pair<int,int>;std::vector<int> id(t.n,-1);std::vector<P>\
    \ ends;\n    for(int r=0;r<t.n;++r)if(id[r]<0 && path[r].size()<=1){\n       \
    \ int prev=-1,v=r,c=size(ends.size());for(;;){id[v]=c;int next=-1;for(int u:path[v])if(u!=prev)next=u;\n\
    \            if(next==-1)break;\n            prev=v;v=next;\n        }\n     \
    \   ends.emplace_back(r,v);\n    }\n    std::vector<std::vector<std::tuple<int,int,int>>>\
    \ adj(ends.size());\n    for(int v:t.order)if(v!=t.root && !kept[v]){int u=p[v],a=id[u],b=id[v];adj[a].emplace_back(b,u,v);adj[b].emplace_back(a,v,u);}\n\
    \    std::vector<int> par(ends.size(),-1),q{0};int tail=ends[0].second;std::vector<RewireToLine>\
    \ out;\n    for(std::size_t i=0;i<q.size();++i){int a=q[i];for(auto [b,u,v]:adj[a])if(b!=par[a]){\n\
    \        par[b]=a;q.push_back(b);out.push_back({u,v,tail,ends[b].first});tail=ends[b].second;\n\
    \    }}\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumTreeToLineRewires.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumTreeToLineRewires.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <tuple>\n#include\
    \ <utility>\n\nnamespace eez::daily {\nstruct RewireToLine {int old_u,old_v,new_u,new_v;};\n\
    inline std::vector<RewireToLine> minimum_tree_to_line_rewires(const std::vector<int>&\
    \ p){\n    using namespace transport_detail;\n    Tree t(p);std::vector<std::array<int,2>>\
    \ dp(t.n),pick(t.n,{-1,-1});\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it,base=0,k=0;\n        for(int u:t.child[v]){base+=dp[u][0];int gain=1+dp[u][1]-dp[u][0];\n\
    \            if(gain>0 && k<2)pick[v][k++]=u;}\n        dp[v]={base+k,base+(k>0)};\n\
    \    }\n    std::vector<int> kept(t.n);std::vector<std::vector<int>> path(t.n);\n\
    \    for(int v:t.order){int cap=2-kept[v];for(int j=0;j<cap;++j){\n        int\
    \ u=pick[v][j];if(u<0)break;kept[u]=1;path[v].push_back(u);path[u].push_back(v);\n\
    \    }}\n    using P=std::pair<int,int>;std::vector<int> id(t.n,-1);std::vector<P>\
    \ ends;\n    for(int r=0;r<t.n;++r)if(id[r]<0 && path[r].size()<=1){\n       \
    \ int prev=-1,v=r,c=size(ends.size());for(;;){id[v]=c;int next=-1;for(int u:path[v])if(u!=prev)next=u;\n\
    \            if(next==-1)break;\n            prev=v;v=next;\n        }\n     \
    \   ends.emplace_back(r,v);\n    }\n    std::vector<std::vector<std::tuple<int,int,int>>>\
    \ adj(ends.size());\n    for(int v:t.order)if(v!=t.root && !kept[v]){int u=p[v],a=id[u],b=id[v];adj[a].emplace_back(b,u,v);adj[b].emplace_back(a,v,u);}\n\
    \    std::vector<int> par(ends.size(),-1),q{0};int tail=ends[0].second;std::vector<RewireToLine>\
    \ out;\n    for(std::size_t i=0;i<q.size();++i){int a=q[i];for(auto [b,u,v]:adj[a])if(b!=par[a]){\n\
    \        par[b]=a;q.push_back(b);out.push_back({u,v,tail,ends[b].first});tail=ends[b].second;\n\
    \    }}\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MinimumTreeToLineRewires.hpp
  requiredBy:
  - tests/sequence_transport/batch2_15.cpp
  - tests/sequence_transport/official2_15.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumTreeToLineRewires.hpp
layout: document
title: "\u6728\u306E\u8FBA\u3092\u4ED8\u3051\u66FF\u3048\u3066\u30D1\u30B9\u30B0\u30E9\
  \u30D5\u306B\u3059\u308B\u6700\u5C11\u64CD\u4F5C\u6570"
---

## 問題

木から辺を 1 本外して別の辺を張り、各手の後も木を保つ。一本の道にする最少手順を求める。

## API

`minimum_tree_to_line_rewires(parent)` は `RewireToLine{old_u,old_v,new_u,new_v}` の列を返す。辺が不要なときは空列。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

最終路に残す元辺は各頂点次数が 2 以下の森。親辺を残すかで二状態に分け、子辺を残す利得が正のものから空いている次数だけ選べば最大本数になる。残った各パスを縮約した木を根側から訪ね、未訪問の枝への旧接続を一つ外して、それまでの列の末尾にそのパスをつなぎ直す。常に切断先の外から結ぶので木のままで、消した本数と同じ回数で列が完成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumTreeToLineRewires.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto ops=minimum_tree_to_line_rewires({-1,0,0,0});
    assert(ops.size()==1);
}
~~~
{% endraw %}
