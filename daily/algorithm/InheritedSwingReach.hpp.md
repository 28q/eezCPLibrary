---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_30.cpp
    title: tests/sequence_transport/batch2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_30.cpp
    title: tests/sequence_transport/official2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/InheritedSwingReach.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InheritedSwingReach.hpp
  bundledCode: "#line 2 \"daily/algorithm/InheritedSwingReach.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InheritedSwingReach.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/InheritedSwingReach.hpp\"\
    \n#include <deque>\n#include <utility>\n\nnamespace eez::daily {\nstruct InheritedSwingReach\
    \ {\n    using U=std::uint64_t;using Support=std::pair<U,U>;\n    static bool\
    \ reaches(std::span<const Support> a,U goal){\n        using transport_detail::check;check(!a.empty()&&a[0].second>=a[0].first);\n\
    \        U prev=0;for(auto[x,l]:a){check(x>prev&&l>0&&x<goal);prev=x;}\n     \
    \   std::deque<Support> q;for(std::size_t i=0;i<a.size();++i){auto[x,l]=a[i];U\
    \ reach=x;\n            if(i){while(!q.empty()&&x-q.front().first>q.front().second)q.pop_front();if(q.empty())return\
    \ false;\n                reach=std::min(l,x-q.front().first);}\n            if(goal-x<=reach)return\
    \ true;\n            q.emplace_back(x,reach);\n        }\n        return false;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InheritedSwingReach.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/InheritedSwingReach.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <deque>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct InheritedSwingReach {\n    using U=std::uint64_t;using\
    \ Support=std::pair<U,U>;\n    static bool reaches(std::span<const Support> a,U\
    \ goal){\n        using transport_detail::check;check(!a.empty()&&a[0].second>=a[0].first);\n\
    \        U prev=0;for(auto[x,l]:a){check(x>prev&&l>0&&x<goal);prev=x;}\n     \
    \   std::deque<Support> q;for(std::size_t i=0;i<a.size();++i){auto[x,l]=a[i];U\
    \ reach=x;\n            if(i){while(!q.empty()&&x-q.front().first>q.front().second)q.pop_front();if(q.empty())return\
    \ false;\n                reach=std::min(l,x-q.front().first);}\n            if(goal-x<=reach)return\
    \ true;\n            q.emplace_back(x,reach);\n        }\n        return false;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/InheritedSwingReach.hpp
  requiredBy:
  - tests/sequence_transport/batch2_30.cpp
  - tests/sequence_transport/official2_30.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/InheritedSwingReach.hpp
layout: document
title: "\u524D\u56DE\u306E\u4F4D\u7F6E\u5DEE\u3067\u6B21\u9077\u79FB\u5E45\u304C\u5236\
  \u7D04\u3055\u308C\u308B\u4E00\u6B21\u5143\u5230\u9054\u6027"
---

## 問題

昇順の支点座標と各長さが与えられる。最初の支点からその座標だけ進め、支点 $i$ から届く先の $j$ での次の移動幅は長さと座標差の小さい方とする。指定終点に到達できるか求める。

## API

`reaches(supports, goal)` は、正で狭義昇順の `(座標, 長さ)` と、最後の支点より先の終点に対する到達可否。最初の長さはその座標以上とする。座標・長さ・終点はいずれも `uint64_t`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

支点 $j$ に届く先行支点のうち最も左のものが、長さ制限を加えても最大の可動幅を渡す。到達済み支点を順に並べ、現在位置に届かなくなった先頭を除く。それらは今後さらに右の支点にも届かないため捨ててよい。座標に幅を加算せず差を比較し、最大座標付近でも桁あふれしない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/InheritedSwingReach.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<InheritedSwingReach::Support> v{{4,9},{7,6},{10,3}};
    assert(InheritedSwingReach::reaches(v,13));
}
~~~
{% endraw %}
