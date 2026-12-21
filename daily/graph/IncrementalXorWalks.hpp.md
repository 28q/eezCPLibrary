---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_incremental_xor_walks.cpp
    title: tests/daily_incremental_xor_walks.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/IncrementalXorWalks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalXorWalks.hpp
  bundledCode: "#line 2 \"daily/graph/IncrementalXorWalks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalXorWalks.hpp.html\n\
    #include <bit>\n#include <concepts>\n#include <cstddef>\n#include <limits>\n#include\
    \ <numeric>\n#include <optional>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<std::unsigned_integral\
    \ Word>\nrequires (!std::same_as<Word,bool> && std::same_as<Word,std::remove_cv_t<Word>>)\n\
    struct XorWalkSpace {\n    Word offset;\n    std::vector<Word> pivots; // Nonzero\
    \ echelon rows, in decreasing leading-bit order.\n\n    int rank() const { return\
    \ static_cast<int>(pivots.size()); }\n    Word minimum() const {\n        Word\
    \ x = offset;\n        for (Word w : pivots) if ((x^w) < x) x ^= w;\n        return\
    \ x;\n    }\n    Word maximum() const {\n        Word x = offset;\n        for\
    \ (Word w : pivots) if ((x^w) > x) x ^= w;\n        return x;\n    }\n    bool\
    \ contains(Word value) const {\n        Word x = value^offset;\n        for (Word\
    \ w : pivots) if ((x^w) < x) x ^= w;\n        return !x;\n    }\n    std::optional<Word>\
    \ kth(Word k) const {\n        int r = rank();\n        if (r < std::numeric_limits<Word>::digits\
    \ && (k>>r)) return std::nullopt;\n        Word x = offset;\n        for (Word\
    \ w : pivots) {\n            const int b = std::bit_width(w)-1;\n            if\
    \ (((x>>b)^(k>>--r))&Word{1}) x ^= w;\n        }\n        return x;\n    }\n};\n\
    \ntemplate<std::unsigned_integral Word>\nrequires (!std::same_as<Word,bool> &&\
    \ std::same_as<Word,std::remove_cv_t<Word>>)\nclass IncrementalXorWalks {\n  \
    \  std::vector<int> parent,size;\n    std::vector<Word> potential;\n    std::vector<std::vector<Word>>\
    \ basis;\n\n    static std::size_t checked(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative XOR walk graph size\");\n        return n;\n\
    \    }\n    std::pair<int,Word> find(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= parent.size())\n            throw std::out_of_range(\"XOR walk vertex\");\n\
    \        Word sum = 0;\n        while (parent[v] != v) { sum ^= potential[v];\
    \ v = parent[v]; }\n        return {v,sum};\n    }\n    static void add_row(std::vector<Word>&\
    \ rows,Word x) {\n        for (auto it = rows.begin(); x && it != rows.end();\
    \ ++it) {\n            const int a = std::bit_width(x),b = std::bit_width(*it);\n\
    \            if (a > b) { rows.insert(it,x); return; }\n            if (a == b)\
    \ x ^= *it;\n        }\n        if (x) rows.push_back(x);\n    }\n\npublic:\n\
    \    explicit IncrementalXorWalks(int n) : parent(checked(n)),size(n,1),potential(n),basis(n)\
    \ {\n        std::iota(parent.begin(),parent.end(),0);\n    }\n    void insert(int\
    \ u,int v,Word label) {\n        auto [a,x] = find(u);\n        auto [b,y] = find(v);\n\
    \        const Word relation = x^y^label;\n        if (a == b) { add_row(basis[a],relation);\
    \ return; }\n        if (size[a] < size[b]) std::swap(a,b);\n        parent[b]\
    \ = a;\n        size[a] += size[b];\n        potential[b] = relation;\n      \
    \  if (basis[a].size() < basis[b].size()) basis[a].swap(basis[b]);\n        for\
    \ (Word w : basis[b]) add_row(basis[a],w);\n        std::vector<Word>().swap(basis[b]);\n\
    \    }\n    // All XORs obtainable by arbitrary walks, including repeated edges.\n\
    \    std::optional<XorWalkSpace<Word>> query(int u,int v) const {\n        const\
    \ auto [a,x] = find(u);\n        const auto [b,y] = find(v);\n        if (a !=\
    \ b) return std::nullopt;\n        return XorWalkSpace<Word>{static_cast<Word>(x^y),basis[a]};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalXorWalks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/IncrementalXorWalks.hpp.html\n\
    #include <bit>\n#include <concepts>\n#include <cstddef>\n#include <limits>\n#include\
    \ <numeric>\n#include <optional>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<std::unsigned_integral\
    \ Word>\nrequires (!std::same_as<Word,bool> && std::same_as<Word,std::remove_cv_t<Word>>)\n\
    struct XorWalkSpace {\n    Word offset;\n    std::vector<Word> pivots; // Nonzero\
    \ echelon rows, in decreasing leading-bit order.\n\n    int rank() const { return\
    \ static_cast<int>(pivots.size()); }\n    Word minimum() const {\n        Word\
    \ x = offset;\n        for (Word w : pivots) if ((x^w) < x) x ^= w;\n        return\
    \ x;\n    }\n    Word maximum() const {\n        Word x = offset;\n        for\
    \ (Word w : pivots) if ((x^w) > x) x ^= w;\n        return x;\n    }\n    bool\
    \ contains(Word value) const {\n        Word x = value^offset;\n        for (Word\
    \ w : pivots) if ((x^w) < x) x ^= w;\n        return !x;\n    }\n    std::optional<Word>\
    \ kth(Word k) const {\n        int r = rank();\n        if (r < std::numeric_limits<Word>::digits\
    \ && (k>>r)) return std::nullopt;\n        Word x = offset;\n        for (Word\
    \ w : pivots) {\n            const int b = std::bit_width(w)-1;\n            if\
    \ (((x>>b)^(k>>--r))&Word{1}) x ^= w;\n        }\n        return x;\n    }\n};\n\
    \ntemplate<std::unsigned_integral Word>\nrequires (!std::same_as<Word,bool> &&\
    \ std::same_as<Word,std::remove_cv_t<Word>>)\nclass IncrementalXorWalks {\n  \
    \  std::vector<int> parent,size;\n    std::vector<Word> potential;\n    std::vector<std::vector<Word>>\
    \ basis;\n\n    static std::size_t checked(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative XOR walk graph size\");\n        return n;\n\
    \    }\n    std::pair<int,Word> find(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= parent.size())\n            throw std::out_of_range(\"XOR walk vertex\");\n\
    \        Word sum = 0;\n        while (parent[v] != v) { sum ^= potential[v];\
    \ v = parent[v]; }\n        return {v,sum};\n    }\n    static void add_row(std::vector<Word>&\
    \ rows,Word x) {\n        for (auto it = rows.begin(); x && it != rows.end();\
    \ ++it) {\n            const int a = std::bit_width(x),b = std::bit_width(*it);\n\
    \            if (a > b) { rows.insert(it,x); return; }\n            if (a == b)\
    \ x ^= *it;\n        }\n        if (x) rows.push_back(x);\n    }\n\npublic:\n\
    \    explicit IncrementalXorWalks(int n) : parent(checked(n)),size(n,1),potential(n),basis(n)\
    \ {\n        std::iota(parent.begin(),parent.end(),0);\n    }\n    void insert(int\
    \ u,int v,Word label) {\n        auto [a,x] = find(u);\n        auto [b,y] = find(v);\n\
    \        const Word relation = x^y^label;\n        if (a == b) { add_row(basis[a],relation);\
    \ return; }\n        if (size[a] < size[b]) std::swap(a,b);\n        parent[b]\
    \ = a;\n        size[a] += size[b];\n        potential[b] = relation;\n      \
    \  if (basis[a].size() < basis[b].size()) basis[a].swap(basis[b]);\n        for\
    \ (Word w : basis[b]) add_row(basis[a],w);\n        std::vector<Word>().swap(basis[b]);\n\
    \    }\n    // All XORs obtainable by arbitrary walks, including repeated edges.\n\
    \    std::optional<XorWalkSpace<Word>> query(int u,int v) const {\n        const\
    \ auto [a,x] = find(u);\n        const auto [b,y] = find(v);\n        if (a !=\
    \ b) return std::nullopt;\n        return XorWalkSpace<Word>{static_cast<Word>(x^y),basis[a]};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/IncrementalXorWalks.hpp
  requiredBy:
  - tests/daily_incremental_xor_walks.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/IncrementalXorWalks.hpp
layout: document
title: "\u8FBA\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B XOR \u6B69\u9053\u7A7A\u9593\
  \ (IncrementalXorWalks)"
---

無向グラフに XOR ラベル付きの辺を順に追加する。二頂点を結ぶ歩道で辺ラベルの XOR として取り得る値を求める。頂点や辺を繰り返し通ってよい。

## 問題例

辺を追加した時点ごとに、指定した二頂点間の歩道で作れる XOR の最小値・最大値や、異なる値の順位を求める。閉路を回って余分な XOR を加えられる。

## API

- `IncrementalXorWalks<Word>(n)`: 辺のない無向グラフから開始する。`Word` はcv 修飾のない符号なし整数型（`bool` を除く）。負の頂点数は `std::invalid_argument`。
- `insert(u,v,label)`: 辺を追加する。自己ループと多重辺を許し、同じ頂点間でも異なるラベルの辺を追加できる。
- `query(u,v)`: 非連結なら `nullopt`。連結なら `offset XOR span(pivots)` を表す所有型のスナップショットを返し、後続の挿入や構造の破棄の影響を受けない。公開の `pivots` は最上位の 1 ビットが厳密に降順の階段形なので、この条件を壊す変更をすると検索は保証されない。`minimum()`、`maximum()`、`contains(x)`、`rank()`、異なる値の 0 始まりの `kth(k)` を利用できる。
- 同じ頂点への空歩道の XOR は 0。挿入・照会で範囲外の頂点を指定すると `std::out_of_range`。単純パスのみに限定する問題には使えない。

## 計算量

追加 $O(B^2+\log(N+1))$、空間取得 $O(B+\log(N+1))$、空間内の検索 $O(B)$。スナップショットごとに $O(r)$ 領域（$r$ はそのランク）。構造本体の領域 $O(N+R)$。ランク $0$ のスナップショット領域は定数。
$N$ は頂点数、$B$ は整数型のビット幅、$R$ は現在の全成分の XOR 基底のランクの総和（構造本体のみ）。 C++20、AVX2 不要です。

連結成分ごとに代表点への XOR ポテンシャルを持つ。既に連結な頂点を結ぶ辺を加えると、木上の経路との XOR の差が新たな閉路基底の候補になる。

```cpp
#include "daily/graph/IncrementalXorWalks.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        IncrementalXorWalks<unsigned> x(3);
        x.insert(0,1,4);
        x.insert(1,2,3);
        assert(x.query(0,2)->minimum()==7);
        x.insert(0,2,2);
        const auto s = x.query(0,2);
        assert(s->minimum()==2 && s->maximum()==7 && s->kth(1)==7);
}
```
