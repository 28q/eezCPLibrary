---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_41.cpp
    title: tests/sequence_transport/batch2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_41.cpp
    title: tests/sequence_transport/official2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSubtreeClearanceRounds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformSubtreeClearanceRounds.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformSubtreeClearanceRounds.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSubtreeClearanceRounds.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/UniformSubtreeClearanceRounds.hpp\"\
    \n\nnamespace eez::daily {\nstruct UniformSubtreeClearanceRounds {\n    static\
    \ long double expected(const std::vector<int>& p){transport_detail::Tree t(p);long\
    \ double a=0,c=0;\n        for(int d:t.depth){long double y=1/(1.L+d)-c,z=a+y;c=(z-a)-y;a=z;}return\
    \ a;}\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformSubtreeClearanceRounds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSubtreeClearanceRounds.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct UniformSubtreeClearanceRounds\
    \ {\n    static long double expected(const std::vector<int>& p){transport_detail::Tree\
    \ t(p);long double a=0,c=0;\n        for(int d:t.depth){long double y=1/(1.L+d)-c,z=a+y;c=(z-a)-y;a=z;}return\
    \ a;}\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/UniformSubtreeClearanceRounds.hpp
  requiredBy:
  - tests/sequence_transport/batch2_41.cpp
  - tests/sequence_transport/official2_41.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformSubtreeClearanceRounds.hpp
layout: document
title: "\u6B8B\u5B58\u9802\u70B9\u3092\u4E00\u69D8\u306B\u9078\u3093\u3067\u90E8\u5206\
  \u6728\u3092\u524A\u9664\u3059\u308B\u5168\u524A\u9664\u306E\u671F\u5F85\u64CD\u4F5C\
  \u6570"
---

## 問題

残る駅を一様に一つ選び、その駅以下を全部取り除く。全駅を取り除くまでの操作回数の期待値を求める。

## API

`expected(parent)`。根だけ −1 の親配列から長倍精度で返す。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

ランダム順列を走査し、まだ消されていない駅だけを選ぶと同じ分布になる。ある駅が明示的に選ばれるのは自身と祖先のうちで最初に現れた場合だけなので、確率は $1/(\mathrm{depth}+1)$。線形性で和を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformSubtreeClearanceRounds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(UniformSubtreeClearanceRounds::expected({-1,0,0})==2);
}
~~~
{% endraw %}
