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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LineSokobanTargets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineSokobanTargets.hpp
  bundledCode: "#line 2 \"daily/algorithm/LineSokobanTargets.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineSokobanTargets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineSokobanTargets.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/LineSokobanTargets.hpp\"\
    \nnamespace eez::daily {\n// The player starts at 0, pushes a whole consecutive\
    \ line of boxes, and cannot pull.\ninline int line_sokoban_targets(std::span<const\
    \ std::int32_t> boxes,\n                                std::span<const std::int32_t>\
    \ targets) {\n    using namespace transport_detail;\n    using I = std::int64_t;\n\
    \    size(boxes.size());\n    size(targets.size());\n    std::vector<I> a[2],\
    \ b[2];\n    auto collect = [](auto s, auto &sides) {\n        for (auto x : s)\
    \ {\n            check(x != 0);\n            sides[x > 0].push_back(x > 0 ? I(x)\
    \ : -I(x));\n        }\n        for (auto &v : sides) {\n            std::sort(v.begin(),\
    \ v.end());\n            check(std::adjacent_find(v.begin(), v.end()) == v.end());\n\
    \        }\n    };\n    collect(boxes, a);\n    collect(targets, b);\n    int\
    \ answer = 0;\n    for (int side = 0; side < 2; ++side) {\n        auto &p = a[side];\n\
    \        auto &q = b[side];\n        std::vector<int> suffix(q.size() + 1);\n\
    \        for (std::size_t i = q.size(); i--;)\n            suffix[i] = suffix[i\
    \ + 1] + std::binary_search(p.begin(), p.end(), q[i]);\n        int best = suffix[0];\n\
    \        for (std::size_t i = 0; i < q.size(); ++i) {\n            I cnt = std::upper_bound(p.begin(),\
    \ p.end(), q[i]) - p.begin();\n            auto l = std::lower_bound(q.begin(),\
    \ q.begin() + i + 1, q[i] - cnt + 1);\n            best = std::max(best, int(q.begin()\
    \ + i + 1 - l) + suffix[i + 1]);\n        }\n        answer += best;\n    }\n\
    \    return answer;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineSokobanTargets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineSokobanTargets.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\n// The player starts\
    \ at 0, pushes a whole consecutive line of boxes, and cannot pull.\ninline int\
    \ line_sokoban_targets(std::span<const std::int32_t> boxes,\n                \
    \                std::span<const std::int32_t> targets) {\n    using namespace\
    \ transport_detail;\n    using I = std::int64_t;\n    size(boxes.size());\n  \
    \  size(targets.size());\n    std::vector<I> a[2], b[2];\n    auto collect = [](auto\
    \ s, auto &sides) {\n        for (auto x : s) {\n            check(x != 0);\n\
    \            sides[x > 0].push_back(x > 0 ? I(x) : -I(x));\n        }\n      \
    \  for (auto &v : sides) {\n            std::sort(v.begin(), v.end());\n     \
    \       check(std::adjacent_find(v.begin(), v.end()) == v.end());\n        }\n\
    \    };\n    collect(boxes, a);\n    collect(targets, b);\n    int answer = 0;\n\
    \    for (int side = 0; side < 2; ++side) {\n        auto &p = a[side];\n    \
    \    auto &q = b[side];\n        std::vector<int> suffix(q.size() + 1);\n    \
    \    for (std::size_t i = q.size(); i--;)\n            suffix[i] = suffix[i +\
    \ 1] + std::binary_search(p.begin(), p.end(), q[i]);\n        int best = suffix[0];\n\
    \        for (std::size_t i = 0; i < q.size(); ++i) {\n            I cnt = std::upper_bound(p.begin(),\
    \ p.end(), q[i]) - p.begin();\n            auto l = std::lower_bound(q.begin(),\
    \ q.begin() + i + 1, q[i] - cnt + 1);\n            best = std::max(best, int(q.begin()\
    \ + i + 1 - l) + suffix[i + 1]);\n        }\n        answer += best;\n    }\n\
    \    return answer;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LineSokobanTargets.hpp
  requiredBy:
  - tests/sequence_transport/batch06.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LineSokobanTargets.hpp
layout: document
title: "\u4E00\u6B21\u5143\u683C\u5B50\u306E\u9023\u7D9A\u70B9\u5217\u306E\u62BC\u3057\
  \u64CD\u4F5C\u3067\u76EE\u6A19\u70B9\u3068\u306E\u5171\u901A\u6570\u6700\u5927\u5316"
---

## 問題

プレイヤーが原点にいて、箱と目標の印が整数座標に置かれている。隣の箱を連続する箱ごと1歩押せるが引けないとき、同時に印へ合わせられる最大個数を求める。

## API

`line_sokoban_targets(boxes,targets)` は印と箱の最大一致数を返す。

箱同士・印同士の座標はそれぞれ相異なる非零の int32_t。箱を押したあと原点へ戻れるので、左右は独立に考えられる。全箱を指定場所へ運ぶ場合は最大一致数と箱数を比較する。

## 計算量

$N,M$ は箱数と印数。 時間 $O((N+M)\log(N+M+1))$、領域 $O(N+M)$。

## なぜ正しいか

原点の一方を距離順に見る。動いた箱は手前から連続して詰まったブロックになり、残りは初期位置のまま。ある印をブロックの右端にするなら、そこまでにある箱数を幅とする区間の印、およびその先で既に合う箱を数えられる。右端候補と動かさない場合を比較する。[CF 1494C](https://codeforces.com/problemset/problem/1494/C)。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineSokobanTargets.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> box{-1,1,5,11,15}, mark{-4,-3,-2,6,7,15};
    assert(line_sokoban_targets(box,mark)==4);
}
~~~
{% endraw %}
