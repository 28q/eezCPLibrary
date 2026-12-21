---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_tree_path_palindrome_subsequence.cpp
    title: tests/daily_tree_path_palindrome_subsequence.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreePathPalindromeSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathPalindromeSubsequence.hpp
  bundledCode: "#line 2 \"daily/tree/TreePathPalindromeSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathPalindromeSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass TreePathPalindromeSubsequence {\n    using Cell\
    \ = std::uint16_t;\n    static constexpr Cell missing = std::numeric_limits<Cell>::max();\n\
    \    int n = 0, best = 0;\n    std::vector<Cell> hop, dp;\n\n    void check(int\
    \ u) const {\n        if (u < 0 || u >= n) throw std::out_of_range(\"tree palindrome\
    \ endpoint\");\n    }\n    int step(int u,int v) const { return hop[static_cast<std::size_t>(v)*n+u];\
    \ }\n    Cell& get(int u,int v) { return dp[index(u,v)]; }\n    Cell get(int u,int\
    \ v) const { return dp[index(u,v)]; }\n    static std::size_t index(int u,int\
    \ v) {\n        if (u > v) std::swap(u,v);\n        return static_cast<std::size_t>(v)*(v+1)/2+u;\n\
    \    }\n\npublic:\n    template<class Labels>\n    TreePathPalindromeSubsequence(const\
    \ Labels& labels,std::span<const std::pair<int,int>> edges) {\n        if (labels.size()\
    \ > missing) throw std::length_error(\"tree palindrome too many vertices\");\n\
    \        n = static_cast<int>(labels.size());\n        if (edges.size() != static_cast<std::size_t>(n\
    \ ? n-1 : 0))\n            throw std::invalid_argument(\"expected a tree\");\n\
    \        if (!n) return;\n        const std::size_t vn = n;\n        if (vn >\
    \ hop.max_size()/vn || vn+1 > dp.max_size()/vn)\n            throw std::length_error(\"\
    tree palindrome table\");\n        std::vector<std::vector<int>> g(n);\n     \
    \   for (auto [u,v] : edges) {\n            check(u); check(v);\n            g[u].push_back(v);\
    \ g[v].push_back(u);\n        }\n        hop.assign(vn*vn,missing);\n        std::vector<int>\
    \ visit;\n        visit.reserve(n);\n        for (int r = 0; r < n; ++r) {\n \
    \           auto* row = hop.data()+static_cast<std::size_t>(r)*vn;\n         \
    \   visit.clear(); visit.push_back(r); row[r] = static_cast<Cell>(r);\n      \
    \      for (std::size_t i = 0; i < visit.size(); ++i) {\n                const\
    \ int u = visit[i];\n                for (int v : g[u]) if (row[v] == missing)\
    \ { row[v] = static_cast<Cell>(u); visit.push_back(v); }\n            }\n    \
    \        if (visit.size() != vn) throw std::invalid_argument(\"expected a connected\
    \ tree\");\n        }\n\n        dp.assign(vn*(vn+1)/2,0);\n        best = 1;\n\
    \        for (int u = 0; u < n; ++u) get(u,u) = 1;\n        std::vector<std::pair<int,int>>\
    \ pending;\n        for (int u = 0; u < n; ++u) for (int v = u+1; v < n; ++v)\
    \ {\n            if (get(u,v)) continue;\n            pending.emplace_back(u,v);\n\
    \            while (!pending.empty()) {\n                const auto [a,b] = pending.back();\n\
    \                const int c = step(a,b), d = step(b,a);\n                if (!get(c,b))\
    \ { pending.emplace_back(c,b); continue; }\n                if (!get(a,d)) { pending.emplace_back(a,d);\
    \ continue; }\n                int j = std::max(get(c,b),get(a,d));\n        \
    \        if (labels[a] == labels[b]) {\n                    if (c == b) j = 2;\n\
    \                    else {\n                        if (!get(c,d)) { pending.emplace_back(c,d);\
    \ continue; }\n                        j = std::max(j,2+get(c,d));\n         \
    \           }\n                }\n                get(a,b) = static_cast<Cell>(j);\n\
    \                best = std::max(best,j);\n                pending.pop_back();\n\
    \            }\n        }\n    }\n\n    int size() const { return n; }\n    int\
    \ maximum_length() const { return best; }\n    int length(int u,int v) const {\
    \ check(u); check(v); return get(u,v); }\n    std::vector<int> subsequence(int\
    \ u,int v) const {\n        check(u); check(v);\n        std::vector<int> left,right;\n\
    \        left.reserve(get(u,v));\n        for (;;) {\n            if (u == v)\
    \ { left.push_back(u); break; }\n            const int a = step(u,v), b = step(v,u),\
    \ target = get(u,v);\n            if (get(a,v) == target) { u = a; continue; }\n\
    \            if (get(u,b) == target) { v = b; continue; }\n            left.push_back(u);\
    \ right.push_back(v);\n            if (a == v) break;\n            u = a; v =\
    \ b;\n        }\n        left.insert(left.end(),right.rbegin(),right.rend());\n\
    \        return left;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathPalindromeSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreePathPalindromeSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass TreePathPalindromeSubsequence {\n    using Cell\
    \ = std::uint16_t;\n    static constexpr Cell missing = std::numeric_limits<Cell>::max();\n\
    \    int n = 0, best = 0;\n    std::vector<Cell> hop, dp;\n\n    void check(int\
    \ u) const {\n        if (u < 0 || u >= n) throw std::out_of_range(\"tree palindrome\
    \ endpoint\");\n    }\n    int step(int u,int v) const { return hop[static_cast<std::size_t>(v)*n+u];\
    \ }\n    Cell& get(int u,int v) { return dp[index(u,v)]; }\n    Cell get(int u,int\
    \ v) const { return dp[index(u,v)]; }\n    static std::size_t index(int u,int\
    \ v) {\n        if (u > v) std::swap(u,v);\n        return static_cast<std::size_t>(v)*(v+1)/2+u;\n\
    \    }\n\npublic:\n    template<class Labels>\n    TreePathPalindromeSubsequence(const\
    \ Labels& labels,std::span<const std::pair<int,int>> edges) {\n        if (labels.size()\
    \ > missing) throw std::length_error(\"tree palindrome too many vertices\");\n\
    \        n = static_cast<int>(labels.size());\n        if (edges.size() != static_cast<std::size_t>(n\
    \ ? n-1 : 0))\n            throw std::invalid_argument(\"expected a tree\");\n\
    \        if (!n) return;\n        const std::size_t vn = n;\n        if (vn >\
    \ hop.max_size()/vn || vn+1 > dp.max_size()/vn)\n            throw std::length_error(\"\
    tree palindrome table\");\n        std::vector<std::vector<int>> g(n);\n     \
    \   for (auto [u,v] : edges) {\n            check(u); check(v);\n            g[u].push_back(v);\
    \ g[v].push_back(u);\n        }\n        hop.assign(vn*vn,missing);\n        std::vector<int>\
    \ visit;\n        visit.reserve(n);\n        for (int r = 0; r < n; ++r) {\n \
    \           auto* row = hop.data()+static_cast<std::size_t>(r)*vn;\n         \
    \   visit.clear(); visit.push_back(r); row[r] = static_cast<Cell>(r);\n      \
    \      for (std::size_t i = 0; i < visit.size(); ++i) {\n                const\
    \ int u = visit[i];\n                for (int v : g[u]) if (row[v] == missing)\
    \ { row[v] = static_cast<Cell>(u); visit.push_back(v); }\n            }\n    \
    \        if (visit.size() != vn) throw std::invalid_argument(\"expected a connected\
    \ tree\");\n        }\n\n        dp.assign(vn*(vn+1)/2,0);\n        best = 1;\n\
    \        for (int u = 0; u < n; ++u) get(u,u) = 1;\n        std::vector<std::pair<int,int>>\
    \ pending;\n        for (int u = 0; u < n; ++u) for (int v = u+1; v < n; ++v)\
    \ {\n            if (get(u,v)) continue;\n            pending.emplace_back(u,v);\n\
    \            while (!pending.empty()) {\n                const auto [a,b] = pending.back();\n\
    \                const int c = step(a,b), d = step(b,a);\n                if (!get(c,b))\
    \ { pending.emplace_back(c,b); continue; }\n                if (!get(a,d)) { pending.emplace_back(a,d);\
    \ continue; }\n                int j = std::max(get(c,b),get(a,d));\n        \
    \        if (labels[a] == labels[b]) {\n                    if (c == b) j = 2;\n\
    \                    else {\n                        if (!get(c,d)) { pending.emplace_back(c,d);\
    \ continue; }\n                        j = std::max(j,2+get(c,d));\n         \
    \           }\n                }\n                get(a,b) = static_cast<Cell>(j);\n\
    \                best = std::max(best,j);\n                pending.pop_back();\n\
    \            }\n        }\n    }\n\n    int size() const { return n; }\n    int\
    \ maximum_length() const { return best; }\n    int length(int u,int v) const {\
    \ check(u); check(v); return get(u,v); }\n    std::vector<int> subsequence(int\
    \ u,int v) const {\n        check(u); check(v);\n        std::vector<int> left,right;\n\
    \        left.reserve(get(u,v));\n        for (;;) {\n            if (u == v)\
    \ { left.push_back(u); break; }\n            const int a = step(u,v), b = step(v,u),\
    \ target = get(u,v);\n            if (get(a,v) == target) { u = a; continue; }\n\
    \            if (get(u,b) == target) { v = b; continue; }\n            left.push_back(u);\
    \ right.push_back(v);\n            if (a == v) break;\n            u = a; v =\
    \ b;\n        }\n        left.insert(left.end(),right.rbegin(),right.rend());\n\
    \        return left;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreePathPalindromeSubsequence.hpp
  requiredBy:
  - tests/daily_tree_path_palindrome_subsequence.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreePathPalindromeSubsequence.hpp
layout: document
title: "\u6728\u30D1\u30B9\u4E0A\u306E\u6700\u9577\u56DE\u6587\u90E8\u5206\u5217 (TreePathPalindromeSubsequence)"
---

頂点に文字が書かれた木と頂点対が与えられる。二頂点のパスを順に読んでできる列の、最長回文部分列の長さと一例を求める。

## 問題例

パス上の文字を飛ばして選び、前から読んでも後ろから読んでも同じになる最長の列を作る。全パスでの最長値は [Codeforces 1771D](https://codeforces.com/problemset/problem/1771/D) の形式。

## API

- `TreePathPalindromeSubsequence(labels,edges)`: 頂点順のラベルを渡す。ラベルは等値比較できればよい。連結な無向木を受け取る。構築後はラベルを参照しません。空の木は作れますが、有効な頂点照会はありません。
- `length(u,v)` は両端を含むパス上の最長回文部分列長。`subsequence(u,v)` は実際に選んだ頂点を `u` から `v` への順で返す。連続部分列とは異なる。どちらも範囲外の端点は `std::out_of_range`。
- `maximum_length()` は全パス中の最長値（空の木では 0）。頂点数は 65535 以下だが、実用上の上限は利用可能メモリによる。前処理表だけで $N^2+N(N+1)/2$ 個の 16 ビット要素を保持します。

## 計算量

前処理 $O(N^2)$、長さ $O(1)$、復元 $O(L)$、領域 $O(N^2)$。
$N$ は頂点数、$L$ は復元対象のパスの頂点数。ラベルの等値比較は定数時間とします。 C++20、AVX2 不要です。

両端の片方を捨てる遷移と、両端のラベルが等しい場合に両方を選ぶ遷移を比較する。各頂点対から一歩進む頂点を先に求め、短いパスの結果を共有する。

```cpp
#include "daily/tree/TreePathPalindromeSubsequence.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<char> labels{'a','b','c','a'};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3} };
        const TreePathPalindromeSubsequence x(labels,edges);
        assert(x.length(0,3) == 3 && x.subsequence(3,0).size() == 3);
}
```
