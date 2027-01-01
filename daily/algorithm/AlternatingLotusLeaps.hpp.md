---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_06.cpp
    title: tests/sequence_transport/batch2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_06.cpp
    title: tests/sequence_transport/official2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingLotusLeaps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingLotusLeaps.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingLotusLeaps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingLotusLeaps.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AlternatingLotusLeaps.hpp\"\
    \n\nnamespace eez::daily {\nstruct LotusLeaps{std::int64_t score;int forward,backward;};\n\
    inline LotusLeaps alternating_lotus_leaps(std::span<const std::int32_t>score){\n\
    \    using namespace transport_detail;int n=size(score.size());check(n>=2);int\
    \ z=n-1;LotusLeaps ans{0,z,1};\n    for(int c=1;c<z;++c){int cap=(z-1)/c-1;if(z%c==0)cap=std::min(cap,(z/c-1)/2);std::int64_t\
    \ sum=0;\n        for(int k=1;k<=cap;++k){int off=k*c;sum+=std::int64_t(score[off])+score[z-off];if(sum>ans.score)ans={sum,z-off,z-off-c};}}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingLotusLeaps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingLotusLeaps.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct LotusLeaps{std::int64_t\
    \ score;int forward,backward;};\ninline LotusLeaps alternating_lotus_leaps(std::span<const\
    \ std::int32_t>score){\n    using namespace transport_detail;int n=size(score.size());check(n>=2);int\
    \ z=n-1;LotusLeaps ans{0,z,1};\n    for(int c=1;c<z;++c){int cap=(z-1)/c-1;if(z%c==0)cap=std::min(cap,(z/c-1)/2);std::int64_t\
    \ sum=0;\n        for(int k=1;k<=cap;++k){int off=k*c;sum+=std::int64_t(score[off])+score[z-off];if(sum>ans.score)ans={sum,z-off,z-off-c};}}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AlternatingLotusLeaps.hpp
  requiredBy:
  - tests/sequence_transport/official2_06.cpp
  - tests/sequence_transport/batch2_06.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingLotusLeaps.hpp
layout: document
title: "\u56FA\u5B9A\u306E\u524D\u9032\u30FB\u5F8C\u9000\u5E45\u306E\u4EA4\u4E92\u79FB\
  \u52D5\u306B\u3088\u308B\u4E00\u6B21\u5143\u5230\u9054\u8DEF\u306E\u6700\u5927\u5F97\
  \u70B9"
---

## 問題

沈む足場が並ぶ直線上で、初めに前後の跳躍幅を選び、交互に跳んで終点に到達するときの最大得点。

## API

`alternating_lotus_leaps(score)` は `LotusLeaps{score,forward,backward}` を返す。最低 2 枚、各得点は `int32_t`。始点・終点の得点は加えない。前後幅を固定して一度でも同じ足場・範囲外に降りる経路は不可。

## 計算量

時間 $O(N\log N)$、空間 $O(1)$。

## なぜ正しいか

一往復の純前進を $c=A-B$ とする。初回で終点に直行しない成功経路では $c>0$ で、$k$ 往復後の前進着地で終了する。このとき踏んだ中間位置は $jc,N-1-jc$（$1\le j\le k$）、$A=N-1-kc,B=A-c>0$。二列が重なるのは $c$ が $N-1$ を割り、$2k\ge(N-1)/c$ のときだけ。各 $c$ で条件内の部分和を追加更新する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingLotusLeaps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{0,4,2,8,0};auto r=alternating_lotus_leaps(a);
    assert(r.score==12 && r.forward==3 && r.backward==2);
}
~~~
{% endraw %}
