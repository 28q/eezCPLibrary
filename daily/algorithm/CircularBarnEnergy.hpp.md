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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBarnEnergy.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBarnEnergy.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularBarnEnergy.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBarnEnergy.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBarnEnergy.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/CircularBarnEnergy.hpp\"\
    \n#include <deque>\n#include <optional>\nnamespace eez::daily {\nstruct CircularBarnPlan\
    \ {\n    struct Load {\n        int from, to;\n        std::uint32_t count;\n\
    \    };\n    std::uint64_t energy = 0;\n    std::vector<Load> assignments;\n};\n\
    // Clockwise-only assignment; moving one individually charged token d stops costs\
    \ d squared.\ninline std::optional<CircularBarnPlan> circular_barn_energy(std::span<const\
    \ std::uint32_t> p,\n                                                        \
    \    std::span<const std::uint32_t> q) {\n    using namespace transport_detail;\n\
    \    using I = std::int64_t;\n    check(p.size() == q.size());\n    int n = size(p.size());\n\
    \    I balance = 0, low = 0;\n    int cut = 0;\n    for (int i = 0; i < n; ++i)\
    \ {\n        balance += I(p[i]) - q[i];\n        if (balance < low) {\n      \
    \      low = balance;\n            cut = i + 1;\n        }\n    }\n    if (balance\
    \ != 0)\n        return std::nullopt;\n    if (cut == n)\n        cut = 0;\n \
    \   CircularBarnPlan ans;\n    std::deque<std::pair<int, std::uint32_t>> fifo;\n\
    \    for (int k = 0, i = cut; k < n; ++k, i = i + 1 == n ? 0 : i + 1) {\n    \
    \    if (p[i])\n            fifo.emplace_back(i, p[i]);\n        auto need = q[i];\n\
    \        while (need) {\n            auto &[j, left] = fifo.front();\n       \
    \     auto x = std::min(left, need);\n            U d = i >= j ? i - j : U(n)\
    \ - j + i, cost = d * d;\n            if (cost && x > (std::numeric_limits<U>::max()\
    \ - ans.energy) / cost)\n                throw std::overflow_error(\"barn energy\"\
    );\n            ans.energy += U(x) * cost;\n            ans.assignments.push_back({j,\
    \ i, x});\n            left -= x;\n            need -= x;\n            if (!left)\n\
    \                fifo.pop_front();\n        }\n    }\n    return ans;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBarnEnergy.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBarnEnergy.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <deque>\n#include <optional>\n\
    namespace eez::daily {\nstruct CircularBarnPlan {\n    struct Load {\n       \
    \ int from, to;\n        std::uint32_t count;\n    };\n    std::uint64_t energy\
    \ = 0;\n    std::vector<Load> assignments;\n};\n// Clockwise-only assignment;\
    \ moving one individually charged token d stops costs d squared.\ninline std::optional<CircularBarnPlan>\
    \ circular_barn_energy(std::span<const std::uint32_t> p,\n                   \
    \                                         std::span<const std::uint32_t> q) {\n\
    \    using namespace transport_detail;\n    using I = std::int64_t;\n    check(p.size()\
    \ == q.size());\n    int n = size(p.size());\n    I balance = 0, low = 0;\n  \
    \  int cut = 0;\n    for (int i = 0; i < n; ++i) {\n        balance += I(p[i])\
    \ - q[i];\n        if (balance < low) {\n            low = balance;\n        \
    \    cut = i + 1;\n        }\n    }\n    if (balance != 0)\n        return std::nullopt;\n\
    \    if (cut == n)\n        cut = 0;\n    CircularBarnPlan ans;\n    std::deque<std::pair<int,\
    \ std::uint32_t>> fifo;\n    for (int k = 0, i = cut; k < n; ++k, i = i + 1 ==\
    \ n ? 0 : i + 1) {\n        if (p[i])\n            fifo.emplace_back(i, p[i]);\n\
    \        auto need = q[i];\n        while (need) {\n            auto &[j, left]\
    \ = fifo.front();\n            auto x = std::min(left, need);\n            U d\
    \ = i >= j ? i - j : U(n) - j + i, cost = d * d;\n            if (cost && x >\
    \ (std::numeric_limits<U>::max() - ans.energy) / cost)\n                throw\
    \ std::overflow_error(\"barn energy\");\n            ans.energy += U(x) * cost;\n\
    \            ans.assignments.push_back({j, i, x});\n            left -= x;\n \
    \           need -= x;\n            if (!left)\n                fifo.pop_front();\n\
    \        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CircularBarnEnergy.hpp
  requiredBy:
  - tests/sequence_transport/batch03.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularBarnEnergy.hpp
layout: document
title: "\u5186\u74B0\u3067\u99D2\u3092\u6642\u8A08\u56DE\u308A\u306B\u914D\u308A\u79FB\
  \u52D5\u8DDD\u96E2\u306E\u4E8C\u4E57\u548C\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

## 問題

各位置の供給個数 $P$ と需要個数 $Q$ が与えられる。各駒を時計回りに割り当てるとき、個別の移動距離の二乗和を最小にする。

## API

`circular_barn_energy(p,q)` は最小エネルギーと供給元・需要先の数量対応を返す。

入力数は uint32_t。総数違いは nullopt。最小費用が uint64_t を越えると overflow_error。assignments は (from,to,count) で、個数分に展開しない。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

累積供給差分が最小の位置で円環を切れば、時計回りに読む全接頭辞の供給が需要以上になる。円環を周期的な直線に展開すると、出発順と逆になった2つの到着を交換しても順方向の条件を壊さず、二乗和は増えない。順対応のうち切断点をまたぐ個数が最小のものは各出発に最も早い到着を対応させる。これが展開後のFIFO割当で、切断点をまたぐ必要もない。[USACO Circular Barn](https://usaco.org/index.php?cpid=621&page=viewproblem2) は各需要が1の例。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularBarnEnergy.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> p{2,0,0}, q{0,1,1};
    auto s=circular_barn_energy(p,q);assert(s && s->energy==5);
}
~~~
{% endraw %}
