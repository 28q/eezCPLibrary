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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EvenDegreeTreeErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenDegreeTreeErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/EvenDegreeTreeErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EvenDegreeTreeErasure.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/EvenDegreeTreeErasure.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct EvenDegreeTreeErasure\
    \ {\n    static std::optional<std::vector<int>> order(const std::vector<int>&p){\n\
    \        transport_detail::Tree t(p);if(t.n%2==0)return std::nullopt;\n      \
    \  std::vector<bool>gone(t.n);std::vector<int>out,stack;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;\n            int deg=(p[v]>=0);for(int w:t.child[v])deg+=!gone[w];\n\
    \            if(deg%2==0){stack.push_back(v);while(!stack.empty()){int u=stack.back();stack.pop_back();gone[u]=true;out.push_back(u);\n\
    \                for(int w:t.child[u])if(!gone[w])stack.push_back(w);}}\n    \
    \    }\n        return out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenDegreeTreeErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EvenDegreeTreeErasure.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct EvenDegreeTreeErasure {\n    static std::optional<std::vector<int>>\
    \ order(const std::vector<int>&p){\n        transport_detail::Tree t(p);if(t.n%2==0)return\
    \ std::nullopt;\n        std::vector<bool>gone(t.n);std::vector<int>out,stack;\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;\n  \
    \          int deg=(p[v]>=0);for(int w:t.child[v])deg+=!gone[w];\n           \
    \ if(deg%2==0){stack.push_back(v);while(!stack.empty()){int u=stack.back();stack.pop_back();gone[u]=true;out.push_back(u);\n\
    \                for(int w:t.child[u])if(!gone[w])stack.push_back(w);}}\n    \
    \    }\n        return out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EvenDegreeTreeErasure.hpp
  requiredBy:
  - tests/sequence_transport/batch2_44.cpp
  - tests/sequence_transport/official2_44.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EvenDegreeTreeErasure.hpp
layout: document
title: "\u73FE\u5728\u6B21\u6570\u304C\u5076\u6570\u306E\u9802\u70B9\u3060\u3051\u3092\
  \u6D88\u3059\u5168\u524A\u9664\u9806"
---

## 問題

木から現在次数の偶数な頂点を一つずつ、その接続辺ごと削除する。全頂点を消す順序または不可能を求める。

## API

`order(parent)` は現在次数が偶数の頂点だけを順に消す。返値は0始まりの頂点列。

## 計算量

時間・空間ともに \(O(N)\)。

## なぜ正しいか

残した子部分木の全頂点は親との辺を含めて奇数次数である。親側を切り離せば根だけ偶数になるので、上から順に全削除できる。これを子から処理し、現在の根の次数が偶数ならその部分木を取り除く。偶数次数だけで消すなら消えた辺数も偶数であり、\(N\) は奇数が必要。未削除の根以外は奇数次数で、削除した非根部分木は偶数頂点なので、奇数サイズの木の最後の根は偶数次数になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EvenDegreeTreeErasure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=EvenDegreeTreeErasure::order({-1,0,0});
    assert(q && q->front()==0 && q->size()==3);
}
~~~
{% endraw %}
