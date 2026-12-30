---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_44.cpp
    title: tests/sequence_transport/batch2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_44.cpp
    title: tests/sequence_transport/official2_44.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualThirdsTreeCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualThirdsTreeCuts.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualThirdsTreeCuts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualThirdsTreeCuts.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/EqualThirdsTreeCuts.hpp\"\
    \n#include <optional>\n#include <utility>\n#include <numeric>\n\nnamespace eez::daily\
    \ {\nstruct EqualThirdsTreeCuts {\n    static std::optional<std::pair<int,int>>\
    \ choose(const std::vector<int>& p,const std::vector<std::int32_t>& w){\n    \
    \    transport_detail::Tree t(p);transport_detail::check(p.size()==w.size());\n\
    \        std::int64_t all=std::accumulate(w.begin(),w.end(),std::int64_t(0));\n\
    \        if(all%3)return std::nullopt;\n        std::vector<std::int64_t>a(w.begin(),w.end());int\
    \ first=-1;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(p[v]<0)break;\n            if(a[v]==all/3){if(first>=0)return std::pair{first,v};first=v;}else\
    \ a[p[v]]+=a[v];\n        }\n        return std::nullopt;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualThirdsTreeCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualThirdsTreeCuts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    #include <numeric>\n\nnamespace eez::daily {\nstruct EqualThirdsTreeCuts {\n \
    \   static std::optional<std::pair<int,int>> choose(const std::vector<int>& p,const\
    \ std::vector<std::int32_t>& w){\n        transport_detail::Tree t(p);transport_detail::check(p.size()==w.size());\n\
    \        std::int64_t all=std::accumulate(w.begin(),w.end(),std::int64_t(0));\n\
    \        if(all%3)return std::nullopt;\n        std::vector<std::int64_t>a(w.begin(),w.end());int\
    \ first=-1;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(p[v]<0)break;\n            if(a[v]==all/3){if(first>=0)return std::pair{first,v};first=v;}else\
    \ a[p[v]]+=a[v];\n        }\n        return std::nullopt;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EqualThirdsTreeCuts.hpp
  requiredBy:
  - tests/sequence_transport/batch2_44.cpp
  - tests/sequence_transport/official2_44.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualThirdsTreeCuts.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D\u9802\u70B9\u91CD\u307F\u306E\u6728\u3092\u7B49\u91CD\
  \u307F\u4E09\u6210\u5206\u3078\u5207\u65AD\u3059\u308B\u4E8C\u8FBA"
---

## 問題

頂点荷重付き木で二辺を取り除く。三成分の荷重和が等しくなる切断辺を求める。

## API

`choose(parent,weight)` は親 −1 の根を持つ木と符号付き32ビット荷重を受け取る。返値は根でない0始まりの頂点の組。

## 計算量

時間・空間ともに \(O(N)\)。

## なぜ正しいか

全荷重の三分の一を \(T\) とする。葉側から未切断の残量が \(T\) になった部分木を切る。二切断の解が互いに素なら各解部分木で少なくとも一回、入れ子なら内側で一回、外側の総和 \(2T\) から一回分を除いた残りでもう一回切れる。別の場所で先に二回切れればそれ自体が解である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EqualThirdsTreeCuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=EqualThirdsTreeCuts::choose({-1,0,1},{2,2,2});
    assert(z && z->first!=z->second);
}
~~~
{% endraw %}
