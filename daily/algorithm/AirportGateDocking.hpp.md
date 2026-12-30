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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AirportGateDocking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AirportGateDocking.hpp
  bundledCode: "#line 2 \"daily/algorithm/AirportGateDocking.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AirportGateDocking.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AirportGateDocking.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/AirportGateDocking.hpp\"\
    \nnamespace eez::daily {\n// On arrival aircraft i needs an unused gate in [1,max_gate[i]].\
    \ Stop on the first failed docking.\ninline std::vector<int> airport_gate_docking(int\
    \ gates, std::span<const int> max_gate) {\n    using namespace transport_detail;\n\
    \    check(gates >= 0);\n    for (int x : max_gate)\n        check(x >= 0 && x\
    \ <= gates);\n    std::vector<int> rep(std::size_t(gates) + 1), lo(rep.size());\n\
    \    std::vector<std::size_t> sz(rep.size(), 1);\n    for (std::size_t i = 0;\
    \ i < rep.size(); ++i)\n        rep[i] = lo[i] = int(i);\n    auto find = [&](int\
    \ x) {\n        while (rep[x] != x) {\n            rep[x] = rep[rep[x]];\n   \
    \         x = rep[x];\n        }\n        return x;\n    };\n    std::vector<int>\
    \ ans;\n    for (int bound : max_gate) {\n        int a = find(bound), gate =\
    \ lo[a];\n        if (gate == 0)\n            break;\n        ans.push_back(gate);\n\
    \        int b = find(gate - 1), low = lo[b];\n        if (sz[a] < sz[b])\n  \
    \          std::swap(a, b);\n        rep[b] = a;\n        sz[a] += sz[b];\n  \
    \      lo[a] = low;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AirportGateDocking.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AirportGateDocking.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\n// On arrival aircraft\
    \ i needs an unused gate in [1,max_gate[i]]. Stop on the first failed docking.\n\
    inline std::vector<int> airport_gate_docking(int gates, std::span<const int> max_gate)\
    \ {\n    using namespace transport_detail;\n    check(gates >= 0);\n    for (int\
    \ x : max_gate)\n        check(x >= 0 && x <= gates);\n    std::vector<int> rep(std::size_t(gates)\
    \ + 1), lo(rep.size());\n    std::vector<std::size_t> sz(rep.size(), 1);\n   \
    \ for (std::size_t i = 0; i < rep.size(); ++i)\n        rep[i] = lo[i] = int(i);\n\
    \    auto find = [&](int x) {\n        while (rep[x] != x) {\n            rep[x]\
    \ = rep[rep[x]];\n            x = rep[x];\n        }\n        return x;\n    };\n\
    \    std::vector<int> ans;\n    for (int bound : max_gate) {\n        int a =\
    \ find(bound), gate = lo[a];\n        if (gate == 0)\n            break;\n   \
    \     ans.push_back(gate);\n        int b = find(gate - 1), low = lo[b];\n   \
    \     if (sz[a] < sz[b])\n            std::swap(a, b);\n        rep[b] = a;\n\
    \        sz[a] += sz[b];\n        lo[a] = low;\n    }\n    return ans;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AirportGateDocking.hpp
  requiredBy:
  - tests/sequence_transport/batch09.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AirportGateDocking.hpp
layout: document
title: "\u672A\u5272\u5F53\u6574\u6570\u67A0\u3078\u306E\u500B\u5225\u4E0A\u9650\u4ED8\
  \u304D\u9010\u6B21\u5272\u5F53\u306E\u6700\u9577\u63A5\u982D\u8F9E"
---

## 問題

機体ごとに利用できるゲートが 1 から指定上限までである。ゲート再利用なしで、最初に着陸不能になるまでに処理できる最長接頭列を求める。

## API

`airport_gate_docking(gates,max_gate)` は処理できた各機体の割当ゲート列を返す。

ゲートは1始まり。上限0の機体はどこにも入れない。途中の機体を飛ばせない。

## 計算量

G はゲート数、N は機体数。 時間 $O(G+N\alpha(G+2))$、領域 $O(G+N)$。

## なぜ正しいか

各機体を空いている最大の適格ゲートに割り当てると、より厳しい上限の将来の機体に低いゲートを温存できる。連続使用済み区間を併合すると次に空くゲートを高速に引ける。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AirportGateDocking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=airport_gate_docking(3,std::vector<int>{2,2,2}); assert(a.size()==2 && a[0]==2 && a[1]==1);
}
~~~
{% endraw %}
