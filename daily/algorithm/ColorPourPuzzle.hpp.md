---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch07.cpp
    title: tests/sequence_transport/batch07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ColorPourPuzzle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorPourPuzzle.hpp
  bundledCode: "#line 2 \"daily/algorithm/ColorPourPuzzle.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorPourPuzzle.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ColorPourPuzzle.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/ColorPourPuzzle.hpp\"\
    \n#include <optional>\n#include <map>\n#include <utility>\nnamespace eez::daily\
    \ {\n// Tubes are bottom first. Always pour as much of the top run as fits.\n\
    inline std::optional<std::vector<std::pair<int, int>>>\ncolor_pour_puzzle(const\
    \ std::vector<std::vector<int>> &p, const std::vector<std::vector<int>> &q,\n\
    \                  int capacity, std::size_t limit = 100000) {\n    using namespace\
    \ transport_detail;\n    check(capacity >= 0 && p.size() == q.size() && limit\
    \ > 0);\n    int n = size(p.size());\n    if (n > 16 || capacity > 16)\n     \
    \   throw std::length_error(\"color pour dimensions\");\n    std::vector<int>\
    \ a, b;\n    for (auto &v : p) {\n        check(v.size() <= std::size_t(capacity));\n\
    \        a.insert(a.end(), v.begin(), v.end());\n    }\n    for (auto &v : q)\
    \ {\n        check(v.size() <= std::size_t(capacity));\n        b.insert(b.end(),\
    \ v.begin(), v.end());\n    }\n    std::sort(a.begin(), a.end());\n    std::sort(b.begin(),\
    \ b.end());\n    if (a != b)\n        return std::nullopt;\n    using M = std::pair<int,\
    \ int>;\n    using S = std::vector<std::vector<int>>;\n    std::map<S, std::size_t>\
    \ id;\n    id[p] = 0;\n    std::vector<S> states{p};\n    std::vector<std::pair<std::size_t,\
    \ M>> pred(1);\n    for (std::size_t pos = 0; pos < states.size(); ++pos) {\n\
    \        S s = states[pos];\n        if (s == q) {\n            std::vector<M>\
    \ out;\n            for (auto x = pos; x; x = pred[x].first)\n               \
    \ out.push_back(pred[x].second);\n            std::reverse(out.begin(), out.end());\n\
    \            return out;\n        }\n        for (int i = 0; i < n; ++i)\n   \
    \         if (!s[i].empty())\n                for (int j = 0; j < n; ++j)\n  \
    \                  if (i != j && int(s[j].size()) < capacity &&\n            \
    \            (s[j].empty() || s[j].back() == s[i].back())) {\n               \
    \         S t = s;\n                        int c = t[i].back();\n           \
    \             while (int(t[j].size()) < capacity && !t[i].empty() && t[i].back()\
    \ == c) {\n                            t[j].push_back(c);\n                  \
    \          t[i].pop_back();\n                        }\n                     \
    \   if (id.contains(t))\n                            continue;\n             \
    \           if (states.size() >= limit)\n                            throw std::length_error(\"\
    color pour state budget\");\n                        id[t] = states.size();\n\
    \                        states.push_back(std::move(t));\n                   \
    \     pred.push_back({pos, {i, j}});\n                    }\n    }\n    return\
    \ std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorPourPuzzle.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ColorPourPuzzle.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <map>\n#include\
    \ <utility>\nnamespace eez::daily {\n// Tubes are bottom first. Always pour as\
    \ much of the top run as fits.\ninline std::optional<std::vector<std::pair<int,\
    \ int>>>\ncolor_pour_puzzle(const std::vector<std::vector<int>> &p, const std::vector<std::vector<int>>\
    \ &q,\n                  int capacity, std::size_t limit = 100000) {\n    using\
    \ namespace transport_detail;\n    check(capacity >= 0 && p.size() == q.size()\
    \ && limit > 0);\n    int n = size(p.size());\n    if (n > 16 || capacity > 16)\n\
    \        throw std::length_error(\"color pour dimensions\");\n    std::vector<int>\
    \ a, b;\n    for (auto &v : p) {\n        check(v.size() <= std::size_t(capacity));\n\
    \        a.insert(a.end(), v.begin(), v.end());\n    }\n    for (auto &v : q)\
    \ {\n        check(v.size() <= std::size_t(capacity));\n        b.insert(b.end(),\
    \ v.begin(), v.end());\n    }\n    std::sort(a.begin(), a.end());\n    std::sort(b.begin(),\
    \ b.end());\n    if (a != b)\n        return std::nullopt;\n    using M = std::pair<int,\
    \ int>;\n    using S = std::vector<std::vector<int>>;\n    std::map<S, std::size_t>\
    \ id;\n    id[p] = 0;\n    std::vector<S> states{p};\n    std::vector<std::pair<std::size_t,\
    \ M>> pred(1);\n    for (std::size_t pos = 0; pos < states.size(); ++pos) {\n\
    \        S s = states[pos];\n        if (s == q) {\n            std::vector<M>\
    \ out;\n            for (auto x = pos; x; x = pred[x].first)\n               \
    \ out.push_back(pred[x].second);\n            std::reverse(out.begin(), out.end());\n\
    \            return out;\n        }\n        for (int i = 0; i < n; ++i)\n   \
    \         if (!s[i].empty())\n                for (int j = 0; j < n; ++j)\n  \
    \                  if (i != j && int(s[j].size()) < capacity &&\n            \
    \            (s[j].empty() || s[j].back() == s[i].back())) {\n               \
    \         S t = s;\n                        int c = t[i].back();\n           \
    \             while (int(t[j].size()) < capacity && !t[i].empty() && t[i].back()\
    \ == c) {\n                            t[j].push_back(c);\n                  \
    \          t[i].pop_back();\n                        }\n                     \
    \   if (id.contains(t))\n                            continue;\n             \
    \           if (states.size() >= limit)\n                            throw std::length_error(\"\
    color pour state budget\");\n                        id[t] = states.size();\n\
    \                        states.push_back(std::move(t));\n                   \
    \     pred.push_back({pos, {i, j}});\n                    }\n    }\n    return\
    \ std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ColorPourPuzzle.hpp
  requiredBy:
  - tests/sequence_transport/batch07.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ColorPourPuzzle.hpp
layout: document
title: "\u5BB9\u91CF\u4ED8\u304D\u30B9\u30BF\u30C3\u30AF\u306E\u540C\u5024\u63A5\u5C3E\
  \u8F9E\u79FB\u9001\u306B\u3088\u308B\u6700\u77ED\u914D\u7F6E\u5909\u63DB"
---

## 問題

同容量の筒の色列と目標配置に対し、最上部の同色層を空か同色の筒へ入るだけ注ぐ最短手順を求める。

## API

`color_pour_puzzle(p,q,capacity,limit=100000)` は最短の注ぎ元・注ぎ先列、不能なら `nullopt`を返す。

筒は底から順、番号付き。筒数・容量は各16以下、状態上限超過は length_error。

## 計算量

S は生成状態数、K は筒数、B は筒数と球数の和。 時間 $O(SK^2B\log(S+1))$、領域 $O(SB)$。

## なぜ正しいか

配置から全合法な一手を列挙し、幅優先順で初めて目標に到達した深さを返す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ColorPourPuzzle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=color_pour_puzzle({ {0,0},{} },{ {},{0,0} },2); assert(p && p->size()==1);
}
~~~
{% endraw %}
