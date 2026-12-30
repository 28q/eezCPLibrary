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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RootPathOneOmissionGcd.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootPathOneOmissionGcd.hpp
  bundledCode: "#line 2 \"daily/algorithm/RootPathOneOmissionGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RootPathOneOmissionGcd.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RootPathOneOmissionGcd.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\nstruct RootPathOneOmissionGcd\
    \ {\n    using U=std::uint32_t;\n    static std::vector<U> maximum(const std::vector<int>&p,const\
    \ std::vector<U>&a){\n        transport_detail::Tree t(p);transport_detail::check(a.size()==p.size());for(U\
    \ x:a)transport_detail::check(x>0);\n        U root=a[t.root];std::vector<U>d,ans(t.n);\n\
    \        for(U k=1;k<=root/k;++k)if(root%k==0){d.push_back(k);if(k!=root/k)d.push_back(root/k);}\n\
    \        for(int v:t.order)if(v!=t.root)ans[v]=std::gcd(ans[p[v]],a[v]);\n   \
    \     std::vector<unsigned char> bad(t.n);\n        for(U k:d)for(int v:t.order){int\
    \ x=(v==t.root?0:bad[p[v]])+(a[v]%k!=0);bad[v]=static_cast<unsigned char>(std::min(x,2));if(x<=1)ans[v]=std::max(ans[v],k);}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootPathOneOmissionGcd.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RootPathOneOmissionGcd.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n\nnamespace eez::daily\
    \ {\nstruct RootPathOneOmissionGcd {\n    using U=std::uint32_t;\n    static std::vector<U>\
    \ maximum(const std::vector<int>&p,const std::vector<U>&a){\n        transport_detail::Tree\
    \ t(p);transport_detail::check(a.size()==p.size());for(U x:a)transport_detail::check(x>0);\n\
    \        U root=a[t.root];std::vector<U>d,ans(t.n);\n        for(U k=1;k<=root/k;++k)if(root%k==0){d.push_back(k);if(k!=root/k)d.push_back(root/k);}\n\
    \        for(int v:t.order)if(v!=t.root)ans[v]=std::gcd(ans[p[v]],a[v]);\n   \
    \     std::vector<unsigned char> bad(t.n);\n        for(U k:d)for(int v:t.order){int\
    \ x=(v==t.root?0:bad[p[v]])+(a[v]%k!=0);bad[v]=static_cast<unsigned char>(std::min(x,2));if(x<=1)ans[v]=std::max(ans[v],k);}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RootPathOneOmissionGcd.hpp
  requiredBy:
  - tests/sequence_transport/batch2_44.cpp
  - tests/sequence_transport/official2_44.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RootPathOneOmissionGcd.hpp
layout: document
title: "\u6839\u30D1\u30B9\u304B\u3089\u9AD8\u3005\u4E00\u9802\u70B9\u3092\u9664\u304F\
  \ GCD \u306E\u6700\u5927\u5024"
---

## 問題

各頂点に正整数がある。根から各頂点までの道上で高々一値を除いた最大の総 GCD を求める。

## API

`maximum(parent,labels)` は正の32ビットラベルを受け取る。除かない選択も許す。

## 計算量

根の値 \(A\) の約数の個数を \(D\)、最大ラベルを \(V\) として時間 \(O(\sqrt A+N(D+\log V))\)、空間 \(O(N+D)\)。

## なぜ正しいか

根を除く場合は残りの道のGCDを親から更新する。根を残す場合、答えの候補は根の約数に限られる。各約数で割れない道上の値が一つ以下なら、その値を除いて達成できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RootPathOneOmissionGcd.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto v=RootPathOneOmissionGcd::maximum({-1,0,1},{6,10,15});
    assert(v[2]==5);
}
~~~
{% endraw %}
