---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch09.cpp
    title: tests/sequence_transport/batch09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectingRobotAnnihilation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectingRobotAnnihilation.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReflectingRobotAnnihilation.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectingRobotAnnihilation.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectingRobotAnnihilation.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/ReflectingRobotAnnihilation.hpp\"\
    \n#include <numeric>\nnamespace eez::daily {\n// Integer-time annihilation only,\
    \ at equal integer positions; a between-instant crossing is NOT a\n// collision.\n\
    inline std::vector<std::int64_t> reflecting_robot_annihilation(int width, std::span<const\
    \ int> x,\n                                                               std::span<const\
    \ int> right) {\n    using namespace transport_detail;\n    int n = size(x.size());\n\
    \    check(width > 0 && right.size() == x.size());\n    bits(right);\n    std::vector<int>\
    \ ord(n);\n    std::iota(ord.begin(), ord.end(), 0);\n    std::sort(ord.begin(),\
    \ ord.end(), [&](int a, int b) { return x[a] < x[b]; });\n    std::vector<int>\
    \ st[2];\n    std::vector<std::int64_t> ans(n, -1);\n    using I = std::int64_t;\n\
    \    auto pair = [&](int a, int b, I t) { ans[a] = ans[b] = t; };\n    for (int\
    \ j = 0; j < n; ++j) {\n        int i = ord[j];\n        check(x[i] > 0 && x[i]\
    \ < width && (!j || x[i] != x[ord[j - 1]]));\n        auto &s = st[x[i] % 2];\n\
    \        if (!right[i] && !s.empty() && right[s.back()]) {\n            int a\
    \ = s.back();\n            s.pop_back();\n            pair(a, i, (I(x[i]) - x[a])\
    \ / 2);\n        } else\n            s.push_back(i);\n    }\n    for (auto &s\
    \ : st) {\n        std::size_t l = 0, r = s.size();\n        while (l + 1 < r\
    \ && !right[s[l + 1]]) {\n            int a = s[l], b = s[l + 1];\n          \
    \  pair(a, b, (I(x[a]) + x[b]) / 2);\n            l += 2;\n        }\n       \
    \ while (l + 1 < r && right[s[r - 2]]) {\n            int a = s[r - 2], b = s[r\
    \ - 1];\n            pair(a, b, (2 * I(width) - x[a] - x[b]) / 2);\n         \
    \   r -= 2;\n        }\n        if (l + 1 < r) {\n            int a = s[l], b\
    \ = s[l + 1];\n            pair(a, b, (2 * I(width) + x[a] - x[b]) / 2);\n   \
    \     }\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectingRobotAnnihilation.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectingRobotAnnihilation.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\nnamespace eez::daily\
    \ {\n// Integer-time annihilation only, at equal integer positions; a between-instant\
    \ crossing is NOT a\n// collision.\ninline std::vector<std::int64_t> reflecting_robot_annihilation(int\
    \ width, std::span<const int> x,\n                                           \
    \                    std::span<const int> right) {\n    using namespace transport_detail;\n\
    \    int n = size(x.size());\n    check(width > 0 && right.size() == x.size());\n\
    \    bits(right);\n    std::vector<int> ord(n);\n    std::iota(ord.begin(), ord.end(),\
    \ 0);\n    std::sort(ord.begin(), ord.end(), [&](int a, int b) { return x[a] <\
    \ x[b]; });\n    std::vector<int> st[2];\n    std::vector<std::int64_t> ans(n,\
    \ -1);\n    using I = std::int64_t;\n    auto pair = [&](int a, int b, I t) {\
    \ ans[a] = ans[b] = t; };\n    for (int j = 0; j < n; ++j) {\n        int i =\
    \ ord[j];\n        check(x[i] > 0 && x[i] < width && (!j || x[i] != x[ord[j -\
    \ 1]]));\n        auto &s = st[x[i] % 2];\n        if (!right[i] && !s.empty()\
    \ && right[s.back()]) {\n            int a = s.back();\n            s.pop_back();\n\
    \            pair(a, i, (I(x[i]) - x[a]) / 2);\n        } else\n            s.push_back(i);\n\
    \    }\n    for (auto &s : st) {\n        std::size_t l = 0, r = s.size();\n \
    \       while (l + 1 < r && !right[s[l + 1]]) {\n            int a = s[l], b =\
    \ s[l + 1];\n            pair(a, b, (I(x[a]) + x[b]) / 2);\n            l += 2;\n\
    \        }\n        while (l + 1 < r && right[s[r - 2]]) {\n            int a\
    \ = s[r - 2], b = s[r - 1];\n            pair(a, b, (2 * I(width) - x[a] - x[b])\
    \ / 2);\n            r -= 2;\n        }\n        if (l + 1 < r) {\n          \
    \  int a = s[l], b = s[l + 1];\n            pair(a, b, (2 * I(width) + x[a] -\
    \ x[b]) / 2);\n        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ReflectingRobotAnnihilation.hpp
  requiredBy:
  - tests/sequence_transport/batch09.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReflectingRobotAnnihilation.hpp
layout: document
title: "\u7DDA\u5206\u4E0A\u306E\u7B49\u901F\u70B9\u306E\u7AEF\u70B9\u53CD\u5C04\u30FB\
  \u6574\u6570\u6642\u523B\u885D\u7A81\u6D88\u6EC5\u306E\u6642\u523B"
---

## 問題

線分の内側にあるロボットが左右へ1ずつ進み壁で反射する。同じ整数時刻に同じ座標に着くと消える。各個体が消える時刻を求める。

## API

`reflecting_robot_annihilation(width,x,right)` は消滅時刻列、永遠に残る個体は−1を返す。

初期位置はすべて異なる整数。時刻の間にすれ違っただけでは衝突しない。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

位置の偶奇が違う個体は出会わない。同じ偶奇の内向きの対を先に消去し、残った左向き同士・右向き同士は近い壁側から対にする。端に残る外向きの1対は両壁で折り返して出会う。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ReflectingRobotAnnihilation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=reflecting_robot_annihilation(10,std::vector<int>{2,6},std::vector<int>{1,0}); assert(a[0]==2 && a[1]==2);
}
~~~
{% endraw %}
