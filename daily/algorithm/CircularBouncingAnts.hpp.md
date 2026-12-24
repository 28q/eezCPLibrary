---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch06.cpp
    title: tests/sequence_transport/batch06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBouncingAnts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBouncingAnts.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularBouncingAnts.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBouncingAnts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBouncingAnts.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/CircularBouncingAnts.hpp\"\
    \n#include <numeric>\nnamespace eez::daily {\n// Equal unit speeds on a circle;\
    \ head-on collisions reverse both ants.\ninline std::vector<std::uint32_t> circular_bouncing_ants(std::uint32_t\
    \ circumference,\n                                                         std::span<const\
    \ std::uint32_t> p,\n                                                        \
    \ std::span<const int> clockwise,\n                                          \
    \               std::uint64_t time) {\n    using namespace transport_detail;\n\
    \    check(circumference > 0 && p.size() == clockwise.size());\n    bits(clockwise);\n\
    \    int n = size(p.size());\n    if (!n)\n        return {};\n    std::vector<int>\
    \ order(n);\n    std::iota(order.begin(), order.end(), 0);\n    std::sort(order.begin(),\
    \ order.end(), [&](int a, int b) { return p[a] < p[b]; });\n    std::int64_t off\
    \ = 0, full = (time / circumference) % U(n), rem = time % circumference,\n   \
    \              L = circumference;\n    std::vector<std::uint32_t> ghost, answer(n);\n\
    \    for (int k = 0; k < n; ++k) {\n        int i = order[k];\n        check(p[i]\
    \ < circumference && (!k || p[order[k - 1]] != p[i]));\n        std::int64_t z\
    \ = p[i];\n        if (clockwise[i]) {\n            z += rem;\n            off\
    \ += full + (z >= L);\n            if (z >= L)\n                z -= L;\n    \
    \    } else {\n            z -= rem;\n            off -= full + (z < 0);\n   \
    \         if (z < 0)\n                z += L;\n        }\n        off %= n;\n\
    \        ghost.push_back(static_cast<std::uint32_t>(z));\n    }\n    std::sort(ghost.begin(),\
    \ ghost.end());\n    if (off < 0)\n        off += n;\n    for (int k = 0; k <\
    \ n; ++k)\n        answer[order[k]] = ghost[(k + off) % n];\n    return answer;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBouncingAnts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBouncingAnts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\nnamespace eez::daily\
    \ {\n// Equal unit speeds on a circle; head-on collisions reverse both ants.\n\
    inline std::vector<std::uint32_t> circular_bouncing_ants(std::uint32_t circumference,\n\
    \                                                         std::span<const std::uint32_t>\
    \ p,\n                                                         std::span<const\
    \ int> clockwise,\n                                                         std::uint64_t\
    \ time) {\n    using namespace transport_detail;\n    check(circumference > 0\
    \ && p.size() == clockwise.size());\n    bits(clockwise);\n    int n = size(p.size());\n\
    \    if (!n)\n        return {};\n    std::vector<int> order(n);\n    std::iota(order.begin(),\
    \ order.end(), 0);\n    std::sort(order.begin(), order.end(), [&](int a, int b)\
    \ { return p[a] < p[b]; });\n    std::int64_t off = 0, full = (time / circumference)\
    \ % U(n), rem = time % circumference,\n                 L = circumference;\n \
    \   std::vector<std::uint32_t> ghost, answer(n);\n    for (int k = 0; k < n; ++k)\
    \ {\n        int i = order[k];\n        check(p[i] < circumference && (!k || p[order[k\
    \ - 1]] != p[i]));\n        std::int64_t z = p[i];\n        if (clockwise[i])\
    \ {\n            z += rem;\n            off += full + (z >= L);\n            if\
    \ (z >= L)\n                z -= L;\n        } else {\n            z -= rem;\n\
    \            off -= full + (z < 0);\n            if (z < 0)\n                z\
    \ += L;\n        }\n        off %= n;\n        ghost.push_back(static_cast<std::uint32_t>(z));\n\
    \    }\n    std::sort(ghost.begin(), ghost.end());\n    if (off < 0)\n       \
    \ off += n;\n    for (int k = 0; k < n; ++k)\n        answer[order[k]] = ghost[(k\
    \ + off) % n];\n    return answer;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CircularBouncingAnts.hpp
  requiredBy:
  - tests/sequence_transport/batch06.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularBouncingAnts.hpp
layout: document
title: "\u5186\u5468\u4E0A\u3067\u53CD\u5C04\u3059\u308B\u30A2\u30EA\u306E\u500B\u4F53\
  \u5225\u4F4D\u7F6E\u3092\u6C42\u3081\u308B"
---

## 問題

円周上の相異なる位置にラベルつきのアリがいて、速さ1で進む。衝突すると両者が同時に反転する。時刻 $T$ での全ての個体の位置を求める。

## API

`circular_bouncing_ants(circumference,p,clockwise,time)` は入力番号順の到着座標を返す。

座標は 0 以上、周長未満。clockwise は0/1、時刻は uint64_t。ちょうど衝突時なら両者に同一座標を返す。直線の両端から落ちるモデルとは異なる。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

身元を無視した位置は衝突せずにすれ違った場合と同じ。実際の円順は保たれるが、原点をまたいだ正味人数だけラベルと整列後座標の対応がずれる。各直進軌道が原点を通った符号付き回数を人数で割った余りだけ求めるため、非常に長い時間でも追跡できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularBouncingAnts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> x{1,9};std::vector<int> right{1,1};
    auto p=circular_bouncing_ants(10,x,right,2);assert(p[0]==3 && p[1]==1);
}
~~~
{% endraw %}
