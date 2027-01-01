---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_20.cpp
    title: tests/sequence_transport/batch2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_20.cpp
    title: tests/sequence_transport/official2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreePathMedianGame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTreePathMedianGame.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingTreePathMedianGame.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreePathMedianGame.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AlternatingTreePathMedianGame.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::int32_t alternating_tree_path_median_game(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& value){\n    using namespace\
    \ transport_detail;Tree t(p);check(p.size()==value.size());auto levels=value;std::sort(levels.begin(),levels.end());levels.erase(std::unique(levels.begin(),levels.end()),levels.end());\n\
    \    std::size_t n=levels.size();std::vector<int> bit(n+1);std::vector<std::int32_t>\
    \ pay(t.n);\n    auto add=[&](std::size_t at,int v){for(++at;at<=n;at+=at&-at)bit[at]+=v;};\n\
    \    auto kth=[&](int rank){std::size_t pos=0,k=1;while(k<=n/2)k*=2;\n       \
    \ for(;k;k/=2)if(k<=n-pos && bit[pos+k]<rank){rank-=bit[pos+k];pos+=k;}\n    \
    \    return levels[pos];};\n    std::vector<std::pair<int,bool>> stack{{t.root,false}};\n\
    \    while(!stack.empty()){auto [v,exit]=stack.back();stack.pop_back();auto id=std::size_t(std::lower_bound(levels.begin(),levels.end(),value[v])-levels.begin());\n\
    \        if(!exit){add(id,1);stack.emplace_back(v,true);for(int u:t.child[v])stack.emplace_back(u,false);}\n\
    \        else{if(t.child[v].empty()){int cnt=t.depth[v]+1;auto sum=std::int64_t(kth(cnt/2+cnt%2))+kth(cnt/2+1);\n\
    \                pay[v]=static_cast<std::int32_t>(sum>=0?sum/2:-((-sum+1)/2));}\n\
    \            else{pay[v]=pay[t.child[v][0]];for(int u:t.child[v])pay[v]=t.depth[v]%2?std::min(pay[v],pay[u]):std::max(pay[v],pay[u]);}\n\
    \            add(id,-1);}\n    }\n    return pay[t.root];\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTreePathMedianGame.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreePathMedianGame.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::int32_t alternating_tree_path_median_game(const std::vector<int>&\
    \ p,const std::vector<std::int32_t>& value){\n    using namespace transport_detail;Tree\
    \ t(p);check(p.size()==value.size());auto levels=value;std::sort(levels.begin(),levels.end());levels.erase(std::unique(levels.begin(),levels.end()),levels.end());\n\
    \    std::size_t n=levels.size();std::vector<int> bit(n+1);std::vector<std::int32_t>\
    \ pay(t.n);\n    auto add=[&](std::size_t at,int v){for(++at;at<=n;at+=at&-at)bit[at]+=v;};\n\
    \    auto kth=[&](int rank){std::size_t pos=0,k=1;while(k<=n/2)k*=2;\n       \
    \ for(;k;k/=2)if(k<=n-pos && bit[pos+k]<rank){rank-=bit[pos+k];pos+=k;}\n    \
    \    return levels[pos];};\n    std::vector<std::pair<int,bool>> stack{{t.root,false}};\n\
    \    while(!stack.empty()){auto [v,exit]=stack.back();stack.pop_back();auto id=std::size_t(std::lower_bound(levels.begin(),levels.end(),value[v])-levels.begin());\n\
    \        if(!exit){add(id,1);stack.emplace_back(v,true);for(int u:t.child[v])stack.emplace_back(u,false);}\n\
    \        else{if(t.child[v].empty()){int cnt=t.depth[v]+1;auto sum=std::int64_t(kth(cnt/2+cnt%2))+kth(cnt/2+1);\n\
    \                pay[v]=static_cast<std::int32_t>(sum>=0?sum/2:-((-sum+1)/2));}\n\
    \            else{pay[v]=pay[t.child[v][0]];for(int u:t.child[v])pay[v]=t.depth[v]%2?std::min(pay[v],pay[u]):std::max(pay[v],pay[u]);}\n\
    \            add(id,-1);}\n    }\n    return pay[t.root];\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AlternatingTreePathMedianGame.hpp
  requiredBy:
  - tests/sequence_transport/official2_20.cpp
  - tests/sequence_transport/batch2_20.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingTreePathMedianGame.hpp
layout: document
title: "\u6839\u304B\u3089\u8449\u3078\u306E\u4EA4\u4E92\u9078\u629E\u30B2\u30FC\u30E0\
  \u306E\u30D1\u30B9\u4E2D\u592E\u5024 minimax"
---

## 問題

整数付き根付き木で、二人が交互に子への移動を選ぶ。葉に着いた時の道上の中央値を先手は最大化、後手は最小化するときの値を求める。

## API

`alternating_tree_path_median_game(parent, value)`。先手は根から最初の子を選ぶ。負値を含む `int32_t` にも対応。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

根から現在頂点までだけを頻度木に登録し、DFS の入退出で更新すると、各葉の道の中央順位を取得できる。ゲーム木の終端値が決まれば、偶数深さは最大・奇数深さは最小を子から伝播するだけである。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingTreePathMedianGame.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(alternating_tree_path_median_game({-1,0,0},{1,4,7})==4);
}
~~~
{% endraw %}
