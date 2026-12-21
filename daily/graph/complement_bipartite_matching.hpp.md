---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/complement_bipartite_matching.cpp
    title: tests/complement_bipartite_matching.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/complement_bipartite_matching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/complement_bipartite_matching.hpp
  bundledCode: "#line 2 \"daily/graph/complement_bipartite_matching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/complement_bipartite_matching.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct ComplementBipartiteMatching\
    \ {\n    int size = 0;\n    std::vector<int> left, right; // partner on the other\
    \ side, or -1\n};\n\n// Every pair of left/right vertices is allowed, except the\
    \ listed pairs.\n// Duplicate forbidden pairs have no effect.\ninline ComplementBipartiteMatching\
    \ complement_bipartite_matching(\n    int l, int r, const std::vector<std::pair<int,\
    \ int>>& forbidden) {\n    if (l < 0 || r < 0) throw std::invalid_argument(\"\
    negative side size\");\n    std::vector<std::vector<int>> blocked(l);\n    for\
    \ (auto [u, v] : forbidden) {\n        if (u < 0 || u >= l || v < 0 || v >= r)\
    \ throw std::out_of_range(\"forbidden endpoint\");\n        blocked[u].push_back(v);\n\
    \    }\n    for (auto& row : blocked) {\n        std::sort(row.begin(), row.end());\n\
    \        row.erase(std::unique(row.begin(), row.end()), row.end());\n    }\n \
    \   ComplementBipartiteMatching ans{0, std::vector<int>(l, -1), std::vector<int>(r,\
    \ -1)};\n    if (!l || !r) return ans;\n    std::vector<int> next(r), dl(l), dr(r),\
    \ queue;\n    queue.reserve(l);\n\n    // Find and erase the next allowed right\
    \ vertex from an ordered list.\n    // Each left vertex has its own cursors, suspended\
    \ across deeper DFS levels.\n    auto take = [&](int u, int& head, int& prev,\
    \ std::size_t& at) {\n        const auto& row = blocked[u];\n        for (;;)\
    \ {\n            int& link = prev < 0 ? head : next[prev];\n            const\
    \ int v = link;\n            if (v < 0) return -1;\n            while (at < row.size()\
    \ && row[at] < v) ++at;\n            if (at < row.size() && row[at] == v) prev\
    \ = v;\n            else {\n                link = next[v];\n                return\
    \ v;\n            }\n        }\n    };\n\n    struct Frame { int u, prev = -1,\
    \ pick = -1; std::size_t at = 0; };\n    std::vector<Frame> stack;\n    std::vector<std::pair<int,\
    \ int>> changes;\n    for (;;) {\n        // BFS using one list of right vertices\
    \ whose layer is still unknown.\n        std::fill(dl.begin(), dl.end(), -1);\n\
    \        std::fill(dr.begin(), dr.end(), -1);\n        std::iota(next.begin(),\
    \ next.end(), 1);\n        next.back() = -1;\n        int unseen = 0, last = -1;\n\
    \        queue.clear();\n        for (int u = 0; u < l; ++u) if (ans.left[u] <\
    \ 0) {\n            dl[u] = 0;\n            queue.push_back(u);\n        }\n \
    \       for (std::size_t i = 0; i < queue.size(); ++i) {\n            const int\
    \ u = queue[i], d = dl[u];\n            if (last >= 0 && d > last) break;\n  \
    \          int prev = -1;\n            std::size_t at = 0;\n            for (int\
    \ v; (v = take(u, unseen, prev, at)) >= 0;) {\n                dr[v] = d;\n  \
    \              const int w = ans.right[v];\n                if (w < 0) last =\
    \ d;\n                else if (dl[w] < 0 && last < 0) {\n                    dl[w]\
    \ = d + 1;\n                    queue.push_back(w);\n                }\n     \
    \       }\n        }\n        if (last < 0) return ans;\n\n        // One consumable\
    \ list per layer. The matching stays frozen throughout\n        // DFS, so a matched\
    \ right vertex has a unique successor on the left.\n        std::vector<int> head(std::size_t(last)\
    \ + 1, -1);\n        for (int v = r; v-- > 0;) {\n            const int d = dr[v];\n\
    \            if (d < 0 || d > last || ((d == last) != (ans.right[v] < 0))) continue;\n\
    \            next[v] = head[d];\n            head[d] = v;\n        }\n       \
    \ changes.clear();\n        for (int u = 0; u < l; ++u) if (ans.left[u] < 0) {\n\
    \            stack.push_back({u});\n            while (!stack.empty()) {\n   \
    \             auto& f = stack.back();\n                const int v = take(f.u,\
    \ head[dl[f.u]], f.prev, f.at);\n                if (v < 0) {\n              \
    \      stack.pop_back();\n                    continue;\n                }\n \
    \               f.pick = v;\n                // Once tried, v leads only to a\
    \ dead end or a reserved path.\n                if (ans.right[v] >= 0) {\n   \
    \                 stack.push_back({ans.right[v]});\n                } else {\n\
    \                    for (const auto& x : stack) changes.emplace_back(x.u, x.pick);\n\
    \                    stack.clear();\n                    ++ans.size;\n       \
    \         }\n            }\n        }\n        for (auto [u, v] : changes) {\n\
    \            ans.left[u] = v;\n            ans.right[v] = u;\n        }\n    }\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/complement_bipartite_matching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/complement_bipartite_matching.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct ComplementBipartiteMatching\
    \ {\n    int size = 0;\n    std::vector<int> left, right; // partner on the other\
    \ side, or -1\n};\n\n// Every pair of left/right vertices is allowed, except the\
    \ listed pairs.\n// Duplicate forbidden pairs have no effect.\ninline ComplementBipartiteMatching\
    \ complement_bipartite_matching(\n    int l, int r, const std::vector<std::pair<int,\
    \ int>>& forbidden) {\n    if (l < 0 || r < 0) throw std::invalid_argument(\"\
    negative side size\");\n    std::vector<std::vector<int>> blocked(l);\n    for\
    \ (auto [u, v] : forbidden) {\n        if (u < 0 || u >= l || v < 0 || v >= r)\
    \ throw std::out_of_range(\"forbidden endpoint\");\n        blocked[u].push_back(v);\n\
    \    }\n    for (auto& row : blocked) {\n        std::sort(row.begin(), row.end());\n\
    \        row.erase(std::unique(row.begin(), row.end()), row.end());\n    }\n \
    \   ComplementBipartiteMatching ans{0, std::vector<int>(l, -1), std::vector<int>(r,\
    \ -1)};\n    if (!l || !r) return ans;\n    std::vector<int> next(r), dl(l), dr(r),\
    \ queue;\n    queue.reserve(l);\n\n    // Find and erase the next allowed right\
    \ vertex from an ordered list.\n    // Each left vertex has its own cursors, suspended\
    \ across deeper DFS levels.\n    auto take = [&](int u, int& head, int& prev,\
    \ std::size_t& at) {\n        const auto& row = blocked[u];\n        for (;;)\
    \ {\n            int& link = prev < 0 ? head : next[prev];\n            const\
    \ int v = link;\n            if (v < 0) return -1;\n            while (at < row.size()\
    \ && row[at] < v) ++at;\n            if (at < row.size() && row[at] == v) prev\
    \ = v;\n            else {\n                link = next[v];\n                return\
    \ v;\n            }\n        }\n    };\n\n    struct Frame { int u, prev = -1,\
    \ pick = -1; std::size_t at = 0; };\n    std::vector<Frame> stack;\n    std::vector<std::pair<int,\
    \ int>> changes;\n    for (;;) {\n        // BFS using one list of right vertices\
    \ whose layer is still unknown.\n        std::fill(dl.begin(), dl.end(), -1);\n\
    \        std::fill(dr.begin(), dr.end(), -1);\n        std::iota(next.begin(),\
    \ next.end(), 1);\n        next.back() = -1;\n        int unseen = 0, last = -1;\n\
    \        queue.clear();\n        for (int u = 0; u < l; ++u) if (ans.left[u] <\
    \ 0) {\n            dl[u] = 0;\n            queue.push_back(u);\n        }\n \
    \       for (std::size_t i = 0; i < queue.size(); ++i) {\n            const int\
    \ u = queue[i], d = dl[u];\n            if (last >= 0 && d > last) break;\n  \
    \          int prev = -1;\n            std::size_t at = 0;\n            for (int\
    \ v; (v = take(u, unseen, prev, at)) >= 0;) {\n                dr[v] = d;\n  \
    \              const int w = ans.right[v];\n                if (w < 0) last =\
    \ d;\n                else if (dl[w] < 0 && last < 0) {\n                    dl[w]\
    \ = d + 1;\n                    queue.push_back(w);\n                }\n     \
    \       }\n        }\n        if (last < 0) return ans;\n\n        // One consumable\
    \ list per layer. The matching stays frozen throughout\n        // DFS, so a matched\
    \ right vertex has a unique successor on the left.\n        std::vector<int> head(std::size_t(last)\
    \ + 1, -1);\n        for (int v = r; v-- > 0;) {\n            const int d = dr[v];\n\
    \            if (d < 0 || d > last || ((d == last) != (ans.right[v] < 0))) continue;\n\
    \            next[v] = head[d];\n            head[d] = v;\n        }\n       \
    \ changes.clear();\n        for (int u = 0; u < l; ++u) if (ans.left[u] < 0) {\n\
    \            stack.push_back({u});\n            while (!stack.empty()) {\n   \
    \             auto& f = stack.back();\n                const int v = take(f.u,\
    \ head[dl[f.u]], f.prev, f.at);\n                if (v < 0) {\n              \
    \      stack.pop_back();\n                    continue;\n                }\n \
    \               f.pick = v;\n                // Once tried, v leads only to a\
    \ dead end or a reserved path.\n                if (ans.right[v] >= 0) {\n   \
    \                 stack.push_back({ans.right[v]});\n                } else {\n\
    \                    for (const auto& x : stack) changes.emplace_back(x.u, x.pick);\n\
    \                    stack.clear();\n                    ++ans.size;\n       \
    \         }\n            }\n        }\n        for (auto [u, v] : changes) {\n\
    \            ans.left[u] = v;\n            ans.right[v] = u;\n        }\n    }\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/complement_bipartite_matching.hpp
  requiredBy:
  - tests/complement_bipartite_matching.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/complement_bipartite_matching.hpp
layout: document
title: "\u4E8C\u90E8\u88DC\u30B0\u30E9\u30D5\u306E\u6700\u5927\u30DE\u30C3\u30C1\u30F3\
  \u30B0"
---

「組めない」左右の組だけを入力し、それ以外の全ての組を辺とみなす。
許可辺を明示せず、マッチングの最大サイズと実際のペアを求める。

## API

- `complement_bipartite_matching(l, r, forbidden)`：左 $l$ 頂点、右 $r$ 頂点。
  `forbidden` は禁止する端点の組の `std::vector<std::pair<int,int>>`。
  番号は左右それぞれ 0 始まり。重複は無視する。
- 戻り値の `size` が最大サイズ。`left[u]` と `right[v]` が
  反対側の相手の番号。未マッチの頂点では `-1`。
- 頂点数 0 の側があってもよい。負の頂点数は `std::invalid_argument`、
  範囲外の端点は `std::out_of_range`。

```cpp
#include "daily/graph/complement_bipartite_matching.hpp"

int main() {
    using eez::daily::complement_bipartite_matching;
    auto m = complement_bipartite_matching(2, 2, { {0, 0}, {1, 1} });
    return m.size == 2 && m.left[0] == 1 && m.left[1] == 0 ? 0 : 1;
}
```

### 原理と計算量

Hopcroft–Karp 法を使う。フェーズ中はマッチングを固定する。
BFS では未発見の右頂点を昇順のリストで管理し、禁止先と突き合わせて
許可する頂点だけを発見・削除する。最短増加路の層に分けてから、
DFS で使い終えた右頂点を再利用せず、頂点素な増加路を集めて一度に反映する。

禁止組の入力数を $F$、総頂点数を $V=l+r$ とする。
整列に $O(F\log F)$、各フェーズに $O(V+F)$。
全体で $O((V+F)\sqrt{V}+F\log F)$、空間は $O(V+F)$。
