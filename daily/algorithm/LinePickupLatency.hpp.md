---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch04.cpp
    title: tests/sequence_transport/batch04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LinePickupLatency.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinePickupLatency.hpp
  bundledCode: "#line 2 \"daily/algorithm/LinePickupLatency.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinePickupLatency.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LinePickupLatency.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/LinePickupLatency.hpp\"\
    \n#include <optional>\n#include <map>\n#include <utility>\nnamespace eez::daily\
    \ {\n// Pay one waiting charge w per time unit until first visiting each location.\n\
    inline std::uint64_t line_pickup_latency(std::int32_t start, std::span<const std::int32_t>\
    \ pos,\n                                         std::span<const std::uint32_t>\
    \ weights,\n                                         std::size_t max_locations\
    \ = 6000) {\n    using namespace transport_detail;\n    check(pos.size() == weights.size());\n\
    \    size(pos.size());\n    std::map<std::int32_t, U> mass;\n    mass[start] =\
    \ 0;\n    for (std::size_t i = 0; i < pos.size(); ++i)\n        mass[pos[i]] +=\
    \ weights[i];\n    if (mass.size() > max_locations)\n        throw std::length_error(\"\
    line pickup latency: too many locations\");\n    const int n = size(mass.size());\n\
    \    int s = 0;\n    std::vector<std::int64_t> x;\n    std::vector<U> pref{0};\n\
    \    for (auto [p, w] : mass) {\n        if (p == start)\n            s = int(x.size());\n\
    \        x.push_back(p);\n        pref.push_back(pref.back() + w);\n    }\n  \
    \  using O = std::optional<U>;\n    struct Pair {\n        O l, r;\n    };\n \
    \   std::vector<Pair> dp(n), next(n);\n    dp[s] = {U(0), U(0)};\n    auto put\
    \ = [](O &best, O cost, U d, U w) {\n        if (!cost || (w && d > (std::numeric_limits<U>::max()\
    \ - *cost) / w))\n            return;\n        U v = *cost + d * w;\n        if\
    \ (!best || *best > v)\n            best = v;\n    };\n    for (int k = 1; k <\
    \ n; ++k) {\n        std::fill(next.begin(), next.end(), Pair{});\n        for\
    \ (int l = std::max(0, s - k + 1); l <= std::min(s, n - k); ++l) {\n         \
    \   int r = l + k - 1;\n            U w = pref.back() - (pref[r + 1] - pref[l]);\n\
    \            if (l > 0) {\n                put(next[l - 1].l, dp[l].l, x[l] -\
    \ x[l - 1], w);\n                put(next[l - 1].l, dp[l].r, x[r] - x[l - 1],\
    \ w);\n            }\n            if (r + 1 < n) {\n                put(next[l].r,\
    \ dp[l].l, x[r + 1] - x[l], w);\n                put(next[l].r, dp[l].r, x[r +\
    \ 1] - x[r], w);\n            }\n        }\n        dp.swap(next);\n    }\n  \
    \  auto a = dp[0].l, b = dp[0].r;\n    if (!a && !b)\n        throw std::overflow_error(\"\
    line pickup latency\");\n    if (!b)\n        return *a;\n    if (!a)\n      \
    \  return *b;\n    return std::min(*a, *b);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinePickupLatency.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LinePickupLatency.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <map>\n#include\
    \ <utility>\nnamespace eez::daily {\n// Pay one waiting charge w per time unit\
    \ until first visiting each location.\ninline std::uint64_t line_pickup_latency(std::int32_t\
    \ start, std::span<const std::int32_t> pos,\n                                \
    \         std::span<const std::uint32_t> weights,\n                          \
    \               std::size_t max_locations = 6000) {\n    using namespace transport_detail;\n\
    \    check(pos.size() == weights.size());\n    size(pos.size());\n    std::map<std::int32_t,\
    \ U> mass;\n    mass[start] = 0;\n    for (std::size_t i = 0; i < pos.size();\
    \ ++i)\n        mass[pos[i]] += weights[i];\n    if (mass.size() > max_locations)\n\
    \        throw std::length_error(\"line pickup latency: too many locations\");\n\
    \    const int n = size(mass.size());\n    int s = 0;\n    std::vector<std::int64_t>\
    \ x;\n    std::vector<U> pref{0};\n    for (auto [p, w] : mass) {\n        if\
    \ (p == start)\n            s = int(x.size());\n        x.push_back(p);\n    \
    \    pref.push_back(pref.back() + w);\n    }\n    using O = std::optional<U>;\n\
    \    struct Pair {\n        O l, r;\n    };\n    std::vector<Pair> dp(n), next(n);\n\
    \    dp[s] = {U(0), U(0)};\n    auto put = [](O &best, O cost, U d, U w) {\n \
    \       if (!cost || (w && d > (std::numeric_limits<U>::max() - *cost) / w))\n\
    \            return;\n        U v = *cost + d * w;\n        if (!best || *best\
    \ > v)\n            best = v;\n    };\n    for (int k = 1; k < n; ++k) {\n   \
    \     std::fill(next.begin(), next.end(), Pair{});\n        for (int l = std::max(0,\
    \ s - k + 1); l <= std::min(s, n - k); ++l) {\n            int r = l + k - 1;\n\
    \            U w = pref.back() - (pref[r + 1] - pref[l]);\n            if (l >\
    \ 0) {\n                put(next[l - 1].l, dp[l].l, x[l] - x[l - 1], w);\n   \
    \             put(next[l - 1].l, dp[l].r, x[r] - x[l - 1], w);\n            }\n\
    \            if (r + 1 < n) {\n                put(next[l].r, dp[l].l, x[r + 1]\
    \ - x[l], w);\n                put(next[l].r, dp[l].r, x[r + 1] - x[r], w);\n\
    \            }\n        }\n        dp.swap(next);\n    }\n    auto a = dp[0].l,\
    \ b = dp[0].r;\n    if (!a && !b)\n        throw std::overflow_error(\"line pickup\
    \ latency\");\n    if (!b)\n        return *a;\n    if (!a)\n        return *b;\n\
    \    return std::min(*a, *b);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LinePickupLatency.hpp
  requiredBy:
  - tests/sequence_transport/batch04.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LinePickupLatency.hpp
layout: document
title: "\u6570\u76F4\u7DDA\u306E\u96C6\u8377\u9806\u3092\u9078\u3093\u3067\u91CD\u307F\
  \u4ED8\u304D\u5F85\u3061\u6642\u9593\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

## 問題

集荷地点・重みと1人の出発位置が与えられる。速さ1で数直線を動き、各地点の初回到着時刻と重みの積の総和を最小にする。

## API

`line_pickup_latency(start,pos,weights,max_locations=6000)` は最小の重み付き到着時間和を返す。

同じ座標の重みはまとめる。上限は始点を含む異なる座標数に対して適用し、超過は length_error。最小値が uint64_t に入らなければ overflow_error。最後に原点へ戻る必要はない。

## 計算量

$N$ は入力地点数、$K$ は始点を含む異なる座標数。 時間 $O(N\log(K+1)+K^2)$、領域 $O(K)$。

## なぜ正しいか

通り過ぎた地点をすぐ回収しても不利にならないので、既訪問地点は常に連続区間で、次は左右の隣接地点の一方となる。経過距離に未回収重量を掛ければその区間移動による総待ち時間が加算できる。区間長ごとに2端点のDPを計算し、前層だけ保持する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LinePickupLatency.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> p{-2,1};std::vector<std::uint32_t> w{1,4};
    assert(line_pickup_latency(0,p,w)==8);
}
~~~
{% endraw %}
