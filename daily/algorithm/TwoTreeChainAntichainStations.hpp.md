---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_25.cpp
    title: tests/sequence_transport/batch2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_25.cpp
    title: tests/sequence_transport/official2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTreeChainAntichainStations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTreeChainAntichainStations.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoTreeChainAntichainStations.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTreeChainAntichainStations.hpp.html\n\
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
    };\n}\n#line 4 \"daily/algorithm/TwoTreeChainAntichainStations.hpp\"\n#include\
    \ <set>\n#include <tuple>\n\nnamespace eez::daily {\ninline std::vector<int> two_tree_chain_antichain_stations(const\
    \ std::vector<int>& chain,const std::vector<int>& apart){\n    using namespace\
    \ transport_detail;check(chain.size()==apart.size());Tree a(chain),b(apart);Preorder\
    \ e(b);std::set<int> minimal;int best=0,tip=a.root;\n    using F=std::tuple<int,bool,bool,int>;std::vector<F>\
    \ st{{a.root,false,false,-1}};\n    while(!st.empty()){auto[v,exit,inserted,replaced]=st.back();st.pop_back();\n\
    \        if(exit){if(inserted)minimal.erase(e.first[v]);if(replaced>=0)minimal.insert(replaced);continue;}\n\
    \        auto it=minimal.lower_bound(e.first[v]);if(it==minimal.end() || *it>=e.past[v]){\n\
    \            if(it!=minimal.begin()){int z=*std::prev(it);if(e.contains(e.at[z],v)){replaced=z;minimal.erase(z);}}\n\
    \            minimal.insert(e.first[v]);inserted=true;}\n        if(size(minimal.size())>best){best=size(minimal.size());tip=v;}\n\
    \        st.emplace_back(v,true,inserted,replaced);for(int u:a.child[v])st.emplace_back(u,false,false,-1);}\n\
    \    std::vector<int> path;for(int v=tip;v>=0;v=chain[v])path.push_back(e.first[v]);std::sort(path.begin(),path.end());std::vector<int>\
    \ out;\n    for(std::size_t i=0;i<path.size();++i){int v=e.at[path[i]];if(i+1==path.size()\
    \ || path[i+1]>=e.past[v])out.push_back(v);}return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTreeChainAntichainStations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTreeChainAntichainStations.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n#include <set>\n#include <tuple>\n\n\
    namespace eez::daily {\ninline std::vector<int> two_tree_chain_antichain_stations(const\
    \ std::vector<int>& chain,const std::vector<int>& apart){\n    using namespace\
    \ transport_detail;check(chain.size()==apart.size());Tree a(chain),b(apart);Preorder\
    \ e(b);std::set<int> minimal;int best=0,tip=a.root;\n    using F=std::tuple<int,bool,bool,int>;std::vector<F>\
    \ st{{a.root,false,false,-1}};\n    while(!st.empty()){auto[v,exit,inserted,replaced]=st.back();st.pop_back();\n\
    \        if(exit){if(inserted)minimal.erase(e.first[v]);if(replaced>=0)minimal.insert(replaced);continue;}\n\
    \        auto it=minimal.lower_bound(e.first[v]);if(it==minimal.end() || *it>=e.past[v]){\n\
    \            if(it!=minimal.begin()){int z=*std::prev(it);if(e.contains(e.at[z],v)){replaced=z;minimal.erase(z);}}\n\
    \            minimal.insert(e.first[v]);inserted=true;}\n        if(size(minimal.size())>best){best=size(minimal.size());tip=v;}\n\
    \        st.emplace_back(v,true,inserted,replaced);for(int u:a.child[v])st.emplace_back(u,false,false,-1);}\n\
    \    std::vector<int> path;for(int v=tip;v>=0;v=chain[v])path.push_back(e.first[v]);std::sort(path.begin(),path.end());std::vector<int>\
    \ out;\n    for(std::size_t i=0;i<path.size();++i){int v=e.at[path[i]];if(i+1==path.size()\
    \ || path[i+1]>=e.past[v])out.push_back(v);}return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoTreeChainAntichainStations.hpp
  requiredBy:
  - tests/sequence_transport/official2_25.cpp
  - tests/sequence_transport/batch2_25.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoTreeChainAntichainStations.hpp
layout: document
title: "\u4E8C\u672C\u306E\u6839\u4ED8\u304D\u6728\u306E\u9396\u3068\u53CD\u9396\u3092\
  \u540C\u6642\u306B\u6E80\u305F\u3059\u6700\u5927\u9802\u70B9\u96C6\u5408"
---

## 問題

駅集合を共有する二つの根付き木がある。選んだ駅が一方では一本道上の祖先子孫、他方ではどの二駅も祖先子孫でないときの最大個数と駅集合を求める。

## API

`two_tree_chain_antichain_stations(chain_parent,apart_parent)`。両木は同じ番号集合で、根の番号は互いに異なってよい。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

第一の木の根道を DFS で動かす。道上の駅を第二の木の部分木区間に変換すると、区間は包含か互いに素のどちらかである。包含極小区間は全て互いに素で、他の互いに素な選択から単射できるため最大反鎖となる。新しい区間に既存の極小区間が含まれれば無視し、既存の極小区間に含まれればそれ一つを置換する。帰りに戻して各根道を調べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoTreeChainAntichainStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=two_tree_chain_antichain_stations({-1,0,1,2},{-1,0,0,0});
    assert(q.size()==3);
}
~~~
{% endraw %}
