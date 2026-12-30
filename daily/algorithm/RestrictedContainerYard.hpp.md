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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedContainerYard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestrictedContainerYard.hpp
  bundledCode: "#line 2 \"daily/algorithm/RestrictedContainerYard.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestrictedContainerYard.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedContainerYard.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/RestrictedContainerYard.hpp\"\
    \n#include <optional>\n#include <map>\n#include <utility>\nnamespace eez::daily\
    \ {\n// Retrieve 0,1,... in order. Only the blocker atop the current requested\
    \ stack may be relocated.\ninline std::optional<std::vector<std::pair<int, int>>>\n\
    restricted_container_yard(const std::vector<std::vector<int>> &piles, int height,\n\
    \                          std::size_t max_states = 100000) {\n    using namespace\
    \ transport_detail;\n    check(height >= 0 && max_states > 0);\n    int k = size(piles.size());\n\
    \    if (k > 16)\n        throw std::length_error(\"yard: at most 16 stacks\"\
    );\n    int n = 0;\n    for (auto &v : piles) {\n        check(v.size() <= std::size_t(height));\n\
    \        if (v.size() > 16 || n > 16 - int(v.size()))\n            throw std::length_error(\"\
    yard: at most 16 containers\");\n        n += int(v.size());\n    }\n    std::vector<bool>\
    \ seen_id(n);\n    for (auto &v : piles)\n        for (int x : v) {\n        \
    \    check(x >= 0 && x < n && !seen_id[x]);\n            seen_id[x] = true;\n\
    \        }\n    using State = std::vector<std::vector<int>>;\n    auto drain =\
    \ [&](State &s, int &want) {\n        while (want < n) {\n            bool found\
    \ = false;\n            for (auto &v : s)\n                if (!v.empty() && v.back()\
    \ == want) {\n                    v.pop_back();\n                    ++want;\n\
    \                    found = true;\n                    break;\n             \
    \   }\n            if (!found)\n                break;\n        }\n    };\n  \
    \  struct Node {\n        State s;\n        int next, from, to;\n        std::size_t\
    \ prev;\n    };\n    State initial = piles;\n    int first = 0;\n    drain(initial,\
    \ first);\n    std::vector<Node> queue{{initial, first, -1, -1, 0}};\n    std::map<State,\
    \ bool> seen{{initial, true}};\n    for (std::size_t i = 0; i < queue.size();\
    \ ++i) {\n        const int want = queue[i].next;\n        if (want == n) {\n\
    \            std::vector<std::pair<int, int>> ans;\n            for (auto j =\
    \ i; j; j = queue[j].prev)\n                ans.emplace_back(queue[j].from, queue[j].to);\n\
    \            std::reverse(ans.begin(), ans.end());\n            return ans;\n\
    \        }\n        const State s = queue[i].s;\n        int src = 0;\n      \
    \  while (std::find(s[src].begin(), s[src].end(), want) == s[src].end())\n   \
    \         ++src;\n        for (int dest = 0; dest < k; ++dest)\n            if\
    \ (src != dest && s[dest].size() < std::size_t(height)) {\n                State\
    \ y = s;\n                y[dest].push_back(y[src].back());\n                y[src].pop_back();\n\
    \                int at = want;\n                drain(y, at);\n             \
    \   if (!seen.count(y)) {\n                    if (queue.size() == max_states)\n\
    \                        throw std::length_error(\"yard search state limit\");\n\
    \                    seen.emplace(y, true);\n                    queue.push_back({std::move(y),\
    \ at, src, dest, i});\n                }\n            }\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestrictedContainerYard.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedContainerYard.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <map>\n#include\
    \ <utility>\nnamespace eez::daily {\n// Retrieve 0,1,... in order. Only the blocker\
    \ atop the current requested stack may be relocated.\ninline std::optional<std::vector<std::pair<int,\
    \ int>>>\nrestricted_container_yard(const std::vector<std::vector<int>> &piles,\
    \ int height,\n                          std::size_t max_states = 100000) {\n\
    \    using namespace transport_detail;\n    check(height >= 0 && max_states >\
    \ 0);\n    int k = size(piles.size());\n    if (k > 16)\n        throw std::length_error(\"\
    yard: at most 16 stacks\");\n    int n = 0;\n    for (auto &v : piles) {\n   \
    \     check(v.size() <= std::size_t(height));\n        if (v.size() > 16 || n\
    \ > 16 - int(v.size()))\n            throw std::length_error(\"yard: at most 16\
    \ containers\");\n        n += int(v.size());\n    }\n    std::vector<bool> seen_id(n);\n\
    \    for (auto &v : piles)\n        for (int x : v) {\n            check(x >=\
    \ 0 && x < n && !seen_id[x]);\n            seen_id[x] = true;\n        }\n   \
    \ using State = std::vector<std::vector<int>>;\n    auto drain = [&](State &s,\
    \ int &want) {\n        while (want < n) {\n            bool found = false;\n\
    \            for (auto &v : s)\n                if (!v.empty() && v.back() ==\
    \ want) {\n                    v.pop_back();\n                    ++want;\n  \
    \                  found = true;\n                    break;\n               \
    \ }\n            if (!found)\n                break;\n        }\n    };\n    struct\
    \ Node {\n        State s;\n        int next, from, to;\n        std::size_t prev;\n\
    \    };\n    State initial = piles;\n    int first = 0;\n    drain(initial, first);\n\
    \    std::vector<Node> queue{{initial, first, -1, -1, 0}};\n    std::map<State,\
    \ bool> seen{{initial, true}};\n    for (std::size_t i = 0; i < queue.size();\
    \ ++i) {\n        const int want = queue[i].next;\n        if (want == n) {\n\
    \            std::vector<std::pair<int, int>> ans;\n            for (auto j =\
    \ i; j; j = queue[j].prev)\n                ans.emplace_back(queue[j].from, queue[j].to);\n\
    \            std::reverse(ans.begin(), ans.end());\n            return ans;\n\
    \        }\n        const State s = queue[i].s;\n        int src = 0;\n      \
    \  while (std::find(s[src].begin(), s[src].end(), want) == s[src].end())\n   \
    \         ++src;\n        for (int dest = 0; dest < k; ++dest)\n            if\
    \ (src != dest && s[dest].size() < std::size_t(height)) {\n                State\
    \ y = s;\n                y[dest].push_back(y[src].back());\n                y[src].pop_back();\n\
    \                int at = want;\n                drain(y, at);\n             \
    \   if (!seen.count(y)) {\n                    if (queue.size() == max_states)\n\
    \                        throw std::length_error(\"yard search state limit\");\n\
    \                    seen.emplace(y, true);\n                    queue.push_back({std::move(y),\
    \ at, src, dest, i});\n                }\n            }\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RestrictedContainerYard.hpp
  requiredBy:
  - tests/sequence_transport/batch06.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RestrictedContainerYard.hpp
layout: document
title: "\u5BB9\u91CF\u5236\u9650\u4ED8\u304D\u8907\u6570\u30B9\u30BF\u30C3\u30AF\u306E\
  \u6307\u5B9A\u9806\u524A\u9664\u3092\u5B9F\u73FE\u3059\u308B\u6700\u5C11\u79FB\u3057\
  \u66FF\u3048"
---

## 問題

高さ上限がある複数の積み山に番号0からのコンテナがある。番号順に搬出し、次の番号をふさぐ山の最上段だけを他の山へ移す条件で、積み替え回数を最小化する。

## API

`restricted_container_yard(piles,height,max_states=100000)` は可否・最少回数の積み替え元と先を返す。

各山は底から上。全番号は0からの重複なしで16個まで、山も16本まで。露出した次番号は無料で搬出し、その後に返された (元山,先山) を順に実行する。一般の自由な積み替えモデルではない。探索上限超過は length_error。

## 計算量

$S$ は訪れた正規配置数、$K$ は山数、$N$ は箱数。 時間 $O(SK(KN+(K+N)\log(S+1)))$、領域 $O(S(K+N))$。

## なぜ正しいか

無料の搬出が可能なら先に全て行い、次の番号がふさがれた状態だけを正規形として記録する。1遷移ではその山の最上段を空きのある別の山に置く。以後同じ正規配置からは同じ搬出が可能なため、幅優先探索の距離が積み替えの最少回数である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RestrictedContainerYard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<int>> stacks{std::vector<int>{0,1},std::vector<int>{}};
    auto p=restricted_container_yard(stacks,2);assert(p && p->size()==1);
}
~~~
{% endraw %}
