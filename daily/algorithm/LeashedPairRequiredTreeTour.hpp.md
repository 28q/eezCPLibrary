---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_23.cpp
    title: tests/sequence_transport/batch2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_23.cpp
    title: tests/sequence_transport/official2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeashedPairRequiredTreeTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeashedPairRequiredTreeTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeashedPairRequiredTreeTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeashedPairRequiredTreeTour.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LeashedPairRequiredTreeTour.hpp\"\
    \n#include <array>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> leashed_pair_required_tree_tour(const\
    \ std::vector<int>& p,const std::vector<int>& first,const std::vector<int>& second,std::uint32_t\
    \ d){\n    using namespace transport_detail;Tree t(p);std::vector<std::array<bool,2>>\
    \ original(t.n),need(t.n);\n    int who=0;for(const auto* list:{&first,&second}){for(int\
    \ v:*list){check(v>=0 && v<t.n);original[v][who]=true;}++who;}\n    if(d==0){for(int\
    \ v=0;v<t.n;++v)if(v!=t.root && (original[v][0]||original[v][1]))return std::nullopt;return\
    \ 0;}\n    need=original;std::vector<int> path;std::vector<std::pair<int,bool>>\
    \ stack{{t.root,false}};\n    while(!stack.empty()){auto[v,out]=stack.back();stack.pop_back();if(out){path.pop_back();continue;}path.push_back(v);\n\
    \        auto h=static_cast<std::size_t>(t.depth[v]);int u=path[h>d?h-d:0];\n\
    \        for(int i=0;i<2;++i)if(original[v][i])need[u][1-i]=true;\n        stack.emplace_back(v,true);for(int\
    \ w:t.child[v])stack.emplace_back(w,false);}\n    U moves=0;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(p[v]<0)continue;\n        for(int i=0;i<2;++i)if(need[v][i]){need[p[v]][i]=true;moves+=2;}}\n\
    \    return moves;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeashedPairRequiredTreeTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeashedPairRequiredTreeTour.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <optional>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ leashed_pair_required_tree_tour(const std::vector<int>& p,const std::vector<int>&\
    \ first,const std::vector<int>& second,std::uint32_t d){\n    using namespace\
    \ transport_detail;Tree t(p);std::vector<std::array<bool,2>> original(t.n),need(t.n);\n\
    \    int who=0;for(const auto* list:{&first,&second}){for(int v:*list){check(v>=0\
    \ && v<t.n);original[v][who]=true;}++who;}\n    if(d==0){for(int v=0;v<t.n;++v)if(v!=t.root\
    \ && (original[v][0]||original[v][1]))return std::nullopt;return 0;}\n    need=original;std::vector<int>\
    \ path;std::vector<std::pair<int,bool>> stack{{t.root,false}};\n    while(!stack.empty()){auto[v,out]=stack.back();stack.pop_back();if(out){path.pop_back();continue;}path.push_back(v);\n\
    \        auto h=static_cast<std::size_t>(t.depth[v]);int u=path[h>d?h-d:0];\n\
    \        for(int i=0;i<2;++i)if(original[v][i])need[u][1-i]=true;\n        stack.emplace_back(v,true);for(int\
    \ w:t.child[v])stack.emplace_back(w,false);}\n    U moves=0;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(p[v]<0)continue;\n        for(int i=0;i<2;++i)if(need[v][i]){need[p[v]][i]=true;moves+=2;}}\n\
    \    return moves;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LeashedPairRequiredTreeTour.hpp
  requiredBy:
  - tests/sequence_transport/official2_23.cpp
  - tests/sequence_transport/batch2_23.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeashedPairRequiredTreeTour.hpp
layout: document
title: "\u4E8C\u70B9\u9593\u8DDD\u96E2\u3092\u5E38\u306B D \u4EE5\u4E0B\u306B\u5236\
  \u9650\u3057\u305F\u6728\u306E\u6307\u5B9A\u70B9\u8A2A\u554F\u306E\u6700\u5C11\u7DCF\
  \u79FB\u52D5"
---

## 問題

根の二駒を一歩ずつ別々に動かす。駒ごとの要訪問駅リストを満たし、二駒の距離を常に D 以下に保って根へ戻る最少総手数を求める。

## API

`leashed_pair_required_tree_tour(parent,first,second,d)`。両駒は根発着。駅は好きな順に訪れ、要訪問駅の重複を許す。隣接一歩を一駒のみ動かして 1 手。

## 計算量

時間 $O(N+A+B)$、空間 $O(N)$。$A,B$ は要訪問駅数。

## なぜ正しいか

一方が要駅にいる時、他方もその駅から $D$ 段上の祖先の部分木へ入っていなければならない。この祖先を他方の必訪集合に足し、それぞれ根への経路で閉じる。各必要辺は往復 2 手が下界。共通辺では二駒が続けて進み、一駒だけ必要な枝は相方が分岐駅で待つ。片側だけの枝は深さが最大 $D$ であり、下界と同じ手数で巡れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LeashedPairRequiredTreeTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto ans=leashed_pair_required_tree_tour({-1,0,1,2},{3},{},1);
    assert(ans && *ans==10);
}
~~~
{% endraw %}
