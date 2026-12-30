---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/bounded_jump_dag_dp.cpp
    title: tests/bounded_jump_dag_dp.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/BoundedJumpDAGDP.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/BoundedJumpDAGDP.hpp
  bundledCode: "#line 2 \"fast/dp/BoundedJumpDAGDP.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/BoundedJumpDAGDP.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n// The multiplication order is prefix\
    \ value \u2297 edge weight. Addition is\n// commutative, multiplication need not\
    \ be. Zero must annihilate products.\ntemplate<class Semiring>\nclass BoundedJumpDAGDP\
    \ {\npublic:\n    using value_type = typename Semiring::value_type;\n\nprivate:\n\
    \    using T = value_type;\n    static_assert(!std::is_same_v<T, bool>, \"use\
    \ an integer or wrapper for Boolean values\");\n    using Size = std::size_t;\n\
    \    int n_, w_, block_;\n    Size dim_, area_ = 0, base_ = 0;\n    Semiring op_;\n\
    \    T zero_, one_;\n    std::vector<T> edges_, seeds_, tree_;\n\n    void vertex(int\
    \ v) const {\n        if (v < 0 || v >= n_) throw std::out_of_range(\"vertex index\"\
    );\n    }\n\n    Size edge_index(int u, int v) const {\n        vertex(u);\n \
    \       vertex(v);\n        if (u >= v || v - u > w_) throw std::out_of_range(\"\
    edge outside forward jump bound\");\n        return Size(v) * w_ + w_ - (v - u);\n\
    \    }\n\n    T* mat(Size i) { return tree_.data() + i * area_; }\n    const T*\
    \ mat(Size i) const { return tree_.data() + i * area_; }\n\n    void accumulate(T&\
    \ out, const T& x, const T& y) const {\n        if (!(x == zero_) && !(y == zero_))\
    \ out = op_.add(out, op_.mul(x, y));\n    }\n\n    // Multiply one row by the\
    \ sparse transition at v, in place.\n    void step(T* row, int v) const {\n  \
    \      T value = zero_;\n        const T* edge = edges_.data() + Size(v) * w_;\n\
    \        for (int j = 0; j < w_; ++j) accumulate(value, row[j], edge[j]);\n  \
    \      accumulate(value, row[w_], seeds_[v]);\n        for (int j = 1; j < w_;\
    \ ++j) row[j-1] = std::move(row[j]);\n        row[w_-1] = std::move(value);\n\
    \    }\n\n    void rebuild(Size blk) {\n        T* a = mat(base_ + blk);\n   \
    \     std::fill_n(a, area_, zero_);\n        for (Size i = 0; i < dim_; ++i) a[i\
    \ * dim_ + i] = one_;\n        if (blk > Size((n_ - 1) / block_)) return;\n  \
    \      const Size first = blk * block_, last = first + std::min(Size(n_) - first,\
    \ Size(block_));\n        for (Size v = first; v < last; ++v)\n            for\
    \ (Size i = 0; i < dim_; ++i) step(a + i * dim_, static_cast<int>(v));\n    }\n\
    \n    void pull(Size i) {\n        T* a = mat(i);\n        const T* l = mat(2*i);\n\
    \        const T* r = mat(2*i+1);\n        std::fill_n(a, area_, zero_);\n   \
    \     for (Size x = 0; x < dim_; ++x)\n            for (Size k = 0; k < dim_;\
    \ ++k) if (!(l[x*dim_+k] == zero_))\n                for (Size y = 0; y < dim_;\
    \ ++y)\n                    accumulate(a[x*dim_+y], l[x*dim_+k], r[k*dim_+y]);\n\
    \    }\n\n    void refresh(int lo, int hi) {\n        Size l = Size(lo / block_),\
    \ r = Size(hi / block_);\n        for (Size i = l; i <= r; ++i) rebuild(i);\n\
    \        for (l = (l + base_) / 2, r = (r + base_) / 2; l; l /= 2, r /= 2)\n \
    \           for (Size i = l; i <= r; ++i) pull(i);\n    }\n\n    void apply(std::vector<T>&\
    \ row, std::vector<T>& scratch, Size i) const {\n        std::fill(scratch.begin(),\
    \ scratch.end(), zero_);\n        const T* a = mat(i);\n        for (Size x =\
    \ 0; x < dim_; ++x) if (!(row[x] == zero_))\n            for (Size y = 0; y <\
    \ dim_; ++y) accumulate(scratch[y], row[x], a[x*dim_+y]);\n        row.swap(scratch);\n\
    \    }\n\n    T interval(std::vector<T>& row, int lo, int hi) const {\n      \
    \  while (lo < hi && lo % block_) step(row.data(), lo++);\n        const int end_block\
    \ = hi / block_;\n        std::array<Size, std::numeric_limits<Size>::digits>\
    \ right;\n        Size count = 0;\n        std::vector<T> scratch(dim_, zero_);\n\
    \        for (Size l = base_ + lo / block_, r = base_ + end_block; l < r; l /=\
    \ 2, r /= 2) {\n            if (l & 1) apply(row, scratch, l++);\n           \
    \ if (r & 1) right[count++] = --r;\n        }\n        while (count) apply(row,\
    \ scratch, right[--count]);\n        lo = std::max(lo, end_block * block_);\n\
    \        while (lo < hi) step(row.data(), lo++);\n        return row[w_-1];\n\
    \    }\n\n    int clear_out_weights(int u) {\n        const int last = u + std::min(w_,\
    \ n_ - 1 - u);\n        for (int v = u + 1; v <= last; ++v)\n            edges_[Size(v)\
    \ * w_ + w_ - (v - u)] = zero_;\n        return last;\n    }\n\npublic:\n    BoundedJumpDAGDP(int\
    \ n, int max_jump, Semiring op, int block_width = 32)\n        : BoundedJumpDAGDP(n,\
    \ max_jump, {}, {}, std::move(op), block_width) {}\n\n    // Incoming row v lists\
    \ the weights from v-W, ..., v-1, flattened row-major.\n    // Entries with negative\
    \ source are ignored. Empty arrays mean all zeros.\n    BoundedJumpDAGDP(int n,\
    \ int max_jump, std::vector<T> incoming, std::vector<T> seeds,\n             \
    \        Semiring op, int block_width = 32)\n        : n_(n), w_(max_jump), block_(block_width),\
    \ dim_(0), op_(std::move(op)),\n          zero_(op_.zero()), one_(op_.one()) {\n\
    \        if (n < 0 || w_ <= 0 || block_ <= 0) throw std::invalid_argument(\"invalid\
    \ DAG dimensions\");\n        if (Size(n_) > edges_.max_size() / Size(w_)) throw\
    \ std::length_error(\"DAG too large\");\n        const Size edges = Size(n_) *\
    \ w_;\n        if ((!incoming.empty() && incoming.size() != edges) ||\n      \
    \      (!seeds.empty() && seeds.size() != Size(n_)))\n            throw std::invalid_argument(\"\
    invalid bulk array size\");\n        if (!n_) return;\n\n        dim_ = Size(w_)\
    \ + 1;\n        const Size blocks = 1 + (n_ - 1) / block_;\n        base_ = std::bit_ceil(blocks);\n\
    \        const Size cap = tree_.max_size();\n        if (dim_ > cap / dim_ ||\
    \ base_ > cap / 2 || dim_ * dim_ > cap / (2 * base_))\n            throw std::length_error(\"\
    transition tree too large\");\n        area_ = dim_ * dim_;\n        if (incoming.empty())\
    \ incoming.assign(edges, zero_);\n        for (int v = 0; v < std::min(n_, w_);\
    \ ++v)\n            std::fill_n(incoming.data() + Size(v)*w_, w_ - v, zero_);\n\
    \        if (seeds.empty()) seeds.assign(n_, zero_);\n        edges_ = std::move(incoming);\n\
    \        seeds_ = std::move(seeds);\n\n        tree_.assign(2 * base_ * area_,\
    \ zero_);\n        for (Size i = 0; i < base_; ++i) rebuild(i);\n        for (Size\
    \ i = base_; --i > 0;) pull(i);\n    }\n\n    void set_edge(int u, int v, T value)\
    \ {\n        edges_[edge_index(u, v)] = std::move(value);\n        refresh(v,\
    \ v);\n    }\n\n    void erase_edge(int u, int v) { set_edge(u, v, zero_); }\n\
    \n    void set_seed(int v, T value) {\n        vertex(v);\n        seeds_[v] =\
    \ std::move(value);\n        refresh(v, v);\n    }\n\n    void clear_in(int v)\
    \ {\n        vertex(v);\n        std::fill_n(edges_.data() + Size(v)*w_, w_, zero_);\n\
    \        refresh(v, v);\n    }\n\n    void clear_out(int u) {\n        vertex(u);\n\
    \        const int last = clear_out_weights(u);\n        if (u < last) refresh(u\
    \ + 1, last);\n    }\n\n    void clear_incident(int v) {\n        vertex(v);\n\
    \        std::fill_n(edges_.data() + Size(v)*w_, w_, zero_);\n        refresh(v,\
    \ clear_out_weights(v));\n    }\n\n    T dp(int v) const {\n        vertex(v);\n\
    \        std::vector<T> row(dim_, zero_);\n        row[w_] = one_;\n        return\
    \ interval(row, 0, v + 1);\n    }\n\n    T path(int u, int v) const {\n      \
    \  vertex(u);\n        vertex(v);\n        if (u >= v) return u == v ? one_ :\
    \ zero_;\n        std::vector<T> row(dim_, zero_);\n        row[w_-1] = one_;\n\
    \        return interval(row, u + 1, v + 1);\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/BoundedJumpDAGDP.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/dp/BoundedJumpDAGDP.hpp.html\n#include\
    \ <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n// The multiplication order is prefix\
    \ value \u2297 edge weight. Addition is\n// commutative, multiplication need not\
    \ be. Zero must annihilate products.\ntemplate<class Semiring>\nclass BoundedJumpDAGDP\
    \ {\npublic:\n    using value_type = typename Semiring::value_type;\n\nprivate:\n\
    \    using T = value_type;\n    static_assert(!std::is_same_v<T, bool>, \"use\
    \ an integer or wrapper for Boolean values\");\n    using Size = std::size_t;\n\
    \    int n_, w_, block_;\n    Size dim_, area_ = 0, base_ = 0;\n    Semiring op_;\n\
    \    T zero_, one_;\n    std::vector<T> edges_, seeds_, tree_;\n\n    void vertex(int\
    \ v) const {\n        if (v < 0 || v >= n_) throw std::out_of_range(\"vertex index\"\
    );\n    }\n\n    Size edge_index(int u, int v) const {\n        vertex(u);\n \
    \       vertex(v);\n        if (u >= v || v - u > w_) throw std::out_of_range(\"\
    edge outside forward jump bound\");\n        return Size(v) * w_ + w_ - (v - u);\n\
    \    }\n\n    T* mat(Size i) { return tree_.data() + i * area_; }\n    const T*\
    \ mat(Size i) const { return tree_.data() + i * area_; }\n\n    void accumulate(T&\
    \ out, const T& x, const T& y) const {\n        if (!(x == zero_) && !(y == zero_))\
    \ out = op_.add(out, op_.mul(x, y));\n    }\n\n    // Multiply one row by the\
    \ sparse transition at v, in place.\n    void step(T* row, int v) const {\n  \
    \      T value = zero_;\n        const T* edge = edges_.data() + Size(v) * w_;\n\
    \        for (int j = 0; j < w_; ++j) accumulate(value, row[j], edge[j]);\n  \
    \      accumulate(value, row[w_], seeds_[v]);\n        for (int j = 1; j < w_;\
    \ ++j) row[j-1] = std::move(row[j]);\n        row[w_-1] = std::move(value);\n\
    \    }\n\n    void rebuild(Size blk) {\n        T* a = mat(base_ + blk);\n   \
    \     std::fill_n(a, area_, zero_);\n        for (Size i = 0; i < dim_; ++i) a[i\
    \ * dim_ + i] = one_;\n        if (blk > Size((n_ - 1) / block_)) return;\n  \
    \      const Size first = blk * block_, last = first + std::min(Size(n_) - first,\
    \ Size(block_));\n        for (Size v = first; v < last; ++v)\n            for\
    \ (Size i = 0; i < dim_; ++i) step(a + i * dim_, static_cast<int>(v));\n    }\n\
    \n    void pull(Size i) {\n        T* a = mat(i);\n        const T* l = mat(2*i);\n\
    \        const T* r = mat(2*i+1);\n        std::fill_n(a, area_, zero_);\n   \
    \     for (Size x = 0; x < dim_; ++x)\n            for (Size k = 0; k < dim_;\
    \ ++k) if (!(l[x*dim_+k] == zero_))\n                for (Size y = 0; y < dim_;\
    \ ++y)\n                    accumulate(a[x*dim_+y], l[x*dim_+k], r[k*dim_+y]);\n\
    \    }\n\n    void refresh(int lo, int hi) {\n        Size l = Size(lo / block_),\
    \ r = Size(hi / block_);\n        for (Size i = l; i <= r; ++i) rebuild(i);\n\
    \        for (l = (l + base_) / 2, r = (r + base_) / 2; l; l /= 2, r /= 2)\n \
    \           for (Size i = l; i <= r; ++i) pull(i);\n    }\n\n    void apply(std::vector<T>&\
    \ row, std::vector<T>& scratch, Size i) const {\n        std::fill(scratch.begin(),\
    \ scratch.end(), zero_);\n        const T* a = mat(i);\n        for (Size x =\
    \ 0; x < dim_; ++x) if (!(row[x] == zero_))\n            for (Size y = 0; y <\
    \ dim_; ++y) accumulate(scratch[y], row[x], a[x*dim_+y]);\n        row.swap(scratch);\n\
    \    }\n\n    T interval(std::vector<T>& row, int lo, int hi) const {\n      \
    \  while (lo < hi && lo % block_) step(row.data(), lo++);\n        const int end_block\
    \ = hi / block_;\n        std::array<Size, std::numeric_limits<Size>::digits>\
    \ right;\n        Size count = 0;\n        std::vector<T> scratch(dim_, zero_);\n\
    \        for (Size l = base_ + lo / block_, r = base_ + end_block; l < r; l /=\
    \ 2, r /= 2) {\n            if (l & 1) apply(row, scratch, l++);\n           \
    \ if (r & 1) right[count++] = --r;\n        }\n        while (count) apply(row,\
    \ scratch, right[--count]);\n        lo = std::max(lo, end_block * block_);\n\
    \        while (lo < hi) step(row.data(), lo++);\n        return row[w_-1];\n\
    \    }\n\n    int clear_out_weights(int u) {\n        const int last = u + std::min(w_,\
    \ n_ - 1 - u);\n        for (int v = u + 1; v <= last; ++v)\n            edges_[Size(v)\
    \ * w_ + w_ - (v - u)] = zero_;\n        return last;\n    }\n\npublic:\n    BoundedJumpDAGDP(int\
    \ n, int max_jump, Semiring op, int block_width = 32)\n        : BoundedJumpDAGDP(n,\
    \ max_jump, {}, {}, std::move(op), block_width) {}\n\n    // Incoming row v lists\
    \ the weights from v-W, ..., v-1, flattened row-major.\n    // Entries with negative\
    \ source are ignored. Empty arrays mean all zeros.\n    BoundedJumpDAGDP(int n,\
    \ int max_jump, std::vector<T> incoming, std::vector<T> seeds,\n             \
    \        Semiring op, int block_width = 32)\n        : n_(n), w_(max_jump), block_(block_width),\
    \ dim_(0), op_(std::move(op)),\n          zero_(op_.zero()), one_(op_.one()) {\n\
    \        if (n < 0 || w_ <= 0 || block_ <= 0) throw std::invalid_argument(\"invalid\
    \ DAG dimensions\");\n        if (Size(n_) > edges_.max_size() / Size(w_)) throw\
    \ std::length_error(\"DAG too large\");\n        const Size edges = Size(n_) *\
    \ w_;\n        if ((!incoming.empty() && incoming.size() != edges) ||\n      \
    \      (!seeds.empty() && seeds.size() != Size(n_)))\n            throw std::invalid_argument(\"\
    invalid bulk array size\");\n        if (!n_) return;\n\n        dim_ = Size(w_)\
    \ + 1;\n        const Size blocks = 1 + (n_ - 1) / block_;\n        base_ = std::bit_ceil(blocks);\n\
    \        const Size cap = tree_.max_size();\n        if (dim_ > cap / dim_ ||\
    \ base_ > cap / 2 || dim_ * dim_ > cap / (2 * base_))\n            throw std::length_error(\"\
    transition tree too large\");\n        area_ = dim_ * dim_;\n        if (incoming.empty())\
    \ incoming.assign(edges, zero_);\n        for (int v = 0; v < std::min(n_, w_);\
    \ ++v)\n            std::fill_n(incoming.data() + Size(v)*w_, w_ - v, zero_);\n\
    \        if (seeds.empty()) seeds.assign(n_, zero_);\n        edges_ = std::move(incoming);\n\
    \        seeds_ = std::move(seeds);\n\n        tree_.assign(2 * base_ * area_,\
    \ zero_);\n        for (Size i = 0; i < base_; ++i) rebuild(i);\n        for (Size\
    \ i = base_; --i > 0;) pull(i);\n    }\n\n    void set_edge(int u, int v, T value)\
    \ {\n        edges_[edge_index(u, v)] = std::move(value);\n        refresh(v,\
    \ v);\n    }\n\n    void erase_edge(int u, int v) { set_edge(u, v, zero_); }\n\
    \n    void set_seed(int v, T value) {\n        vertex(v);\n        seeds_[v] =\
    \ std::move(value);\n        refresh(v, v);\n    }\n\n    void clear_in(int v)\
    \ {\n        vertex(v);\n        std::fill_n(edges_.data() + Size(v)*w_, w_, zero_);\n\
    \        refresh(v, v);\n    }\n\n    void clear_out(int u) {\n        vertex(u);\n\
    \        const int last = clear_out_weights(u);\n        if (u < last) refresh(u\
    \ + 1, last);\n    }\n\n    void clear_incident(int v) {\n        vertex(v);\n\
    \        std::fill_n(edges_.data() + Size(v)*w_, w_, zero_);\n        refresh(v,\
    \ clear_out_weights(v));\n    }\n\n    T dp(int v) const {\n        vertex(v);\n\
    \        std::vector<T> row(dim_, zero_);\n        row[w_] = one_;\n        return\
    \ interval(row, 0, v + 1);\n    }\n\n    T path(int u, int v) const {\n      \
    \  vertex(u);\n        vertex(v);\n        if (u >= v) return u == v ? one_ :\
    \ zero_;\n        std::vector<T> row(dim_, zero_);\n        row[w_-1] = one_;\n\
    \        return interval(row, u + 1, v + 1);\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/BoundedJumpDAGDP.hpp
  requiredBy:
  - tests/bounded_jump_dag_dp.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/dp/BoundedJumpDAGDP.hpp
layout: document
title: "\u6709\u754C\u8FBA\u9577 DAG \u306E\u52D5\u7684\u7D4C\u8DEF\u96C6\u7D04\uFF08\
  \u6700\u77ED\u8DEF\u30FB\u6700\u9577\u8DEF\u30FB\u7D4C\u8DEF\u6570\uFF09"
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 頂点 0,...,N−1 と、前向き辺の重みの代入・削除、始点 s と終点 t の照会が与えられます。

### 求めるもの

- s から t までの経路の集約値を返します。最長路なら報酬の最大値、経路数なら和を返します。

## 制約（適用条件）

- 各辺は 1 ≤ v−u ≤ W。同じ端点対は一つのスロットです。
- 半環でパスを集約する問題向けです。任意の DAG や後退辺には使えません。

## API

- ヘッダー: `fast/dp/BoundedJumpDAGDP.hpp`
- 型: `eez::fast::BoundedJumpDAGDP<Semiring>`
- `BoundedJumpDAGDP(n, W, semiring, B=32)`:
  頂点数 `n`、最大ジャンプ幅 `W`、ブロック幅 `B` を指定します。
  初期状態は全頂点の seed と全辺の重みが加法単位元です。
- `BoundedJumpDAGDP(n, W, incoming, seeds, semiring, B=32)`:
  初期値をまとめて構築します。`incoming` は長さ `n*W` の一次元配列で、
  v 行目の j 列は `v-W+j → v` の重みです。負の始点に対応する値は無視します。
  `seeds` は長さ `n` です。一方が空なら、その配列のみをすべて加法単位元として扱います。
- `set_edge(u, v, weight)` / `erase_edge(u, v)`:
  指定辺の重みを置換・削除します。並行辺は別々に保持しません。
  同じ端点の選択肢をまとめたい場合は semiring の加法で合成してください。
- `clear_in(v)` / `clear_out(v)` / `clear_incident(v)`:
  入辺・出辺・その両方を削除します。seed は変えません。
- `set_seed(v, value)`: 点 v から開始するときの寄与を置換します。
- `dp(v)`: 全 seed を使った `f[v] = seed[v] ⊕ Σ(f[u] ⊗ weight(u,v))` の値です。
- `path(u, v)`: 全 seed を無視し、u だけを乗法単位元で開始した u から v への値です。
  `u == v` では乗法単位元、`u > v` や到達不能では加法単位元です。

`Semiring` は `value_type` と、const 呼び出し可能な `zero()`、`one()`、
`add(a,b)`、`mul(a,b)` を提供します。`value_type` はコピー・代入と
`==` ができる型です（`bool` の代わりに整数やラッパー型を使ってください）。
加法には可換性、乗法には両側からのゼロの吸収性を含む半環の法則が必要です。
乗法は非可換でも、経路に沿って左から右へ順序を保ちます。
演算中の値は利用する型の表現範囲に収めてください。現在の seed からは到達不能でも、
ブロック行列に現れる経路や途中の積・和はこの条件に含まれます。

`n >= 0`、`W > 0`、`B > 0` が必要です。範囲外の頂点・辺は
`std::out_of_range`、不正な次元・初期配列は `std::invalid_argument`、
内部配列を表現できない大きさは `std::length_error` です。

## 使用例

整数時刻の重み付き区間スケジューリングです。`i → i+1` を待機、
`u → v` を区間 `[u,v)` の採用とします。区間長は最大 W です。長さ 1 の仕事がある場合は、待機と仕事が同じ辺になるため、
辺の重みには `max(0, 有効な仕事の最大重み)` を設定します。
有効な仕事がなくなっても辺は削除せず、待機用の 0 に戻します。

```cpp
#include "fast/dp/BoundedJumpDAGDP.hpp"
#include <cassert>

struct MaxPlus {
    using value_type = long long;
    static constexpr value_type inf = -(1LL << 60);
    value_type zero() const { return inf; }
    value_type one() const { return 0; }
    value_type add(value_type a, value_type b) const { return a > b ? a : b; }
    value_type mul(value_type a, value_type b) const {
        return a == inf || b == inf ? inf : a + b;
    }
};

int main() {
    eez::fast::BoundedJumpDAGDP schedule(6, 3, MaxPlus());
    for (int i = 0; i < 5; ++i) schedule.set_edge(i, i + 1, 0);
    schedule.set_edge(0, 2, 7);
    schedule.set_edge(2, 5, 8);
    assert(schedule.path(0, 5) == 15);

    schedule.set_seed(2, 20);
    assert(schedule.dp(5) == 28);
    assert(schedule.path(0, 5) == 15); // seed は使わない
}
```

## 計算量

`K = ceil(n/B)` とし、演算コストは半環の演算回数で数えます。

| 操作 | 時間 |
| --- | --- |
| 一括構築 | `O(nW² + KW³)` |
| 辺の置換・削除、入辺の一括削除、seed 更新 | `O(BW² + W³ log K)` |
| 出辺・入出辺の一括削除 | `O(W + tBW² + (t + log K)W³)` |
| `dp` / `path` | `O(BW + W² log K)` |

`t` は変更した隣接ブロックの個数で、`B >= W` なら高々 2 です。
使用領域は `O(nW + KW²)` です。

直前 W 点の DP 値と seed 用の定数座標を状態にします。
ブロック内はシフトを含む疎な遷移で構築し、ブロック間だけ密行列積を保持します。
クエリでは行列を合成せず、順に状態ベクトルへ作用させます。

## ローカル計測

20 万頂点、`W=8` の max-plus（`long long`）を Linux 上で計測しました。
GCC C++20、`-O3 -mno-avx -mno-avx2`、各条件 3 回の中央値です。
辺の置換・削除を混ぜた 6,000 更新と、`dp` / `path` を混ぜた 10,000 問い合わせの合計時間です。

| ブロック幅 | ピーク RSS | 更新 | 問い合わせ |
| --- | ---: | ---: | ---: |
| `B=1` | 約 339 MiB | 約 57 ms | 約 24 ms |
| `B=32` | 約 25 MiB | 約 70 ms | 約 19 ms |

`B=32` はこの条件でメモリを大きく減らしましたが、更新まで速くなるとは限りません。
