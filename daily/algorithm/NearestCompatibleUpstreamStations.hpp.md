---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_36.cpp
    title: tests/sequence_transport/batch2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_36.cpp
    title: tests/sequence_transport/official2_36.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NearestCompatibleUpstreamStations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestCompatibleUpstreamStations.hpp
  bundledCode: "#line 2 \"daily/algorithm/NearestCompatibleUpstreamStations.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NearestCompatibleUpstreamStations.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NearestCompatibleUpstreamStations.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct NearestCompatibleUpstreamStations\
    \ {\n    static std::vector<int> find(const std::vector<int>& p,const std::vector<int>&\
    \ type,const std::vector<std::vector<int>>& allowed) {\n        using namespace\
    \ transport_detail;Tree t(p);int c=size(allowed.size());check(type.size()==p.size());\n\
    \        for(const auto& row:allowed){check(size(row.size())==c);bits(row);}for(int\
    \ x:type)check(0<=x&&x<c);\n        std::vector<int> active(c,-1),result(t.n,-1),old(t.n);\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto\
    \ [v,exit]=stack.back();stack.pop_back();int k=type[v];\n            if(exit){active[k]=old[v];continue;}int\
    \ best=-1;\n            for(int j=0;j<c;++j)if(allowed[k][j]&&active[j]>=0&&(best<0||t.depth[active[j]]>t.depth[best]))best=active[j];\n\
    \            result[v]=best;old[v]=active[k];active[k]=v;stack.emplace_back(v,true);for(int\
    \ u:t.child[v])stack.emplace_back(u,false);}\n        return result;\n    }\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestCompatibleUpstreamStations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NearestCompatibleUpstreamStations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct NearestCompatibleUpstreamStations {\n    static std::vector<int> find(const\
    \ std::vector<int>& p,const std::vector<int>& type,const std::vector<std::vector<int>>&\
    \ allowed) {\n        using namespace transport_detail;Tree t(p);int c=size(allowed.size());check(type.size()==p.size());\n\
    \        for(const auto& row:allowed){check(size(row.size())==c);bits(row);}for(int\
    \ x:type)check(0<=x&&x<c);\n        std::vector<int> active(c,-1),result(t.n,-1),old(t.n);\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto\
    \ [v,exit]=stack.back();stack.pop_back();int k=type[v];\n            if(exit){active[k]=old[v];continue;}int\
    \ best=-1;\n            for(int j=0;j<c;++j)if(allowed[k][j]&&active[j]>=0&&(best<0||t.depth[active[j]]>t.depth[best]))best=active[j];\n\
    \            result[v]=best;old[v]=active[k];active[k]=v;stack.emplace_back(v,true);for(int\
    \ u:t.child[v])stack.emplace_back(u,false);}\n        return result;\n    }\n\
    };\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NearestCompatibleUpstreamStations.hpp
  requiredBy:
  - tests/sequence_transport/official2_36.cpp
  - tests/sequence_transport/batch2_36.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NearestCompatibleUpstreamStations.hpp
layout: document
title: "\u9802\u70B9\u578B\u306E\u4E92\u63DB\u8868\u306B\u3088\u308B\u5404\u9802\u70B9\
  \u306E\u6700\u8FD1\u508D\u53B3\u5BC6\u7956\u5148"
---

## 問題

根付き木の各駅の型と型どうしの互換表が与えられる。各駅に対し、その型と互換な厳密祖先のうち最も近い駅を求める。

## API

`NearestCompatibleUpstreamStations::find(parent,type,allowed)` は頂点番号列を返す。型は $[0,C)$、`allowed[current][ancestor]` は 0/1 の正方表であり、対称でなくてもよい。根の親は `-1`。

## 計算量

時間 $O(C^2+NC)$、空間 $O(N+C)$（入力表を除く）。

## なぜ正しいか

深さ優先探索中、現在の根道で各型の最後の出現駅だけを保持する。互換な全型の候補の中から最深のものを選んでから自分を追加し、退出時には以前の駅に戻す。よって自分を含めずに各型の最寄り祖先だけを比較できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NearestCompatibleUpstreamStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1},t{0,0,1};
    std::vector<std::vector<int>> ok{{0,1},{1,0}};
    assert(NearestCompatibleUpstreamStations::find(p,t,ok)==std::vector<int>({-1,-1,1}));
}
~~~
{% endraw %}
