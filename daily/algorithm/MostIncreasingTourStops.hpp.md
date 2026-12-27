---
data:
  _extendedDependsOn:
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MostIncreasingTourStops.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MostIncreasingTourStops.hpp
  bundledCode: "#line 2 \"daily/algorithm/MostIncreasingTourStops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MostIncreasingTourStops.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MostIncreasingTourStops.hpp\"\
    \n#include <tuple>\n\nnamespace eez::daily {\ninline std::vector<int> most_increasing_tour_stops(const\
    \ std::vector<int>& p,const std::vector<std::int64_t>& value){\n    using namespace\
    \ transport_detail;Tree t(p);check(value.size()==p.size());int best=0,source=0,last=0;std::vector<std::vector<int>>\
    \ g(t.n);\n    for(int v=0;v<t.n;++v)if(p[v]>=0){g[v].push_back(p[v]);g[p[v]].push_back(v);}\n\
    \    for(int s=0;s<t.n;++s){std::vector<std::int64_t> tails;using Frame=std::tuple<int,int,bool,int,std::int64_t>;std::vector<Frame>\
    \ st{{s,-1,false,0,0}};\n        while(!st.empty()){auto[v,par,exit,i,old]=st.back();st.pop_back();if(exit){if(i<0)tails.pop_back();else\
    \ tails[i]=old;continue;}\n            auto it=std::lower_bound(tails.begin(),tails.end(),value[v]);if(it==tails.end()){tails.push_back(value[v]);st.emplace_back(v,par,true,-1,0);}\n\
    \            else{st.emplace_back(v,par,true,static_cast<int>(it-tails.begin()),*it);*it=value[v];}\n\
    \            if(size(tails.size())>best){best=size(tails.size());source=s;last=v;}\n\
    \            for(int u:g[v])if(u!=par)st.emplace_back(u,v,false,0,0);}}\n    std::vector<int>\
    \ prev(t.n,-1),q{source},path;prev[source]=source;for(std::size_t i=0;i<q.size();++i)for(int\
    \ u:g[q[i]])if(prev[u]<0){prev[u]=q[i];q.push_back(u);}\n    for(int v=last;;v=prev[v]){path.push_back(v);if(v==source)break;}std::reverse(path.begin(),path.end());std::vector<int>\
    \ tails,from(t.n,-1);\n    for(int v:path){auto it=std::lower_bound(tails.begin(),tails.end(),value[v],[&](int\
    \ u,std::int64_t x){return value[u]<x;});if(it!=tails.begin())from[v]=*(it-1);\n\
    \        if(it==tails.end())tails.push_back(v);else *it=v;}\n    std::vector<int>\
    \ result;for(int v=tails.back();v>=0;v=from[v])result.push_back(v);std::reverse(result.begin(),result.end());return\
    \ result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MostIncreasingTourStops.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MostIncreasingTourStops.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <tuple>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> most_increasing_tour_stops(const std::vector<int>&\
    \ p,const std::vector<std::int64_t>& value){\n    using namespace transport_detail;Tree\
    \ t(p);check(value.size()==p.size());int best=0,source=0,last=0;std::vector<std::vector<int>>\
    \ g(t.n);\n    for(int v=0;v<t.n;++v)if(p[v]>=0){g[v].push_back(p[v]);g[p[v]].push_back(v);}\n\
    \    for(int s=0;s<t.n;++s){std::vector<std::int64_t> tails;using Frame=std::tuple<int,int,bool,int,std::int64_t>;std::vector<Frame>\
    \ st{{s,-1,false,0,0}};\n        while(!st.empty()){auto[v,par,exit,i,old]=st.back();st.pop_back();if(exit){if(i<0)tails.pop_back();else\
    \ tails[i]=old;continue;}\n            auto it=std::lower_bound(tails.begin(),tails.end(),value[v]);if(it==tails.end()){tails.push_back(value[v]);st.emplace_back(v,par,true,-1,0);}\n\
    \            else{st.emplace_back(v,par,true,static_cast<int>(it-tails.begin()),*it);*it=value[v];}\n\
    \            if(size(tails.size())>best){best=size(tails.size());source=s;last=v;}\n\
    \            for(int u:g[v])if(u!=par)st.emplace_back(u,v,false,0,0);}}\n    std::vector<int>\
    \ prev(t.n,-1),q{source},path;prev[source]=source;for(std::size_t i=0;i<q.size();++i)for(int\
    \ u:g[q[i]])if(prev[u]<0){prev[u]=q[i];q.push_back(u);}\n    for(int v=last;;v=prev[v]){path.push_back(v);if(v==source)break;}std::reverse(path.begin(),path.end());std::vector<int>\
    \ tails,from(t.n,-1);\n    for(int v:path){auto it=std::lower_bound(tails.begin(),tails.end(),value[v],[&](int\
    \ u,std::int64_t x){return value[u]<x;});if(it!=tails.begin())from[v]=*(it-1);\n\
    \        if(it==tails.end())tails.push_back(v);else *it=v;}\n    std::vector<int>\
    \ result;for(int v=tails.back();v>=0;v=from[v])result.push_back(v);std::reverse(result.begin(),result.end());return\
    \ result;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MostIncreasingTourStops.hpp
  requiredBy:
  - tests/sequence_transport/official2_25.cpp
  - tests/sequence_transport/batch2_25.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MostIncreasingTourStops.hpp
layout: document
title: "\u4E00\u672C\u9053\u306E\u9014\u4E2D\u3092\u98DB\u3070\u3057\u3066\u6607\u9806\
  \u306B\u7ACB\u3061\u5BC4\u308B\u6700\u5927\u99C5\u6570"
---

## 問題

各駅に値のある木で一本の有向き単純路を選び、その上で任意に駅を飛ばして立ち寄る。訪問値が狭義昇順になる最大件数と訪問駅列を求める。

## API

`most_increasing_tour_stops(parent,value)`。木上の路は任意の向きで選べる。駅値は符号付き 64 bit、等しい値は連続採用できない。

## 計算量

時間 $O(N^2\log N)$、空間 $O(N)$。

## なぜ正しいか

各駅を始点にして木を深さ優先でたどる。現在の道に対する LIS の末尾最小値列を一点更新し、帰りがけに復元すれば、その始点からの全ての単純路を調べられる。最長を達成した始終点の道だけをもう一度走査して、各更新の前駆をたどる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MostIncreasingTourStops.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=most_increasing_tour_stops({-1,0,1},{4,2,1});
    assert((q==std::vector<int>{2,1,0}));
}
~~~
{% endraw %}
