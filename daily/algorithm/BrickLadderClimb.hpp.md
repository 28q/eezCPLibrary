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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BrickLadderClimb.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BrickLadderClimb.hpp
  bundledCode: "#line 2 \"daily/algorithm/BrickLadderClimb.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BrickLadderClimb.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BrickLadderClimb.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/BrickLadderClimb.hpp\"\
    \n#include <queue>\nnamespace eez::daily {\nstruct BrickLadderPlan {\n    int\
    \ furthest;\n    std::vector<int> ladder_edges;\n};\ninline BrickLadderPlan brick_ladder_climb(std::span<const\
    \ int> height, std::uint64_t bricks,\n                                       \
    \   int ladders) {\n    using namespace transport_detail;\n    int n = size(height.size());\n\
    \    check(n > 0 && ladders >= 0);\n    using E = std::pair<U, int>;\n    std::priority_queue<E,\
    \ std::vector<E>, std::greater<E>> q;\n    int stop = n - 1;\n    for (int i =\
    \ 0; i + 1 < n; ++i) {\n        auto delta = std::int64_t(height[i + 1]) - height[i];\n\
    \        if (delta <= 0)\n            continue;\n        E e{U(delta), i};\n \
    \       if (q.size() < std::size_t(ladders))\n            q.push(e);\n       \
    \ else if (!q.empty() && q.top().first < e.first) {\n            if (q.top().first\
    \ > bricks) {\n                stop = i;\n                break;\n           \
    \ }\n            bricks -= q.top().first;\n            q.pop();\n            q.push(e);\n\
    \        } else {\n            if (e.first > bricks) {\n                stop =\
    \ i;\n                break;\n            }\n            bricks -= e.first;\n\
    \        }\n    }\n    BrickLadderPlan ans{stop, {}};\n    while (!q.empty())\
    \ {\n        ans.ladder_edges.push_back(q.top().second);\n        q.pop();\n \
    \   }\n    std::sort(ans.ladder_edges.begin(), ans.ladder_edges.end());\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BrickLadderClimb.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BrickLadderClimb.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\nnamespace eez::daily\
    \ {\nstruct BrickLadderPlan {\n    int furthest;\n    std::vector<int> ladder_edges;\n\
    };\ninline BrickLadderPlan brick_ladder_climb(std::span<const int> height, std::uint64_t\
    \ bricks,\n                                          int ladders) {\n    using\
    \ namespace transport_detail;\n    int n = size(height.size());\n    check(n >\
    \ 0 && ladders >= 0);\n    using E = std::pair<U, int>;\n    std::priority_queue<E,\
    \ std::vector<E>, std::greater<E>> q;\n    int stop = n - 1;\n    for (int i =\
    \ 0; i + 1 < n; ++i) {\n        auto delta = std::int64_t(height[i + 1]) - height[i];\n\
    \        if (delta <= 0)\n            continue;\n        E e{U(delta), i};\n \
    \       if (q.size() < std::size_t(ladders))\n            q.push(e);\n       \
    \ else if (!q.empty() && q.top().first < e.first) {\n            if (q.top().first\
    \ > bricks) {\n                stop = i;\n                break;\n           \
    \ }\n            bricks -= q.top().first;\n            q.pop();\n            q.push(e);\n\
    \        } else {\n            if (e.first > bricks) {\n                stop =\
    \ i;\n                break;\n            }\n            bricks -= e.first;\n\
    \        }\n    }\n    BrickLadderPlan ans{stop, {}};\n    while (!q.empty())\
    \ {\n        ans.ladder_edges.push_back(q.top().second);\n        q.pop();\n \
    \   }\n    std::sort(ans.ladder_edges.begin(), ans.ladder_edges.end());\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BrickLadderClimb.hpp
  requiredBy:
  - tests/sequence_transport/batch10.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BrickLadderClimb.hpp
layout: document
title: "\u4E0A\u6607\u5DEE\u5206\u548C\u306E\u4E88\u7B97\u3068\u514D\u9664\u500B\u6570\
  \u4E0A\u9650\u4ED8\u304D\u6700\u9060\u5230\u9054\u4F4D\u7F6E"
---

## 問題

高さの列に対し、登る段差はその高さ分のレンガか1本のはしごを使い、下りは無料とする。最遠到着点と道具割当を求める。

## API

`brick_ladder_climb(height,bricks,ladders)` は最遠位置 furthest と、はしごを使う辺番号列を返す。

建物0から順番に進む。飛び越し不可。使わなかった資材は余ってよい。

## 計算量

N は建物数、L ははしご数。 時間 $O(N\log(L+2))$、領域 $O(\min(N,L)+1)$。

## なぜ正しいか

通過した登りのうち最大の L 個にはしごを当てるとレンガ消費を最小にできる。新しい登りごとにこの集合をヒープで保ち、これでも足りない最初の辺で止める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BrickLadderClimb.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=brick_ladder_climb(std::vector<int>{4,8,5,7},2,1); assert(p.furthest==3 && p.ladder_edges[0]==0);
}
~~~
{% endraw %}
