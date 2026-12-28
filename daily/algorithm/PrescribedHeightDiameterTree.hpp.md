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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedHeightDiameterTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedHeightDiameterTree.hpp
  bundledCode: "#line 2 \"daily/algorithm/PrescribedHeightDiameterTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedHeightDiameterTree.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/PrescribedHeightDiameterTree.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct PrescribedHeightDiameterTree\
    \ {\n    static std::optional<std::vector<int>> build(int n,int d,int h) {\n \
    \       transport_detail::check(n>0&&h>=0&&d>=0);\n        if(n==1){if(d==0&&h==0)return\
    \ std::vector<int>{-1};return std::nullopt;}\n        if(!h||h>d||d>=n||d-h>h||(d==1&&n>2))return\
    \ std::nullopt;\n        std::vector<int> p(n,d>h?0:1);p[0]=-1;\n        for(int\
    \ i=1;i<=h;++i)p[i]=i-1;\n        for(int i=h+1;i<=d;++i)p[i]=(i==h+1?0:i-1);\n\
    \        return p;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedHeightDiameterTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedHeightDiameterTree.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct PrescribedHeightDiameterTree {\n    static std::optional<std::vector<int>>\
    \ build(int n,int d,int h) {\n        transport_detail::check(n>0&&h>=0&&d>=0);\n\
    \        if(n==1){if(d==0&&h==0)return std::vector<int>{-1};return std::nullopt;}\n\
    \        if(!h||h>d||d>=n||d-h>h||(d==1&&n>2))return std::nullopt;\n        std::vector<int>\
    \ p(n,d>h?0:1);p[0]=-1;\n        for(int i=1;i<=h;++i)p[i]=i-1;\n        for(int\
    \ i=h+1;i<=d;++i)p[i]=(i==h+1?0:i-1);\n        return p;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PrescribedHeightDiameterTree.hpp
  requiredBy:
  - tests/sequence_transport/batch2_44.cpp
  - tests/sequence_transport/official2_44.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrescribedHeightDiameterTree.hpp
layout: document
title: "\u6307\u5B9A\u306E\u9AD8\u3055\u3068\u76F4\u5F84\u3092\u6301\u3064\u6728\u306E\
  \u69CB\u6210"
---

## 問題

頂点数・根からの最大距離・木の直径が与えられる。すべてを満たす無重み木を一つ構成する。

## API

`build(n,d,h)` は辺数で測った直径 `d`、根の高さ `h` を実現する木を返す。

## 計算量

時間・空間ともに \(O(N)\)。

## なぜ正しいか

根から長さ \(h\) と \(d-h\) の二本の腕を作る。二本目があれば余った葉を根に、一本だけなら腕の最初の頂点に付ける。高さ・直径とも増えない。逆に高さは直径以下、直径は高さの二倍以下で、直径1の木には二頂点しかない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PrescribedHeightDiameterTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=PrescribedHeightDiameterTree::build(5,3,2);
    assert(p && p->size()==5);
}
~~~
{% endraw %}
