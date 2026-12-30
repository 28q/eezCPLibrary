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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoundRobinTickets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundRobinTickets.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoundRobinTickets.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundRobinTickets.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundRobinTickets.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/RoundRobinTickets.hpp\"\
    \nnamespace eez::daily {\n// All clients queue at time zero. One ticket per tick\
    \ then go to the back if more are needed.\ninline std::vector<std::uint64_t> round_robin_tickets(std::span<const\
    \ std::uint32_t> need) {\n    using namespace transport_detail;\n    int n = size(need.size());\n\
    \    std::vector<int> ord;\n    for (int i = 0; i < n; ++i)\n        if (need[i])\n\
    \            ord.push_back(i);\n    std::sort(ord.begin(), ord.end(), [&](int\
    \ a, int b) { return need[a] < need[b]; });\n    std::vector<int> bit(std::size_t(n)\
    \ + 1);\n    auto add = [&](std::size_t i, int v) {\n        for (++i; i < bit.size();\
    \ i += i & -i)\n            bit[i] += v;\n    };\n    auto prefix = [&](std::size_t\
    \ i) {\n        int s = 0;\n        for (++i; i; i -= i & -i)\n            s +=\
    \ bit[i];\n        return s;\n    };\n    for (int i : ord)\n        add(i, 1);\n\
    \    std::vector<U> ans(n);\n    U small = 0;\n    for (std::size_t j = 0; j <\
    \ ord.size();) {\n        std::size_t k = j;\n        auto val = need[ord[j]];\n\
    \        while (k < ord.size() && need[ord[k]] == val)\n            ++k;\n   \
    \     U before = small + U(ord.size() - j) * (val - 1);\n        for (auto i =\
    \ j; i < k; ++i) {\n            int id = ord[i];\n            ans[id] = before\
    \ + prefix(id);\n        }\n        for (auto i = j; i < k; ++i)\n           \
    \ add(ord[i], -1);\n        small += U(k - j) * val;\n        j = k;\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundRobinTickets.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundRobinTickets.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\n// All clients\
    \ queue at time zero. One ticket per tick then go to the back if more are needed.\n\
    inline std::vector<std::uint64_t> round_robin_tickets(std::span<const std::uint32_t>\
    \ need) {\n    using namespace transport_detail;\n    int n = size(need.size());\n\
    \    std::vector<int> ord;\n    for (int i = 0; i < n; ++i)\n        if (need[i])\n\
    \            ord.push_back(i);\n    std::sort(ord.begin(), ord.end(), [&](int\
    \ a, int b) { return need[a] < need[b]; });\n    std::vector<int> bit(std::size_t(n)\
    \ + 1);\n    auto add = [&](std::size_t i, int v) {\n        for (++i; i < bit.size();\
    \ i += i & -i)\n            bit[i] += v;\n    };\n    auto prefix = [&](std::size_t\
    \ i) {\n        int s = 0;\n        for (++i; i; i -= i & -i)\n            s +=\
    \ bit[i];\n        return s;\n    };\n    for (int i : ord)\n        add(i, 1);\n\
    \    std::vector<U> ans(n);\n    U small = 0;\n    for (std::size_t j = 0; j <\
    \ ord.size();) {\n        std::size_t k = j;\n        auto val = need[ord[j]];\n\
    \        while (k < ord.size() && need[ord[k]] == val)\n            ++k;\n   \
    \     U before = small + U(ord.size() - j) * (val - 1);\n        for (auto i =\
    \ j; i < k; ++i) {\n            int id = ord[i];\n            ans[id] = before\
    \ + prefix(id);\n        }\n        for (auto i = j; i < k; ++i)\n           \
    \ add(ord[i], -1);\n        small += U(k - j) * val;\n        j = k;\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RoundRobinTickets.hpp
  requiredBy:
  - tests/sequence_transport/batch10.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoundRobinTickets.hpp
layout: document
title: "\u5DE1\u56DE\u30AD\u30E5\u30FC\u3067\u306E\u56FA\u5B9A\u5FC5\u8981\u56DE\u6570\
  \u306E\u5404\u8981\u7D20\u5B8C\u4E86\u6642\u523B"
---

## 問題

各客の必要チケット枚数に対し、先頭が1枚受け取り、未完了なら最後尾に回る。全員の完了時刻を枚数に比例せず求める。

## API

`round_robin_tickets(need)` は元の客番号順の完了時刻列を返す。

開始時刻0、1枚に1単位時間。0枚の客は時刻0で完了。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

k 枚必要な客は k 周目に完了する。前の k−1 周までの総発券数に、自分までに残っている客数を加える。枚数順と Fenwick 木で後者を数える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoundRobinTickets.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=round_robin_tickets(std::vector<std::uint32_t>{2,3,2}); assert(t[0]==4 && t[2]==6);
}
~~~
{% endraw %}
