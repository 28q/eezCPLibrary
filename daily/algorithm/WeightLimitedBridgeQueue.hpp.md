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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightLimitedBridgeQueue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightLimitedBridgeQueue.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeightLimitedBridgeQueue.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightLimitedBridgeQueue.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightLimitedBridgeQueue.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/WeightLimitedBridgeQueue.hpp\"\
    \n#include <deque>\n#include <optional>\nnamespace eez::daily {\ninline std::optional<std::vector<std::uint64_t>>\n\
    weight_limited_bridge_queue(std::span<const std::uint32_t> weights, std::uint32_t\
    \ duration,\n                            std::uint64_t load_limit) {\n    using\
    \ namespace transport_detail;\n    check(duration > 0);\n    std::deque<std::pair<U,\
    \ std::uint32_t>> on;\n    std::vector<U> out;\n    U total = 0, enter = 0;\n\
    \    for (auto w : weights) {\n        if (w > load_limit)\n            return\
    \ std::nullopt;\n        if (!out.empty())\n            enter = add(enter, 1);\n\
    \        for (;;) {\n            while (!on.empty() && on.front().first <= enter)\
    \ {\n                total -= on.front().second;\n                on.pop_front();\n\
    \            }\n            if (total <= load_limit - w)\n                break;\n\
    \            enter = on.front().first;\n        }\n        U end = add(enter,\
    \ duration);\n        on.emplace_back(end, w);\n        total += w;\n        out.push_back(end);\n\
    \    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightLimitedBridgeQueue.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightLimitedBridgeQueue.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <deque>\n#include <optional>\n\
    namespace eez::daily {\ninline std::optional<std::vector<std::uint64_t>>\nweight_limited_bridge_queue(std::span<const\
    \ std::uint32_t> weights, std::uint32_t duration,\n                          \
    \  std::uint64_t load_limit) {\n    using namespace transport_detail;\n    check(duration\
    \ > 0);\n    std::deque<std::pair<U, std::uint32_t>> on;\n    std::vector<U> out;\n\
    \    U total = 0, enter = 0;\n    for (auto w : weights) {\n        if (w > load_limit)\n\
    \            return std::nullopt;\n        if (!out.empty())\n            enter\
    \ = add(enter, 1);\n        for (;;) {\n            while (!on.empty() && on.front().first\
    \ <= enter) {\n                total -= on.front().second;\n                on.pop_front();\n\
    \            }\n            if (total <= load_limit - w)\n                break;\n\
    \            enter = on.front().first;\n        }\n        U end = add(enter,\
    \ duration);\n        on.emplace_back(end, w);\n        total += w;\n        out.push_back(end);\n\
    \    }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/WeightLimitedBridgeQueue.hpp
  requiredBy:
  - tests/sequence_transport/batch09.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightLimitedBridgeQueue.hpp
layout: document
title: "\u8ECA\u5217\u3092\u91CD\u91CF\u5236\u9650\u306E\u6A4B\u306B\u901A\u3059\u6700\
  \u65E9\u901A\u904E\u6642\u523B"
---

## 問題

重量の列、橋に乗ってから出るまでの一定時間、橋上の総重量制限に対し、順序を保って各車の退出をできるだけ早くする。

## API

`weight_limited_bridge_queue(weights,duration,load_limit)` は全車の最早退出時刻列、単体でも重すぎる車があれば `nullopt`を返す。

時刻0から毎整数時刻に高々1台が進入。退出は同時刻の進入より先。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

先頭車が最早時刻に入ればその車の退出を遅らせず、後続車の重量制約をより早く解放する。重量超過中は次の退出まで時刻を飛ばせる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WeightLimitedBridgeQueue.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=weight_limited_bridge_queue(std::vector<std::uint32_t>{7,4,5},2,10); assert(t && t->back()==5);
}
~~~
{% endraw %}
