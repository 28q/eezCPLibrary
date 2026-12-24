---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch03.cpp
    title: tests/sequence_transport/batch03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FallingAntExitOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingAntExitOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/FallingAntExitOrder.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingAntExitOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FallingAntExitOrder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/FallingAntExitOrder.hpp\"\
    \n#include <numeric>\n#include <tuple>\nnamespace eez::daily {\nstruct FallingAntExit\
    \ {\n    std::uint32_t time;\n    int ant;\n    bool right;\n};\n// Equal speeds;\
    \ head-on contact reverses both ants. Return identified departures.\ninline std::vector<FallingAntExit>\
    \ falling_ant_exit_order(std::uint32_t length,\n                             \
    \                             std::span<const std::uint32_t> pos,\n          \
    \                                                std::span<const int> right) {\n\
    \    using namespace transport_detail;\n    check(pos.size() == right.size());\n\
    \    bits(right);\n    int n = size(pos.size());\n    std::vector<int> ids(n);\n\
    \    std::iota(ids.begin(), ids.end(), 0);\n    std::sort(ids.begin(), ids.end(),\
    \ [&](int u, int v) { return pos[u] < pos[v]; });\n    std::vector<std::pair<std::uint32_t,\
    \ bool>> events;\n    for (int i = 0; i < n; ++i) {\n        int v = ids[i];\n\
    \        check(pos[v] > 0 && pos[v] < length && (!i || pos[ids[i - 1]] < pos[v]));\n\
    \        events.emplace_back(right[v] ? length - pos[v] : pos[v], bool(right[v]));\n\
    \    }\n    std::sort(events.begin(), events.end());\n    int lo = 0, hi = n;\n\
    \    std::vector<FallingAntExit> out;\n    for (auto [t, r] : events)\n      \
    \  out.push_back({t, r ? ids[--hi] : ids[lo++], r});\n    return out;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingAntExitOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FallingAntExitOrder.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n#include <tuple>\n\
    namespace eez::daily {\nstruct FallingAntExit {\n    std::uint32_t time;\n   \
    \ int ant;\n    bool right;\n};\n// Equal speeds; head-on contact reverses both\
    \ ants. Return identified departures.\ninline std::vector<FallingAntExit> falling_ant_exit_order(std::uint32_t\
    \ length,\n                                                          std::span<const\
    \ std::uint32_t> pos,\n                                                      \
    \    std::span<const int> right) {\n    using namespace transport_detail;\n  \
    \  check(pos.size() == right.size());\n    bits(right);\n    int n = size(pos.size());\n\
    \    std::vector<int> ids(n);\n    std::iota(ids.begin(), ids.end(), 0);\n   \
    \ std::sort(ids.begin(), ids.end(), [&](int u, int v) { return pos[u] < pos[v];\
    \ });\n    std::vector<std::pair<std::uint32_t, bool>> events;\n    for (int i\
    \ = 0; i < n; ++i) {\n        int v = ids[i];\n        check(pos[v] > 0 && pos[v]\
    \ < length && (!i || pos[ids[i - 1]] < pos[v]));\n        events.emplace_back(right[v]\
    \ ? length - pos[v] : pos[v], bool(right[v]));\n    }\n    std::sort(events.begin(),\
    \ events.end());\n    int lo = 0, hi = n;\n    std::vector<FallingAntExit> out;\n\
    \    for (auto [t, r] : events)\n        out.push_back({t, r ? ids[--hi] : ids[lo++],\
    \ r});\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FallingAntExitOrder.hpp
  requiredBy:
  - tests/sequence_transport/batch03.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FallingAntExitOrder.hpp
layout: document
title: "\u885D\u7A81\u3067\u5411\u304D\u3092\u5909\u3048\u308B\u30A2\u30EA\u306E\u843D\
  \u4E0B\u9806\u3092\u5FA9\u5143\u3059\u308B"
---

## 問題

棒の内側の相異なる位置にアリがいて、速さ1で進む。出会うと両者とも反転し、端で落ちる。各個体の落下時刻・端・番号を求める。

## API

`falling_ant_exit_order(length,pos,right)` は実際の個体番号つきの落下イベントを返す。

pos と length は uint32_t。right は0が左、1が右。同時に両端で落ちる場合は左、右の順で返す。入力位置の整列は不要。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

ラベルを無視すれば、等速の2体が跳ね返ることと交差することは同じ。直進した場合の時刻を並べる。ラベルつきのアリは追い越せないので、左端から落ちるたびに残る最左のラベル、右端なら最右のラベルを取り出す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FallingAntExitOrder.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> x{2,7}; std::vector<int> right{1,0};
    auto s=falling_ant_exit_order(10,x,right);assert(s[0].ant==0 && s[0].time==7 && !s[0].right);
}
~~~
{% endraw %}
