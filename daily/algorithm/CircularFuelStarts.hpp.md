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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularFuelStarts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularFuelStarts.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularFuelStarts.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularFuelStarts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularFuelStarts.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/CircularFuelStarts.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\n// For every starting station:\
    \ minimum initial fuel for one clockwise lap with a finite tank.\ninline std::vector<std::optional<std::uint32_t>>\n\
    circular_fuel_starts(std::span<const std::uint32_t> refill, std::span<const std::uint32_t>\
    \ cost,\n                     std::uint32_t cap) {\n    using I = std::int64_t;\n\
    \    transport_detail::check(refill.size() == cost.size());\n    const auto n\
    \ = refill.size();\n    struct Part {\n        I need, delta, top;\n        bool\
    \ ok;\n    };\n    Part identity{0, 0, cap, true}, no{0, 0, 0, false};\n    auto\
    \ then = [&](Part a, Part b) {\n        if (!a.ok || !b.ok || a.top < b.need)\n\
    \            return no;\n        I need = std::max(a.need, b.need - a.delta);\n\
    \        if (need > cap)\n            return no;\n        return Part{need, std::min(I(cap),\
    \ a.delta + b.delta), std::min(b.top, a.top + b.delta), true};\n    };\n    auto\
    \ station = [&](std::size_t i) {\n        I gain = std::min(refill[i], cap), w\
    \ = cost[i];\n        return w > cap ? no : Part{std::max<I>(0, w - gain), gain\
    \ - w, I(cap) - w, true};\n    };\n    std::vector<Part> suffix(n + 1, identity);\n\
    \    for (std::size_t i = n; i--;)\n        suffix[i] = then(station(i), suffix[i\
    \ + 1]);\n    std::vector<std::optional<std::uint32_t>> ans(n);\n    auto prefix\
    \ = identity;\n    for (std::size_t i = 0; i < n; ++i) {\n        auto s = then(suffix[i],\
    \ prefix);\n        if (s.ok)\n            ans[i] = static_cast<std::uint32_t>(s.need);\n\
    \        prefix = then(prefix, station(i));\n    }\n    return ans;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularFuelStarts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularFuelStarts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\n// For every starting station: minimum initial fuel for one clockwise lap\
    \ with a finite tank.\ninline std::vector<std::optional<std::uint32_t>>\ncircular_fuel_starts(std::span<const\
    \ std::uint32_t> refill, std::span<const std::uint32_t> cost,\n              \
    \       std::uint32_t cap) {\n    using I = std::int64_t;\n    transport_detail::check(refill.size()\
    \ == cost.size());\n    const auto n = refill.size();\n    struct Part {\n   \
    \     I need, delta, top;\n        bool ok;\n    };\n    Part identity{0, 0, cap,\
    \ true}, no{0, 0, 0, false};\n    auto then = [&](Part a, Part b) {\n        if\
    \ (!a.ok || !b.ok || a.top < b.need)\n            return no;\n        I need =\
    \ std::max(a.need, b.need - a.delta);\n        if (need > cap)\n            return\
    \ no;\n        return Part{need, std::min(I(cap), a.delta + b.delta), std::min(b.top,\
    \ a.top + b.delta), true};\n    };\n    auto station = [&](std::size_t i) {\n\
    \        I gain = std::min(refill[i], cap), w = cost[i];\n        return w > cap\
    \ ? no : Part{std::max<I>(0, w - gain), gain - w, I(cap) - w, true};\n    };\n\
    \    std::vector<Part> suffix(n + 1, identity);\n    for (std::size_t i = n; i--;)\n\
    \        suffix[i] = then(station(i), suffix[i + 1]);\n    std::vector<std::optional<std::uint32_t>>\
    \ ans(n);\n    auto prefix = identity;\n    for (std::size_t i = 0; i < n; ++i)\
    \ {\n        auto s = then(suffix[i], prefix);\n        if (s.ok)\n          \
    \  ans[i] = static_cast<std::uint32_t>(s.need);\n        prefix = then(prefix,\
    \ station(i));\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CircularFuelStarts.hpp
  requiredBy:
  - tests/sequence_transport/batch03.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularFuelStarts.hpp
layout: document
title: "\u6709\u9650\u30BF\u30F3\u30AF\u3067\u4E00\u5468\u3059\u308B\u6700\u5C0F\u51FA\
  \u767A\u71C3\u6599\u3092\u5168\u99C5\u3067\u6C42\u3081\u308B"
---

## 問題

円形の道の各駅に補給量と次駅までの消費量が与えられる。タンク容量を越えた補給は捨て、各出発駅から一周するための最小初期燃料を求める。

## API

`circular_fuel_starts(refill,cost,cap)` は駅ごとの最小初期燃料または不可能を返す。

各値は uint32_t。各駅では補給してから走る。答えが0なら空タンクで出発できる。補給後でも走れない区間があればその出発駅の答えは nullopt。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

区間を「初期燃料の下限、増減量、終了時の上限」で表す。定義域内の終了燃料は min(上限, 初期値+増減)。前半の出力を後半の必要量以上にする下限を逆算すると同じ表現で連結できる。各駅の接尾辞と接頭辞を連結すれば、全出発点を線形で判定できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularFuelStarts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> gas{3,0}, travel{1,2};
    auto s=circular_fuel_starts(gas,travel,3);assert(s[0]==0 && s[1]==2);
}
~~~
{% endraw %}
