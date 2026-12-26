---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_10.cpp
    title: tests/sequence_transport/batch2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_10.cpp
    title: tests/sequence_transport/official2_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEdgePathDelegation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEdgePathDelegation.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualEdgePathDelegation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEdgePathDelegation.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/EqualEdgePathDelegation.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<bool> equal_edge_path_delegation(const\
    \ std::vector<int>&parent){\n    using namespace transport_detail;if(parent.empty())return\
    \ {};Tree t(parent);std::vector<bool>ok(t.n);\n    std::vector<int>extra(t.n),freq(t.n);for(int\
    \ k=1;k<t.n;++k){if((t.n-1)%k)continue;\n        bool good=true;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it,unpaired=0,value=0;\n            for(int w:t.child[v]){int x=extra[w]+1;if(x==k)continue;\n\
    \                if(freq[k-x]){--freq[k-x];--unpaired;value^=k-x;}else{++freq[x];++unpaired;value^=x;}}\n\
    \            for(int w:t.child[v]){int x=extra[w]+1;if(x<k)freq[x]=0;}\n     \
    \       if(unpaired>1||(v==t.root&&unpaired)){good=false;break;}extra[v]=unpaired?value:0;}\n\
    \        ok[k]=good;}\n    return ok;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEdgePathDelegation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEdgePathDelegation.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::vector<bool>\
    \ equal_edge_path_delegation(const std::vector<int>&parent){\n    using namespace\
    \ transport_detail;if(parent.empty())return {};Tree t(parent);std::vector<bool>ok(t.n);\n\
    \    std::vector<int>extra(t.n),freq(t.n);for(int k=1;k<t.n;++k){if((t.n-1)%k)continue;\n\
    \        bool good=true;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it,unpaired=0,value=0;\n            for(int w:t.child[v]){int x=extra[w]+1;if(x==k)continue;\n\
    \                if(freq[k-x]){--freq[k-x];--unpaired;value^=k-x;}else{++freq[x];++unpaired;value^=x;}}\n\
    \            for(int w:t.child[v]){int x=extra[w]+1;if(x<k)freq[x]=0;}\n     \
    \       if(unpaired>1||(v==t.root&&unpaired)){good=false;break;}extra[v]=unpaired?value:0;}\n\
    \        ok[k]=good;}\n    return ok;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EqualEdgePathDelegation.hpp
  requiredBy:
  - tests/sequence_transport/batch2_10.cpp
  - tests/sequence_transport/official2_10.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualEdgePathDelegation.hpp
layout: document
title: "\u6728\u306E\u5168\u9053\u8DEF\u3092\u540C\u3058\u8FBA\u6570\u306E\u5358\u7D14\
  \u8DEF\u3078\u5206\u62C5\u3067\u304D\u308B\u9577\u3055\u3092\u5217\u6319\u3059\u308B"
---

## 問題

木の辺すべてを重なりなく同じ長さの単純路に分けられるか、各長さについて答える。頂点の共有はよい。

## API

`equal_edge_path_delegation(parent)` は $N$ 要素を返し、添字 $k$ は長さ $k$ の分担可否。添字 0 は常に偽。空木は空列。異なる単純路が頂点を共有することは許す。

## 計算量

$N$ 頂点に対し時間 $O(N\,\tau(N-1))$、空間 $O(N)$。$\tau$ は約数個数（$N\le1$ は定数時間）。

## なぜ正しいか

候補長は総辺数 $N-1$ の約数。部分木と外の境界には親辺が一本しかないため、完了しない枝は高々一本で、その長さは部分木内辺数を $k$ で割った余りに決まる。帰りがけに子から来た枝を一辺伸ばし、長さ $k$ は確定、それ以外は長さの和が $k$ の組を作る。同じ長さは交換可能で、余りが二本以上なら失敗。根で余りがなければ成功である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EqualEdgePathDelegation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=equal_edge_path_delegation({-1,0,0,0});
    assert((r==std::vector<bool>{false,true,false,false}));
}
~~~
{% endraw %}
