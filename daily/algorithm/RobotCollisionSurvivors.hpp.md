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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RobotCollisionSurvivors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RobotCollisionSurvivors.hpp
  bundledCode: "#line 2 \"daily/algorithm/RobotCollisionSurvivors.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RobotCollisionSurvivors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RobotCollisionSurvivors.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/RobotCollisionSurvivors.hpp\"\
    \n#include <numeric>\nnamespace eez::daily {\n// Unit speed: smaller health disappears,\
    \ winner loses one, equal health destroys both.\ninline std::vector<std::uint32_t>\
    \ robot_collision_survivors(std::span<const std::int32_t> p,\n               \
    \                                             std::span<const int> right,\n  \
    \                                                          std::span<const std::uint32_t>\
    \ health) {\n    using namespace transport_detail;\n    int n = size(p.size());\n\
    \    check(p.size() == right.size() && p.size() == health.size());\n    bits(right);\n\
    \    std::vector<int> order(n), stack;\n    std::iota(order.begin(), order.end(),\
    \ 0);\n    std::sort(order.begin(), order.end(), [&](int a, int b) { return p[a]\
    \ < p[b]; });\n    std::vector<std::uint32_t> h(health.begin(), health.end());\n\
    \    for (int i = 0; i < n; ++i) {\n        int v = order[i];\n        check(h[v]\
    \ > 0 && (!i || p[order[i - 1]] != p[v]));\n        if (right[v]) {\n        \
    \    stack.push_back(v);\n            continue;\n        }\n        while (h[v]\
    \ && !stack.empty()) {\n            int u = stack.back();\n            if (h[u]\
    \ < h[v]) {\n                h[u] = 0;\n                --h[v];\n            \
    \    stack.pop_back();\n            } else if (h[u] == h[v]) {\n             \
    \   h[u] = h[v] = 0;\n                stack.pop_back();\n            } else {\n\
    \                --h[u];\n                h[v] = 0;\n            }\n        }\n\
    \    }\n    return h;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RobotCollisionSurvivors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RobotCollisionSurvivors.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\nnamespace eez::daily\
    \ {\n// Unit speed: smaller health disappears, winner loses one, equal health\
    \ destroys both.\ninline std::vector<std::uint32_t> robot_collision_survivors(std::span<const\
    \ std::int32_t> p,\n                                                         \
    \   std::span<const int> right,\n                                            \
    \                std::span<const std::uint32_t> health) {\n    using namespace\
    \ transport_detail;\n    int n = size(p.size());\n    check(p.size() == right.size()\
    \ && p.size() == health.size());\n    bits(right);\n    std::vector<int> order(n),\
    \ stack;\n    std::iota(order.begin(), order.end(), 0);\n    std::sort(order.begin(),\
    \ order.end(), [&](int a, int b) { return p[a] < p[b]; });\n    std::vector<std::uint32_t>\
    \ h(health.begin(), health.end());\n    for (int i = 0; i < n; ++i) {\n      \
    \  int v = order[i];\n        check(h[v] > 0 && (!i || p[order[i - 1]] != p[v]));\n\
    \        if (right[v]) {\n            stack.push_back(v);\n            continue;\n\
    \        }\n        while (h[v] && !stack.empty()) {\n            int u = stack.back();\n\
    \            if (h[u] < h[v]) {\n                h[u] = 0;\n                --h[v];\n\
    \                stack.pop_back();\n            } else if (h[u] == h[v]) {\n \
    \               h[u] = h[v] = 0;\n                stack.pop_back();\n        \
    \    } else {\n                --h[u];\n                h[v] = 0;\n          \
    \  }\n        }\n    }\n    return h;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RobotCollisionSurvivors.hpp
  requiredBy:
  - tests/sequence_transport/batch06.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RobotCollisionSurvivors.hpp
layout: document
title: "\u6B63\u91CD\u307F\u4ED8\u304D\u7B49\u901F\u70B9\u306E\u885D\u7A81\u306B\u3088\
  \u308B\u5F31\u70B9\u524A\u9664\u3068\u5F37\u70B9\u5358\u4F4D\u6E1B\u7B97"
---

## 問題

数直線に初期位置・方向・正の体力を持つロボットがいる。等速で向かい合って衝突すると弱い方が消え、強い方は体力を1失い、同体力なら両方消える。最終の全体力を求める。

## API

`robot_collision_survivors(p,right,health)` は入力番号ごとの残存体力（消滅は0）を返す。

位置は相異なる int32_t。right は右向き1・左向き0。生き残ったロボットは方向を保つ。体力と答えは uint32_t。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

位置順に見る。左向きのロボットが最初に会えるのは、それまでに残っている最も右の右向きロボットだけである。右向きをスタックに置いて衝突規則を適用すると、1回の衝突ごとに少なくとも1体が消えて以後処理不要になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RobotCollisionSurvivors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> x{1,3},r{1,0};std::vector<std::uint32_t> h{5,2};
    auto s=robot_collision_survivors(x,r,h);assert(s[0]==4 && s[1]==0);
}
~~~
{% endraw %}
