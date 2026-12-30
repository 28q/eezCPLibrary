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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityBridgeRelay.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityBridgeRelay.hpp
  bundledCode: "#line 2 \"daily/algorithm/PriorityBridgeRelay.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityBridgeRelay.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityBridgeRelay.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/PriorityBridgeRelay.hpp\"\
    \n#include <optional>\n#include <queue>\n#include <tuple>\nnamespace eez::daily\
    \ {\nstruct BridgeCarrier {\n    std::uint32_t outward, pickup, inward, unload;\n\
    };\nstruct BridgeRelayPlan {\n    std::uint64_t final_arrival;\n    std::vector<std::pair<int,\
    \ bool>> crossings;\n};\n// One bridge, right-bank waiters first, then largest\
    \ (outward+inward, worker ID).\ninline std::optional<BridgeRelayPlan> priority_bridge_relay(int\
    \ boxes,\n                                                            std::span<const\
    \ BridgeCarrier> workers) {\n    using namespace transport_detail;\n    check(boxes\
    \ >= 0);\n    int k = size(workers.size());\n    if (boxes && !k)\n        return\
    \ std::nullopt;\n    using E = std::pair<U, int>;\n    std::priority_queue<E>\
    \ left, right;\n    std::priority_queue<E, std::vector<E>, std::greater<E>> back_left,\
    \ loaded;\n    auto priority = [&](int v) { return E{U(workers[v].outward) + workers[v].inward,\
    \ v}; };\n    for (int i = 0; i < k; ++i)\n        left.push(priority(i));\n \
    \   BridgeRelayPlan ans{0, {}};\n    auto &t = ans.final_arrival;\n    int free\
    \ = boxes, returned = 0;\n    while (returned < boxes) {\n        while (!loaded.empty()\
    \ && loaded.top().first <= t) {\n            right.push(priority(loaded.top().second));\n\
    \            loaded.pop();\n        }\n        while (!back_left.empty() && back_left.top().first\
    \ <= t) {\n            left.push(priority(back_left.top().second));\n        \
    \    back_left.pop();\n        }\n        if (!right.empty()) {\n            int\
    \ v = right.top().second;\n            right.pop();\n            t = add(t, workers[v].inward);\n\
    \            ++returned;\n            ans.crossings.emplace_back(v, true);\n \
    \           if (free)\n                back_left.emplace(add(t, workers[v].unload),\
    \ v);\n        } else if (free && !left.empty()) {\n            int v = left.top().second;\n\
    \            left.pop();\n            --free;\n            t = add(t, workers[v].outward);\n\
    \            ans.crossings.emplace_back(v, false);\n            loaded.emplace(add(t,\
    \ workers[v].pickup), v);\n        } else {\n            U next = std::numeric_limits<U>::max();\n\
    \            if (free && !back_left.empty())\n                next = back_left.top().first;\n\
    \            if (!loaded.empty())\n                next = std::min(next, loaded.top().first);\n\
    \            t = next;\n        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityBridgeRelay.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityBridgeRelay.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <queue>\n\
    #include <tuple>\nnamespace eez::daily {\nstruct BridgeCarrier {\n    std::uint32_t\
    \ outward, pickup, inward, unload;\n};\nstruct BridgeRelayPlan {\n    std::uint64_t\
    \ final_arrival;\n    std::vector<std::pair<int, bool>> crossings;\n};\n// One\
    \ bridge, right-bank waiters first, then largest (outward+inward, worker ID).\n\
    inline std::optional<BridgeRelayPlan> priority_bridge_relay(int boxes,\n     \
    \                                                       std::span<const BridgeCarrier>\
    \ workers) {\n    using namespace transport_detail;\n    check(boxes >= 0);\n\
    \    int k = size(workers.size());\n    if (boxes && !k)\n        return std::nullopt;\n\
    \    using E = std::pair<U, int>;\n    std::priority_queue<E> left, right;\n \
    \   std::priority_queue<E, std::vector<E>, std::greater<E>> back_left, loaded;\n\
    \    auto priority = [&](int v) { return E{U(workers[v].outward) + workers[v].inward,\
    \ v}; };\n    for (int i = 0; i < k; ++i)\n        left.push(priority(i));\n \
    \   BridgeRelayPlan ans{0, {}};\n    auto &t = ans.final_arrival;\n    int free\
    \ = boxes, returned = 0;\n    while (returned < boxes) {\n        while (!loaded.empty()\
    \ && loaded.top().first <= t) {\n            right.push(priority(loaded.top().second));\n\
    \            loaded.pop();\n        }\n        while (!back_left.empty() && back_left.top().first\
    \ <= t) {\n            left.push(priority(back_left.top().second));\n        \
    \    back_left.pop();\n        }\n        if (!right.empty()) {\n            int\
    \ v = right.top().second;\n            right.pop();\n            t = add(t, workers[v].inward);\n\
    \            ++returned;\n            ans.crossings.emplace_back(v, true);\n \
    \           if (free)\n                back_left.emplace(add(t, workers[v].unload),\
    \ v);\n        } else if (free && !left.empty()) {\n            int v = left.top().second;\n\
    \            left.pop();\n            --free;\n            t = add(t, workers[v].outward);\n\
    \            ans.crossings.emplace_back(v, false);\n            loaded.emplace(add(t,\
    \ workers[v].pickup), v);\n        } else {\n            U next = std::numeric_limits<U>::max();\n\
    \            if (free && !back_left.empty())\n                next = back_left.top().first;\n\
    \            if (!loaded.empty())\n                next = std::min(next, loaded.top().first);\n\
    \            t = next;\n        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PriorityBridgeRelay.hpp
  requiredBy:
  - tests/sequence_transport/batch06.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PriorityBridgeRelay.hpp
layout: document
title: "\u512A\u5148\u6761\u4EF6\u4ED8\u304D\u6392\u4ED6\u8CC7\u6E90\u3092\u5F80\u5FA9\
  \u3059\u308B\u30BF\u30B9\u30AF\u306E\u6700\u7D42\u5B8C\u4E86\u6642\u523B"
---

## 問題

左岸の作業員が右岸で箱を受け取り、左岸へ運ぶ。橋は一度に1人で、右岸待ち優先、同じ岸なら往復の通行時間の和が長い人・番号が大きい人の順とする。最後の箱が左岸へ着く時刻を求める。

## API

`priority_bridge_relay(boxes,workers)` は到着時刻・通行した作業員と方向の記録を返す。

各 worker は (往路,荷積み,復路,荷下ろし)。荷積み・荷下ろしは橋外で並行。crossings の bool は荷物を持って左岸に戻るときだけ true。最後の荷下ろし完了ではなく橋を渡り終えた時刻。

## 計算量

$B$ は箱数、$K$ は作業員数。 時間 $O((B+K)\log(K+1))$、領域 $O(B+K)$。

## なぜ正しいか

各岸の待機列を優先順位ヒープで、席を離れて作業中の人を完了時刻ヒープで管理する。橋が空いたらその時刻以下に作業を終えた全員を待機列へ移してから選ぶ。渡れる人がいないときだけ次の完了時刻まで進めれば、毎時刻の逐次シミュレーションと一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PriorityBridgeRelay.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<BridgeCarrier> w{BridgeCarrier{2,3,4,5}};auto s=priority_bridge_relay(1,w);
    assert(s && s->final_arrival==9);
}
~~~
{% endraw %}
