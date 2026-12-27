---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_16.cpp
    title: tests/sequence_transport/batch2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_16.cpp
    title: tests/sequence_transport/official2_16.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LargestSmallestCutRegion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestSmallestCutRegion.hpp
  bundledCode: "#line 2 \"daily/algorithm/LargestSmallestCutRegion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestSmallestCutRegion.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LargestSmallestCutRegion.hpp\"\
    \n\nnamespace eez::daily {\nstruct SizedRoadRegionPlan{int minimum_size;std::vector<int>\
    \ cut_child;};\ninline SizedRoadRegionPlan largest_smallest_cut_region(const std::vector<int>&\
    \ p,int k){\n    using namespace transport_detail;Tree t(p);check(k>=0 && k<t.n);\n\
    \    auto parts=[&](int floor,std::vector<int>*cuts){std::vector<int> sz(t.n,1);int\
    \ total=0;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(sz[v]>=floor){++total;\n                if(cuts && v!=t.root && size(cuts->size())<k)cuts->push_back(v);}\n\
    \            else if(v!=t.root)sz[p[v]]+=sz[v];}\n        return total;\n    };\n\
    \    int l=1,h=t.n/(k+1);while(l<h){int d=h-l,mid=l+d/2+d%2;if(parts(mid,nullptr)>k)l=mid;else\
    \ h=mid-1;}\n    std::vector<int> cuts;parts(l,&cuts);return {l,cuts};\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestSmallestCutRegion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LargestSmallestCutRegion.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct SizedRoadRegionPlan{int\
    \ minimum_size;std::vector<int> cut_child;};\ninline SizedRoadRegionPlan largest_smallest_cut_region(const\
    \ std::vector<int>& p,int k){\n    using namespace transport_detail;Tree t(p);check(k>=0\
    \ && k<t.n);\n    auto parts=[&](int floor,std::vector<int>*cuts){std::vector<int>\
    \ sz(t.n,1);int total=0;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(sz[v]>=floor){++total;\n                if(cuts && v!=t.root && size(cuts->size())<k)cuts->push_back(v);}\n\
    \            else if(v!=t.root)sz[p[v]]+=sz[v];}\n        return total;\n    };\n\
    \    int l=1,h=t.n/(k+1);while(l<h){int d=h-l,mid=l+d/2+d%2;if(parts(mid,nullptr)>k)l=mid;else\
    \ h=mid-1;}\n    std::vector<int> cuts;parts(l,&cuts);return {l,cuts};\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LargestSmallestCutRegion.hpp
  requiredBy:
  - tests/sequence_transport/batch2_16.cpp
  - tests/sequence_transport/official2_16.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LargestSmallestCutRegion.hpp
layout: document
title: "\u6307\u5B9A\u672C\u6570\u306E\u5207\u65AD\u5F8C\u306E\u6700\u5C0F\u533A\u57DF\
  \u30B5\u30A4\u30BA\u3092\u6700\u5927\u5316"
---

## 問題

木でちょうど K 本の道路を外す。残った区域のうち最小の頂点数を最大化する。

## API

`largest_smallest_cut_region(parent, k)` は `{minimum_size, cut_child}` を返す。`cut_child` の各頂点とその親の間を切る。$0\le K<N$。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

大きさ下限を固定し、子から残った頂点をまとめ、初めて下限に届いた部分木を一つ確定する。ここで確定しても、どの分割でもその部分木と外部を結ぶ区域は高々一つであり、達成できる区域数を減らさない。必要数以上なら余分な切断を戻せる。後順で先頭の $K$ 本だけを残せば、それらに含まれないもう一つの確定区域が根側に残る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LargestSmallestCutRegion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto s=largest_smallest_cut_region({-1,0,1,2,3},1);
    assert(s.minimum_size==2 && s.cut_child.size()==1);
}
~~~
{% endraw %}
