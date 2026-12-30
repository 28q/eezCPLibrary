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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LineMachineBalance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineMachineBalance.hpp
  bundledCode: "#line 2 \"daily/algorithm/LineMachineBalance.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineMachineBalance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineMachineBalance.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/LineMachineBalance.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\n// One item per nonempty vertex\
    \ may be sent to one neighbor per synchronous step.\ninline std::optional<std::int64_t>\
    \ line_machine_balance(std::span<const std::uint32_t> stock) {\n    using I =\
    \ std::int64_t;\n    const int n = transport_detail::size(stock.size());\n   \
    \ if (!n)\n        return 0;\n    I total = 0;\n    for (auto x : stock)\n   \
    \     total += x;\n    if (total % n)\n        return std::nullopt;\n    const\
    \ I mean = total / n;\n    I net = 0, steps = 0;\n    for (auto x : stock) {\n\
    \        I surplus = I(x) - mean;\n        net += surplus;\n        steps = std::max({steps,\
    \ surplus, net, -net});\n    }\n    return steps;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineMachineBalance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineMachineBalance.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\n// One item per nonempty vertex may be sent to one neighbor per synchronous\
    \ step.\ninline std::optional<std::int64_t> line_machine_balance(std::span<const\
    \ std::uint32_t> stock) {\n    using I = std::int64_t;\n    const int n = transport_detail::size(stock.size());\n\
    \    if (!n)\n        return 0;\n    I total = 0;\n    for (auto x : stock)\n\
    \        total += x;\n    if (total % n)\n        return std::nullopt;\n    const\
    \ I mean = total / n;\n    I net = 0, steps = 0;\n    for (auto x : stock) {\n\
    \        I surplus = I(x) - mean;\n        net += surplus;\n        steps = std::max({steps,\
    \ surplus, net, -net});\n    }\n    return steps;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LineMachineBalance.hpp
  requiredBy:
  - tests/sequence_transport/batch03.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LineMachineBalance.hpp
layout: document
title: "\u96A3\u63A5\u8981\u7D20\u3078\u306E\u540C\u6642\u5358\u4F4D\u79FB\u9001\u3067\
  \u5168\u8981\u7D20\u3092\u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u6642\u523B"
---

## 問題


非負整数列が与えられる。各整数時刻に各位置は開始時の残量から高々一単位を左右いずれかの隣へ送れる。 全成分を同値にする最少時刻を求める。不可能なら解なし。

## API

`line_machine_balance(stock)` は最少ラウンド数、均等化できなければ不可能を返す。

stock は uint32_t 列。空列は0。合計が台数で割り切れなければ nullopt。目標が一様であることが重要で、任意の目標配置にこの式を流用できない。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(1)$。

## なぜ正しいか

目標平均からの過不足を d、境界を横切る正味流量を d の接頭辞和とする。片方の境界を流れる量の絶対値と、両側へ送る頂点の送出合計が下界になる。平均が正なら各機械には目標分の在庫がある。流量の向きに必要回数だけ上流と同時に中継できるため、直進区間の流量と分岐点の送出合計の最大がちょうど完了時間となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineMachineBalance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> p{1,0,5};
    assert(line_machine_balance(p)==3);
}
~~~
{% endraw %}
