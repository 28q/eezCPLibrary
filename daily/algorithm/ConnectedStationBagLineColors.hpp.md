---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_26.cpp
    title: tests/sequence_transport/batch2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_26.cpp
    title: tests/sequence_transport/official2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedStationBagLineColors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConnectedStationBagLineColors.hpp
  bundledCode: "#line 2 \"daily/algorithm/ConnectedStationBagLineColors.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedStationBagLineColors.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ConnectedStationBagLineColors.hpp\"\
    \n\nnamespace eez::daily {\nstruct ConnectedStationBagLineColors {\n    struct\
    \ Result{int colors;std::vector<int> line;};\n    static Result solve(std::span<const\
    \ int> p,int m,std::span<const std::vector<int>> bags){\n        using namespace\
    \ transport_detail;Tree t(p);check(m>=0&&p.size()==bags.size());\n        std::vector<std::vector<int>>\
    \ b(bags.begin(),bags.end());int palette=m>0;\n        for(auto &row:b){std::sort(row.begin(),row.end());check(std::adjacent_find(row.begin(),row.end())==row.end());\n\
    \            if(!row.empty())check(row.front()>=0&&row.back()<m);\n          \
    \  palette=std::max(palette,size(row.size()));\n        }\n        std::vector<int>\
    \ line(m,-1),mark(palette,-1);std::vector<char> top(m);\n        for(int u:t.order){\n\
    \            for(int id:b[u]){\n                if(p[u]<0||!std::binary_search(b[p[u]].begin(),b[p[u]].end(),id)){check(!top[id]);top[id]=1;}\n\
    \                if(line[id]>=0){check(mark[line[id]]!=u);mark[line[id]]=u;}\n\
    \            }\n            int c=0;for(int id:b[u])if(line[id]<0){while(mark[c]==u)++c;line[id]=c;mark[c]=u;}\n\
    \        }\n        for(int &c:line)if(c<0)c=0;\n        return {palette,std::move(line)};\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConnectedStationBagLineColors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedStationBagLineColors.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct ConnectedStationBagLineColors\
    \ {\n    struct Result{int colors;std::vector<int> line;};\n    static Result\
    \ solve(std::span<const int> p,int m,std::span<const std::vector<int>> bags){\n\
    \        using namespace transport_detail;Tree t(p);check(m>=0&&p.size()==bags.size());\n\
    \        std::vector<std::vector<int>> b(bags.begin(),bags.end());int palette=m>0;\n\
    \        for(auto &row:b){std::sort(row.begin(),row.end());check(std::adjacent_find(row.begin(),row.end())==row.end());\n\
    \            if(!row.empty())check(row.front()>=0&&row.back()<m);\n          \
    \  palette=std::max(palette,size(row.size()));\n        }\n        std::vector<int>\
    \ line(m,-1),mark(palette,-1);std::vector<char> top(m);\n        for(int u:t.order){\n\
    \            for(int id:b[u]){\n                if(p[u]<0||!std::binary_search(b[p[u]].begin(),b[p[u]].end(),id)){check(!top[id]);top[id]=1;}\n\
    \                if(line[id]>=0){check(mark[line[id]]!=u);mark[line[id]]=u;}\n\
    \            }\n            int c=0;for(int id:b[u])if(line[id]<0){while(mark[c]==u)++c;line[id]=c;mark[c]=u;}\n\
    \        }\n        for(int &c:line)if(c<0)c=0;\n        return {palette,std::move(line)};\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ConnectedStationBagLineColors.hpp
  requiredBy:
  - tests/sequence_transport/official2_26.cpp
  - tests/sequence_transport/batch2_26.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConnectedStationBagLineColors.hpp
layout: document
title: "\u5404\u30E9\u30D9\u30EB\u304C\u9023\u7D50\u90E8\u5206\u6728\u3092\u5360\u3081\
  \u308B\u3068\u304D\u306E\u30E9\u30D9\u30EB\u96C6\u5408\u306E\u6700\u5C0F\u5F69\u8272\
  \u6570"
---

## 問題

木の各駅に通過路線の集合があり、各路線の駅は連結している。同駅に存在する路線の色をすべて異ならせる最少色割当を求める。

## API

`ConnectedStationBagLineColors::solve(parent, m, bags)`。`parent` は根を `-1` とする親列、各駅の `bags` は異なる 0 始まり路線 ID。`Result{colors, line}` の色番号も 0 始まり。駅を一つも通らない路線も一色を受け取る。不連結な路線・重複 ID は例外。

## 計算量

総路線出現数を $L$、路線数を $M$、最大袋サイズを $K$ とする。時間 $O(N+M+L\log(K+1))$、空間 $O(N+M+L)$。

## なぜ正しいか

根に近い駅から見る。各路線の駅が連結なので、新しい袋で既に色のある路線は全て親にも現れ、その色は相異なる。残りの色を未彩色の路線に振れば最大の袋サイズだけで足り、その袋自身が下界になる。各路線で親に出現しない最上点が二つあれば入力は不連結。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ConnectedStationBagLineColors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,1};
    const std::vector<std::vector<int>> b{{0},{0,1},{1,2}};
    auto r=ConnectedStationBagLineColors::solve(p,3,b);
    assert(r.colors==2 && r.line[0]!=r.line[1] && r.line[1]!=r.line[2]);
}
~~~
{% endraw %}
