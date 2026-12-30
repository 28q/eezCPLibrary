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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoadSignRemoval.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadSignRemoval.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoadSignRemoval.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadSignRemoval.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadSignRemoval.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/RoadSignRemoval.hpp\"\
    \nnamespace eez::daily {\nstruct SignRemovalPlan {\n    std::uint64_t time;\n\
    \    std::vector<int> kept;\n};\ninline SignRemovalPlan road_sign_removal(std::span<const\
    \ int> pos,\n                                         std::span<const std::uint32_t>\
    \ minutes, int length, int k,\n                                         std::size_t\
    \ budget = 10000000) {\n    using namespace transport_detail;\n    int n = size(pos.size());\n\
    \    check(n > 0 && pos.size() == minutes.size() && pos[0] == 0 && length > pos.back()\
    \ && k >= 0);\n    for (int i = 1; i < n; ++i)\n        check(pos[i - 1] < pos[i]);\n\
    \    k = std::min(k, n - 1);\n    if (std::size_t(n) + 1 > budget / (std::size_t(k)\
    \ + 1))\n        throw std::length_error(\"sign budget\");\n    U inf = ~U(0);\n\
    \    std::vector<std::vector<U>> d(n + 1, std::vector<U>(k + 1, inf));\n    std::vector<std::vector<int>>\
    \ prev(n + 1, std::vector<int>(k + 1, -1));\n    d[0][0] = 0;\n    for (int j\
    \ = 1; j <= n; ++j)\n        for (int i = j - 1; i >= 0 && j - i - 1 <= k; --i)\
    \ {\n            int erased = j - i - 1;\n            U fee = U((j == n ? length\
    \ : pos[j]) - pos[i]) * minutes[i];\n            for (int x = 0; x + erased <=\
    \ k; ++x)\n                if (d[i][x] != inf && d[i][x] + fee < d[j][x + erased])\
    \ {\n                    d[j][x + erased] = d[i][x] + fee;\n                 \
    \   prev[j][x + erased] = i;\n                }\n        }\n    int x = int(std::min_element(d[n].begin(),\
    \ d[n].end()) - d[n].begin());\n    SignRemovalPlan ans{d[n][x], {}};\n    int\
    \ j = n;\n    while (j) {\n        int i = prev[j][x];\n        ans.kept.push_back(i);\n\
    \        x -= j - i - 1;\n        j = i;\n    }\n    std::reverse(ans.kept.begin(),\
    \ ans.kept.end());\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadSignRemoval.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadSignRemoval.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\nstruct SignRemovalPlan\
    \ {\n    std::uint64_t time;\n    std::vector<int> kept;\n};\ninline SignRemovalPlan\
    \ road_sign_removal(std::span<const int> pos,\n                              \
    \           std::span<const std::uint32_t> minutes, int length, int k,\n     \
    \                                    std::size_t budget = 10000000) {\n    using\
    \ namespace transport_detail;\n    int n = size(pos.size());\n    check(n > 0\
    \ && pos.size() == minutes.size() && pos[0] == 0 && length > pos.back() && k >=\
    \ 0);\n    for (int i = 1; i < n; ++i)\n        check(pos[i - 1] < pos[i]);\n\
    \    k = std::min(k, n - 1);\n    if (std::size_t(n) + 1 > budget / (std::size_t(k)\
    \ + 1))\n        throw std::length_error(\"sign budget\");\n    U inf = ~U(0);\n\
    \    std::vector<std::vector<U>> d(n + 1, std::vector<U>(k + 1, inf));\n    std::vector<std::vector<int>>\
    \ prev(n + 1, std::vector<int>(k + 1, -1));\n    d[0][0] = 0;\n    for (int j\
    \ = 1; j <= n; ++j)\n        for (int i = j - 1; i >= 0 && j - i - 1 <= k; --i)\
    \ {\n            int erased = j - i - 1;\n            U fee = U((j == n ? length\
    \ : pos[j]) - pos[i]) * minutes[i];\n            for (int x = 0; x + erased <=\
    \ k; ++x)\n                if (d[i][x] != inf && d[i][x] + fee < d[j][x + erased])\
    \ {\n                    d[j][x + erased] = d[i][x] + fee;\n                 \
    \   prev[j][x + erased] = i;\n                }\n        }\n    int x = int(std::min_element(d[n].begin(),\
    \ d[n].end()) - d[n].begin());\n    SignRemovalPlan ans{d[n][x], {}};\n    int\
    \ j = n;\n    while (j) {\n        int i = prev[j][x];\n        ans.kept.push_back(i);\n\
    \        x -= j - i - 1;\n        j = i;\n    }\n    std::reverse(ans.kept.begin(),\
    \ ans.kept.end());\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RoadSignRemoval.hpp
  requiredBy:
  - tests/sequence_transport/batch09.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoadSignRemoval.hpp
layout: document
title: "\u9AD8\u3005 K \u70B9\u3092\u524A\u9664\u3059\u308B\u533A\u5206\u4E00\u5B9A\
  \u30B3\u30B9\u30C8\u306E\u6700\u5C0F\u7A4D\u5206\u5024"
---

## 問題

各標識の座標と、その先の単位距離当たり所要時間から、高々 K 枚の途中標識を撤去したときの最短走行時間を求める。

## API

`road_sign_removal(pos,minutes,length,k,budget=10000000)` は最短時間と残す元標識番号列を返す。

先頭標識は座標0で撤去不可。標識は厳密昇順、終点は最後の標識より先。

## 計算量

N は標識数、K は撤去枠。 時間 $O(N(K+1)^2)$、領域 $O(N(K+1))$。

## なぜ正しいか

連続して残る二つの標識を決めれば、その間の撤去数と区間全体の所要時間が決まる。最後に残した位置と使用撤去数のDPで全候補を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoadSignRemoval.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=road_sign_removal(std::vector<int>{0,5},std::vector<std::uint32_t>{1,9},10,1); assert(a.time==10);
}
~~~
{% endraw %}
