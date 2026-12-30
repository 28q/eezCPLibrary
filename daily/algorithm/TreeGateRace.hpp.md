---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch10.cpp
    title: tests/sequence_transport/batch10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreeGateRace.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeGateRace.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreeGateRace.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeGateRace.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeGateRace.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/TreeGateRace.hpp\"\
    \nnamespace eez::daily {\nstruct TreeGateReward {\n    std::int64_t reward_twice;\n\
    \    std::vector<int> path;\n};\ninline TreeGateReward tree_gate_race(std::span<const\
    \ int> parent, std::span<const int> reward,\n                                \
    \     int rival) {\n    using namespace transport_detail;\n    Tree t(parent);\n\
    \    check(reward.size() == parent.size() && rival >= 0 && rival < t.n);\n   \
    \ std::vector<int> when(t.n, -1);\n    int tm = 0;\n    for (int u = rival; u\
    \ >= 0; u = parent[u])\n        when[u] = tm++;\n    std::vector<std::int64_t>\
    \ sum(t.n);\n    int best = -1;\n    for (int u : t.order) {\n        int d =\
    \ t.depth[u];\n        std::int64_t gain = when[u] < 0 || d < when[u] ? 2 * std::int64_t(reward[u])\n\
    \                            : d == when[u]             ? reward[u]\n        \
    \                                               : 0;\n        sum[u] = (u == t.root\
    \ ? 0 : sum[parent[u]]) + gain;\n        if (t.child[u].empty() && (best < 0 ||\
    \ sum[u] > sum[best]))\n            best = u;\n    }\n    TreeGateReward ans{sum[best],\
    \ {}};\n    for (int u = best; u >= 0; u = parent[u])\n        ans.path.push_back(u);\n\
    \    std::reverse(ans.path.begin(), ans.path.end());\n    return ans;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeGateRace.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeGateRace.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\nstruct TreeGateReward\
    \ {\n    std::int64_t reward_twice;\n    std::vector<int> path;\n};\ninline TreeGateReward\
    \ tree_gate_race(std::span<const int> parent, std::span<const int> reward,\n \
    \                                    int rival) {\n    using namespace transport_detail;\n\
    \    Tree t(parent);\n    check(reward.size() == parent.size() && rival >= 0 &&\
    \ rival < t.n);\n    std::vector<int> when(t.n, -1);\n    int tm = 0;\n    for\
    \ (int u = rival; u >= 0; u = parent[u])\n        when[u] = tm++;\n    std::vector<std::int64_t>\
    \ sum(t.n);\n    int best = -1;\n    for (int u : t.order) {\n        int d =\
    \ t.depth[u];\n        std::int64_t gain = when[u] < 0 || d < when[u] ? 2 * std::int64_t(reward[u])\n\
    \                            : d == when[u]             ? reward[u]\n        \
    \                                               : 0;\n        sum[u] = (u == t.root\
    \ ? 0 : sum[parent[u]]) + gain;\n        if (t.child[u].empty() && (best < 0 ||\
    \ sum[u] > sum[best]))\n            best = u;\n    }\n    TreeGateReward ans{sum[best],\
    \ {}};\n    for (int u = best; u >= 0; u = parent[u])\n        ans.path.push_back(u);\n\
    \    std::reverse(ans.path.begin(), ans.path.end());\n    return ans;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreeGateRace.hpp
  requiredBy:
  - tests/sequence_transport/batch10.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreeGateRace.hpp
layout: document
title: "\u6839\u8449\u30D1\u30B9\u3068\u56FA\u5B9A\u7956\u5148\u30D1\u30B9\u306E\u5148\
  \u7740\u6642\u523B\u306B\u5FDC\u3058\u305F\u9802\u70B9\u5831\u916C\u6700\u5927\u5316"
---

## 問題


木上で一方は根から葉へのパス、もう一方は指定頂点から根へのパスを、それぞれ1時刻に1辺ずつ進む。各頂点の報酬は先着した側が全額、同時到着なら半額を得る。 根から葉へ進む側の最大報酬の2倍 `reward_twice` と実際のパス `path` を返す。

## API

`tree_gate_race(parent,reward,rival)` は最大利益の2倍 reward_twice と実際の根から葉への pathを返す。

待機不可。負の報酬は通行費。奇数や負値の同着も浮動小数点を使わず表す。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

相手の訪問時刻は祖先列上で一意。主人公の訪問時刻も深さで一意なので、各頂点の有効報酬を先に決め、根から葉までの最大経路和を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeGateRace.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto x=tree_gate_race(std::vector<int>{-1,0,1},std::vector<int>{4,6,8},2); assert(x.reward_twice==14);
}
~~~
{% endraw %}
