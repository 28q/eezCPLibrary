---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch05.cpp
    title: tests/sequence_transport/batch05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HanoiConfigurationDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HanoiConfigurationDistance.hpp
  bundledCode: "#line 2 \"daily/algorithm/HanoiConfigurationDistance.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HanoiConfigurationDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HanoiConfigurationDistance.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/HanoiConfigurationDistance.hpp\"\
    \nnamespace eez::daily {\n// Classical 3 pegs. Lists are peg IDs in disk order\
    \ from smallest to largest.\ninline std::uint64_t hanoi_configuration_distance(std::span<const\
    \ int> p, std::span<const int> q) {\n    using namespace transport_detail;\n \
    \   check(p.size() == q.size());\n    for (int v : p)\n        check(v >= 0 &&\
    \ v < 3);\n    for (int v : q)\n        check(v >= 0 && v < 3);\n    auto k =\
    \ p.size();\n    while (k && p[k - 1] == q[k - 1])\n        --k;\n    if (!k)\n\
    \        return 0;\n    if (k > 63)\n        throw std::length_error(\"at most\
    \ 63 varying disks\");\n    --k;\n    int a = p[k], b = q[k], c = 3 - a - b;\n\
    \    auto tower = [&](std::span<const int> s, int target) {\n        U cost =\
    \ 0;\n        for (std::size_t i = k; i--;)\n            if (s[i] != target) {\n\
    \                cost += U(1) << i;\n                target = 3 - s[i] - target;\n\
    \            }\n        return cost;\n    };\n    U direct = tower(p, c) + 1 +\
    \ tower(q, c);\n    U via = tower(p, b) + (U(1) << k) + 1 + tower(q, a);\n   \
    \ return std::min(direct, via);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HanoiConfigurationDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HanoiConfigurationDistance.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\n// Classical 3\
    \ pegs. Lists are peg IDs in disk order from smallest to largest.\ninline std::uint64_t\
    \ hanoi_configuration_distance(std::span<const int> p, std::span<const int> q)\
    \ {\n    using namespace transport_detail;\n    check(p.size() == q.size());\n\
    \    for (int v : p)\n        check(v >= 0 && v < 3);\n    for (int v : q)\n \
    \       check(v >= 0 && v < 3);\n    auto k = p.size();\n    while (k && p[k -\
    \ 1] == q[k - 1])\n        --k;\n    if (!k)\n        return 0;\n    if (k > 63)\n\
    \        throw std::length_error(\"at most 63 varying disks\");\n    --k;\n  \
    \  int a = p[k], b = q[k], c = 3 - a - b;\n    auto tower = [&](std::span<const\
    \ int> s, int target) {\n        U cost = 0;\n        for (std::size_t i = k;\
    \ i--;)\n            if (s[i] != target) {\n                cost += U(1) << i;\n\
    \                target = 3 - s[i] - target;\n            }\n        return cost;\n\
    \    };\n    U direct = tower(p, c) + 1 + tower(q, c);\n    U via = tower(p, b)\
    \ + (U(1) << k) + 1 + tower(q, a);\n    return std::min(direct, via);\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/HanoiConfigurationDistance.hpp
  requiredBy:
  - tests/sequence_transport/batch05.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HanoiConfigurationDistance.hpp
layout: document
title: "3\u676D\u30CF\u30CE\u30A4\u306E\u4EFB\u610F\u914D\u7F6E\u9593\u306E\u6700\u5C11\
  \u79FB\u52D5\u56DE\u6570\u3092\u6C42\u3081\u308B"
---

## 問題

円盤ごとの現在の杭と目標の杭が与えられる。3本の杭で小さい円盤の上へ大きい円盤を置かずに目標配置を作る最少回数を求める。

## API

`hanoi_configuration_distance(p,q)` は最少回数（指数長の手順は展開しない）を返す。

円盤は小さい順、杭は 0/1/2。最大の不一致円盤とそれより小さい円盤の合計が63枚以下。より大きくて既に一致する円盤の数にはこの上限はかからない。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(1)$。

## なぜ正しいか

最大の不一致円盤は、最短路では目標杭へ直接1回か、第三杭経由で2回だけ動く。各大円盤移動時には全ての小円盤が残り1本にまとまるため、両候補の距離を独立に足して比較できる。任意配置から単一杭への距離は大きい順に1回の走査で計算する。[D. Romik, Shortest Paths in the Tower of Hanoi Graph](https://epubs.siam.org/doi/10.1137/050628660)。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HanoiConfigurationDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0}, q{2,2,2};assert(hanoi_configuration_distance(p,q)==7);
}
~~~
{% endraw %}
