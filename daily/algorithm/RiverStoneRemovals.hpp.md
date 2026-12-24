---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch08.cpp
    title: tests/sequence_transport/batch08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RiverStoneRemovals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RiverStoneRemovals.hpp
  bundledCode: "#line 2 \"daily/algorithm/RiverStoneRemovals.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RiverStoneRemovals.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RiverStoneRemovals.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/RiverStoneRemovals.hpp\"\
    \nnamespace eez::daily {\nstruct RiverRemovalPlan {\n    int min_gap;\n    std::vector<int>\
    \ removed;\n};\ninline RiverRemovalPlan river_stone_removals(int length, std::span<const\
    \ int> stones, int budget) {\n    using namespace transport_detail;\n    check(length\
    \ > 0 && budget >= 0);\n    int n = size(stones.size());\n    std::vector<std::pair<int,\
    \ int>> v;\n    for (int i = 0; i < n; ++i) {\n        check(0 < stones[i] &&\
    \ stones[i] < length);\n        v.emplace_back(stones[i], i);\n    }\n    std::sort(v.begin(),\
    \ v.end());\n    for (int i = 1; i < n; ++i)\n        check(v[i - 1].first !=\
    \ v[i].first);\n    auto run = [&](int gap, std::vector<int> *out) {\n       \
    \ int used = 0, last = 0, id = -1;\n        for (auto [x, i] : v)\n          \
    \  if (x - last < gap) {\n                ++used;\n                if (out)\n\
    \                    out->push_back(i);\n            } else {\n              \
    \  last = x;\n                id = i;\n            }\n        if (length - last\
    \ < gap) {\n            ++used;\n            if (out)\n                out->push_back(id);\n\
    \        }\n        return used <= budget;\n    };\n    std::int64_t lo = 0, hi\
    \ = std::int64_t(length) + 1;\n    while (hi - lo > 1) {\n        int mid = int((lo\
    \ + hi) / 2);\n        if (run(mid, nullptr))\n            lo = mid;\n       \
    \ else\n            hi = mid;\n    }\n    std::vector<int> ans;\n    run(int(lo),\
    \ &ans);\n    return {int(lo), std::move(ans)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RiverStoneRemovals.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RiverStoneRemovals.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\nstruct RiverRemovalPlan\
    \ {\n    int min_gap;\n    std::vector<int> removed;\n};\ninline RiverRemovalPlan\
    \ river_stone_removals(int length, std::span<const int> stones, int budget) {\n\
    \    using namespace transport_detail;\n    check(length > 0 && budget >= 0);\n\
    \    int n = size(stones.size());\n    std::vector<std::pair<int, int>> v;\n \
    \   for (int i = 0; i < n; ++i) {\n        check(0 < stones[i] && stones[i] <\
    \ length);\n        v.emplace_back(stones[i], i);\n    }\n    std::sort(v.begin(),\
    \ v.end());\n    for (int i = 1; i < n; ++i)\n        check(v[i - 1].first !=\
    \ v[i].first);\n    auto run = [&](int gap, std::vector<int> *out) {\n       \
    \ int used = 0, last = 0, id = -1;\n        for (auto [x, i] : v)\n          \
    \  if (x - last < gap) {\n                ++used;\n                if (out)\n\
    \                    out->push_back(i);\n            } else {\n              \
    \  last = x;\n                id = i;\n            }\n        if (length - last\
    \ < gap) {\n            ++used;\n            if (out)\n                out->push_back(id);\n\
    \        }\n        return used <= budget;\n    };\n    std::int64_t lo = 0, hi\
    \ = std::int64_t(length) + 1;\n    while (hi - lo > 1) {\n        int mid = int((lo\
    \ + hi) / 2);\n        if (run(mid, nullptr))\n            lo = mid;\n       \
    \ else\n            hi = mid;\n    }\n    std::vector<int> ans;\n    run(int(lo),\
    \ &ans);\n    return {int(lo), std::move(ans)};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RiverStoneRemovals.hpp
  requiredBy:
  - tests/sequence_transport/batch08.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RiverStoneRemovals.hpp
layout: document
title: "\u98DB\u3073\u77F3\u3092\u64A4\u53BB\u3057\u3066\u6700\u77ED\u306E\u4E00\u8DF3\
  \u3073\u3092\u6700\u5927\u306B\u3059\u308B"
---

## 問題

両岸と相異なる中間石の座標に対し、高々K個撤去して、残る連続2地点間の距離の最小値を最大化する。

## API

`river_stone_removals(length,stones,budget)` は最大の最小間隔と撤去した元の石番号列を返す。

河口を0、対岸を length とし、両岸は撤去不可。

## 計算量

N は石数、L は河幅。 時間 $O(N\log N+N\log L)$、領域 $O(N)$。

## なぜ正しいか

必要間隔を固定すると、次に残す石は条件を満たす最も左のものが最適。終端だけ近すぎるときは最後に残した中間石を撤去する。必要撤去数の単調性で二分探索できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RiverStoneRemovals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto s=river_stone_removals(25,std::vector<int>{2,11,14,17,21},2); assert(s.min_gap==4);
}
~~~
{% endraw %}
