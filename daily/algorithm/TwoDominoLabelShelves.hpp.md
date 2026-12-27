---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_24.cpp
    title: tests/multiset_expansion_24.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_24_samples.cpp
    title: tests/multiset_expansion_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDominoLabelShelves.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDominoLabelShelves.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoDominoLabelShelves.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDominoLabelShelves.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<unsigned>>\ntwo_domino_label_shelves(std::span<const\
    \ std::pair<std::int64_t, std::int64_t>> a) {\n    std::map<std::int64_t, std::pair<std::size_t,\
    \ unsigned>> seen;\n    std::vector<std::vector<std::size_t>> adj(a.size());\n\
    \    for (std::size_t i = 0; i < a.size(); ++i) {\n        auto [x, y] = a[i];\n\
    \        if (x == y)\n            return std::nullopt;\n        for (auto v :\
    \ {x, y}) {\n            auto &p = seen[v];\n            if (p.second >= 2)\n\
    \                return std::nullopt;\n            if (p.second) {\n         \
    \       adj[i].push_back(p.first);\n                adj[p.first].push_back(i);\n\
    \            }\n            p = {i, p.second + 1};\n        }\n    }\n    std::vector<unsigned>\
    \ col(a.size(), 2);\n    for (std::size_t i = 0; i < a.size(); ++i)\n        if\
    \ (col[i] == 2) {\n            col[i] = 0;\n            std::vector<std::size_t>\
    \ q{i};\n            for (std::size_t k = 0; k < q.size(); ++k) {\n          \
    \      auto u = q[k];\n                for (auto v : adj[u]) {\n             \
    \       if (col[v] == col[u])\n                        return std::nullopt;\n\
    \                    if (col[v] == 2) {\n                        col[v] = 1 -\
    \ col[u];\n                        q.push_back(v);\n                    }\n  \
    \              }\n            }\n        }\n    return col;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDominoLabelShelves.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDominoLabelShelves.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<unsigned>>\ntwo_domino_label_shelves(std::span<const\
    \ std::pair<std::int64_t, std::int64_t>> a) {\n    std::map<std::int64_t, std::pair<std::size_t,\
    \ unsigned>> seen;\n    std::vector<std::vector<std::size_t>> adj(a.size());\n\
    \    for (std::size_t i = 0; i < a.size(); ++i) {\n        auto [x, y] = a[i];\n\
    \        if (x == y)\n            return std::nullopt;\n        for (auto v :\
    \ {x, y}) {\n            auto &p = seen[v];\n            if (p.second >= 2)\n\
    \                return std::nullopt;\n            if (p.second) {\n         \
    \       adj[i].push_back(p.first);\n                adj[p.first].push_back(i);\n\
    \            }\n            p = {i, p.second + 1};\n        }\n    }\n    std::vector<unsigned>\
    \ col(a.size(), 2);\n    for (std::size_t i = 0; i < a.size(); ++i)\n        if\
    \ (col[i] == 2) {\n            col[i] = 0;\n            std::vector<std::size_t>\
    \ q{i};\n            for (std::size_t k = 0; k < q.size(); ++k) {\n          \
    \      auto u = q[k];\n                for (auto v : adj[u]) {\n             \
    \       if (col[v] == col[u])\n                        return std::nullopt;\n\
    \                    if (col[v] == 2) {\n                        col[v] = 1 -\
    \ col[u];\n                        q.push_back(v);\n                    }\n  \
    \              }\n            }\n        }\n    return col;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoDominoLabelShelves.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoDominoLabelShelves.hpp
layout: document
title: "\u4E21\u7AEF\u306B\u756A\u53F7\u3092\u6301\u3064\u672D\u3092\u3001\u540C\u3058\
  \u756A\u53F7\u304C\u91CD\u306A\u3089\u306A\u3044\u4E8C\u3064\u306E\u68DA\u3078\u5206\
  \u3051\u308B"
---

各札には番号が二つ記される。全札をいずれかの棚に置き、一本の棚に同じ番号の出現が二つ以上あってはいけない。 二分できるなら各札の棚番号を、できないなら解なしを返す。

## API

`two_domino_label_shelves(dominoes)`。任意の符号付き64ビットラベル。自己対は不可能。空入力は空の割当。

~~~cpp
#include "daily/algorithm/TwoDominoLabelShelves.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int64_t,std::int64_t>> d{ {1,2},{2,3},{3,1} }; assert(!two_domino_label_shelves(d));
}
~~~

## 正当性と計算量

番号は合わせて二回までしか使えず、二回使われる番号の二枚は反対の棚に置く必要がある。これらの相違制約だけを辺としたグラフを二色に塗ることが必要十分。

札数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
