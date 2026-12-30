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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityTurnstile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityTurnstile.hpp
  bundledCode: "#line 2 \"daily/algorithm/PriorityTurnstile.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityTurnstile.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityTurnstile.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/PriorityTurnstile.hpp\"\
    \n#include <deque>\nnamespace eez::daily {\ninline std::vector<std::uint64_t>\
    \ priority_turnstile(std::span<const std::uint64_t> arrive,\n                \
    \                                     std::span<const int> direction,\n      \
    \                                               int idle_priority = 1) {\n   \
    \ using namespace transport_detail;\n    check(arrive.size() == direction.size()\
    \ && (idle_priority == 0 || idle_priority == 1));\n    bits(direction);\n    int\
    \ n = size(arrive.size());\n    std::vector<int> order(n);\n    for (int i = 0;\
    \ i < n; ++i)\n        order[i] = i;\n    std::stable_sort(order.begin(), order.end(),\
    \ [&](int a, int b) { return arrive[a] < arrive[b]; });\n    std::deque<int> wait[2];\n\
    \    std::vector<U> out(n);\n    int i = 0, pref = idle_priority;\n    U time\
    \ = 0;\n    for (int k = 0; k < n; ++k) {\n        if (wait[0].empty() && wait[1].empty()\
    \ && i < n && time < arrive[order[i]]) {\n            time = arrive[order[i]];\n\
    \            pref = idle_priority;\n        }\n        while (i < n && arrive[order[i]]\
    \ <= time) {\n            int id = order[i++];\n            wait[direction[id]].push_back(id);\n\
    \        }\n        int b = wait[pref].empty() ? 1 - pref : pref;\n        int\
    \ id = wait[b].front();\n        wait[b].pop_front();\n        out[id] = time;\n\
    \        pref = b;\n        if (k + 1 < n)\n            time = add(time, 1);\n\
    \    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityTurnstile.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityTurnstile.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <deque>\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint64_t> priority_turnstile(std::span<const std::uint64_t>\
    \ arrive,\n                                                     std::span<const\
    \ int> direction,\n                                                     int idle_priority\
    \ = 1) {\n    using namespace transport_detail;\n    check(arrive.size() == direction.size()\
    \ && (idle_priority == 0 || idle_priority == 1));\n    bits(direction);\n    int\
    \ n = size(arrive.size());\n    std::vector<int> order(n);\n    for (int i = 0;\
    \ i < n; ++i)\n        order[i] = i;\n    std::stable_sort(order.begin(), order.end(),\
    \ [&](int a, int b) { return arrive[a] < arrive[b]; });\n    std::deque<int> wait[2];\n\
    \    std::vector<U> out(n);\n    int i = 0, pref = idle_priority;\n    U time\
    \ = 0;\n    for (int k = 0; k < n; ++k) {\n        if (wait[0].empty() && wait[1].empty()\
    \ && i < n && time < arrive[order[i]]) {\n            time = arrive[order[i]];\n\
    \            pref = idle_priority;\n        }\n        while (i < n && arrive[order[i]]\
    \ <= time) {\n            int id = order[i++];\n            wait[direction[id]].push_back(id);\n\
    \        }\n        int b = wait[pref].empty() ? 1 - pref : pref;\n        int\
    \ id = wait[b].front();\n        wait[b].pop_front();\n        out[id] = time;\n\
    \        pref = b;\n        if (k + 1 < n)\n            time = add(time, 1);\n\
    \    }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PriorityTurnstile.hpp
  requiredBy:
  - tests/sequence_transport/batch09.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PriorityTurnstile.hpp
layout: document
title: "\u76F4\u524D\u306E\u7A2E\u5225\u3092\u512A\u5148\u3059\u308B\u5230\u7740\u30A4\
  \u30D9\u30F3\u30C8\u306E\u51E6\u7406\u6642\u523B"
---

## 問題

人ごとの到着時刻と入場・退場方向に対し、毎秒1人だけ、直前の通行方向を優先するゲートでの各人の通過時刻を求める。

## API

`priority_turnstile(arrive,direction,idle_priority=1)` は元番号順の通過時刻列を返す。

空き時間の直後は idle_priority を優先。方向内は到着順、同時到着は元番号順。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

二方向の先頭と直前の方向だけで次の通行者が一意に決まる。両方空の区間では次の到着まで時計を進めて初期優先に戻す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PriorityTurnstile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=priority_turnstile(std::vector<std::uint64_t>{0,0,1},std::vector<int>{0,1,1}); assert(t[0]==2);
}
~~~
{% endraw %}
