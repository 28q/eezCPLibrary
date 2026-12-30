---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch10.cpp
    title: tests/sequence_transport/batch10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TrainSpeedEnvelope.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TrainSpeedEnvelope.hpp
  bundledCode: "#line 2 \"daily/algorithm/TrainSpeedEnvelope.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TrainSpeedEnvelope.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TrainSpeedEnvelope.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/TrainSpeedEnvelope.hpp\"\
    \nnamespace eez::daily {\n// Unit acceleration magnitude, piecewise constant caps,\
    \ start and finish at rest. Returns 4*maximum\n// distance.\ninline std::uint64_t\
    \ train_speed_envelope(std::span<const std::uint32_t> duration,\n            \
    \                              std::span<const std::uint32_t> cap) {\n    using\
    \ namespace transport_detail;\n    check(duration.size() == cap.size());\n   \
    \ int n = size(cap.size());\n    std::vector<U> b(std::size_t(n) + 1);\n    for\
    \ (int i = 0; i < n; ++i) {\n        check(duration[i] > 0 && duration[i] <= 1000000000u\
    \ && cap[i] <= 1000000000u);\n        if (i)\n            b[i] = std::min(cap[i\
    \ - 1], cap[i]);\n    }\n    for (int i = 0; i < n; ++i)\n        b[i + 1] = std::min(b[i\
    \ + 1], b[i] + duration[i]);\n    for (int i = n; i-- > 0;)\n        b[i] = std::min(b[i],\
    \ b[i + 1] + duration[i]);\n    U ans = 0;\n    for (int i = 0; i < n; ++i) {\n\
    \        U h = std::min(2 * U(cap[i]), b[i] + b[i + 1] + duration[i]), up = h\
    \ - 2 * b[i],\n          dn = h - 2 * b[i + 1];\n        U eight = 4 * h * duration[i]\
    \ - up * up - dn * dn;\n        ans = add(ans, eight / 2);\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TrainSpeedEnvelope.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TrainSpeedEnvelope.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\n// Unit acceleration\
    \ magnitude, piecewise constant caps, start and finish at rest. Returns 4*maximum\n\
    // distance.\ninline std::uint64_t train_speed_envelope(std::span<const std::uint32_t>\
    \ duration,\n                                          std::span<const std::uint32_t>\
    \ cap) {\n    using namespace transport_detail;\n    check(duration.size() ==\
    \ cap.size());\n    int n = size(cap.size());\n    std::vector<U> b(std::size_t(n)\
    \ + 1);\n    for (int i = 0; i < n; ++i) {\n        check(duration[i] > 0 && duration[i]\
    \ <= 1000000000u && cap[i] <= 1000000000u);\n        if (i)\n            b[i]\
    \ = std::min(cap[i - 1], cap[i]);\n    }\n    for (int i = 0; i < n; ++i)\n  \
    \      b[i + 1] = std::min(b[i + 1], b[i] + duration[i]);\n    for (int i = n;\
    \ i-- > 0;)\n        b[i] = std::min(b[i], b[i + 1] + duration[i]);\n    U ans\
    \ = 0;\n    for (int i = 0; i < n; ++i) {\n        U h = std::min(2 * U(cap[i]),\
    \ b[i] + b[i + 1] + duration[i]), up = h - 2 * b[i],\n          dn = h - 2 * b[i\
    \ + 1];\n        U eight = 4 * h * duration[i] - up * up - dn * dn;\n        ans\
    \ = add(ans, eight / 2);\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TrainSpeedEnvelope.hpp
  requiredBy:
  - tests/sequence_transport/batch10.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TrainSpeedEnvelope.hpp
layout: document
title: "\u533A\u9593\u5225\u901F\u5EA6\u4E0A\u9650\u30FB\u52A0\u901F\u5EA6\u4E0A\u9650\
  \u306E\u901F\u5EA6\u95A2\u6570\u306E\u6700\u5927\u7A4D\u5206\u5024"
---

## 問題

各区間の継続時間と制限速度、加速度の絶対値1、始終端速度0のもとで最大走行距離を求める。

## API

`train_speed_envelope(duration,cap)` は最大距離の4倍を表す整数を返す。

各時間は正で最大10億、制限速度は0から10億。距離の4倍が64ビットで表現不能なら overflow_error。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

境界の上限速度を前後2方向から伝播する。区間内で速さを最大にするのは、左から加速する直線、右から逆算する減速直線、速度上限の最小値。台形または三角形の面積を整数演算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TrainSpeedEnvelope.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(train_speed_envelope(std::vector<std::uint32_t>{3},std::vector<std::uint32_t>{10})==9);
}
~~~
{% endraw %}
