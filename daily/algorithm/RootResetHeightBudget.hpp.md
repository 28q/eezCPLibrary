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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RootResetHeightBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootResetHeightBudget.hpp
  bundledCode: "#line 2 \"daily/algorithm/RootResetHeightBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RootResetHeightBudget.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RootResetHeightBudget.hpp\"\
    \n\nnamespace eez::daily {\nstruct RootResetPlan{int height;std::vector<int> reset;};\n\
    inline RootResetPlan root_reset_height_budget(const std::vector<int>& p,int k){\n\
    \    using namespace transport_detail;Tree t(p);check(k>=0);if(t.n==1)return {0,{}};\n\
    \    auto cut=[&](int cap){std::vector<int> h(t.n),reset;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(v==t.root)break;\n            if(p[v]!=t.root && h[v]==cap-1)reset.push_back(v);else\
    \ h[p[v]]=std::max(h[p[v]],h[v]+1);\n        }\n        return reset;\n    };\n\
    \    int l=1,h=t.n-1;while(l<h){int mid=l+(h-l)/2;if(size(cut(mid).size())<=k)h=mid;else\
    \ l=mid+1;}\n    return {l,cut(l)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootResetHeightBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RootResetHeightBudget.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct RootResetPlan{int\
    \ height;std::vector<int> reset;};\ninline RootResetPlan root_reset_height_budget(const\
    \ std::vector<int>& p,int k){\n    using namespace transport_detail;Tree t(p);check(k>=0);if(t.n==1)return\
    \ {0,{}};\n    auto cut=[&](int cap){std::vector<int> h(t.n),reset;\n        for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(v==t.root)break;\n\
    \            if(p[v]!=t.root && h[v]==cap-1)reset.push_back(v);else h[p[v]]=std::max(h[p[v]],h[v]+1);\n\
    \        }\n        return reset;\n    };\n    int l=1,h=t.n-1;while(l<h){int\
    \ mid=l+(h-l)/2;if(size(cut(mid).size())<=k)h=mid;else l=mid+1;}\n    return {l,cut(l)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RootResetHeightBudget.hpp
  requiredBy:
  - tests/sequence_transport/batch2_16.cpp
  - tests/sequence_transport/official2_16.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RootResetHeightBudget.hpp
layout: document
title: "\u89AA\u3092\u6839\u306B\u5909\u66F4\u3059\u308B\u56DE\u6570\u5236\u9650\u4ED8\
  \u304D\u6728\u306E\u9AD8\u3055\u6700\u5C0F\u5316"
---

## 問題

根付き木で高々 K 個の辺の親側を根に付け替える。可能な最小高さと、その操作を行う頂点を求める。

## API

`root_reset_height_budget(parent, k)` は `{height, reset}`。高さは根から最深頂点までの辺数、`k>=0`。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

高さ上限 $H$ を固定。子から残った最深頂点との距離が $H-1$ に達する非根直下の頂点では、その部分木内に少なくとも一回の付け替えが要る。そこで現頂点を根直下にすると全子孫を救え、同じ枝のより下での付け替え以上に有利。最深側から確定した最少手数を用い、達成可能な最小高さを二分探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RootResetHeightBudget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=root_reset_height_budget({-1,0,1,2,3},1);
    assert(r.height==2 && r.reset.size()==1);
}
~~~
{% endraw %}
