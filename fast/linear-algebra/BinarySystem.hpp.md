---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/binary_system.cpp
    title: tests/binary_system.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-inverse-matrix-mod-2.test.cpp
    title: verify/verify-yosupo-math/yosupo-inverse-matrix-mod-2.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-system-of-linear-equations-mod-2.test.cpp
    title: verify/verify-yosupo-math/yosupo-system-of-linear-equations-mod-2.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/linear-algebra/BinarySystem.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/BinarySystem.hpp
  bundledCode: "#line 2 \"fast/linear-algebra/BinarySystem.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/BinarySystem.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <climits>\n#include <cstddef>\n\
    #include <cstdint>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Packed matrix over F_2. Bit j\
    \ of a row lives at word j/64, bit j%64.\n// Store U with U*A reduced; a zero\
    \ row can then certify inconsistency.\nclass BinarySystem {\npublic:\n    using\
    \ Row = std::vector<std::uint64_t>;\n    struct Answer { bool feasible; Row solution,\
    \ obstruction; };\n\nprivate:\n    int n_, m_, rank_ = 0, width_;\n    std::vector<Row>\
    \ a_;\n    std::vector<int> pivot_;\n\n    static int words(int n) { return n/64\
    \ + (n%64 != 0); }\n    static void check(const Row& row, int n) {\n        if\
    \ (row.size() != std::size_t(words(n)) ||\n            (n%64 && (row.back() >>\
    \ (n%64)) != 0))\n            throw std::invalid_argument(\"packed binary vector\"\
    );\n    }\n    static void set(Row& row, int j) {\n        row[j/64] |= std::uint64_t(1)\
    \ << (j%64);\n    }\n    static bool get(const Row& row, int j) {\n        return\
    \ ((row[j/64] >> (j%64)) & 1) != 0;\n    }\n    static void add(Row& a, const\
    \ Row& b, int start) {\n        for (int j = start; j < int(a.size()); ++j) a[j]\
    \ ^= b[j];\n    }\n    Row transform(int i) const {\n        return {a_[i].begin()+width_,\
    \ a_[i].end()};\n    }\n\n    // At entry, rows rank_..m_ vanish in all preceding\
    \ columns.\n    // A panel never straddles a word. Select a maximal independent\n\
    \    // set of its short masks before touching the long rows.\n    void eliminate(int\
    \ bits) {\n        const int size = 1 << bits, total = width_+words(m_);\n   \
    \     std::vector<int> span(size), index(size);\n        std::vector<Row> table;\n\
    \        for (int col = 0; col < n_ && rank_ < m_;) {\n            const int word\
    \ = col/64, shift = col%64;\n            const int b = std::min({bits, n_-col,\
    \ 64-shift});\n            const int limit = 1 << b;\n            auto mask =\
    \ [&](int i) {\n                return int((a_[i][word] >> shift) & std::uint64_t(limit-1));\n\
    \            };\n            std::fill_n(index.begin(), limit, -1);\n        \
    \    index[0] = 0;\n            int p = 0;\n            for (int i = rank_; i\
    \ < m_ && p < b; ++i) {\n                int x = mask(i);\n                if\
    \ (index[x] >= 0) continue;\n                int old = 1 << p;\n             \
    \   for (int j = 0; j < old; ++j) {\n                    span[old+j] = span[j]^x;\n\
    \                    index[span[old+j]] = old+j;\n                }\n        \
    \        a_[rank_+p].swap(a_[i]);\n                ++p;\n            }\n     \
    \       if (!p) { col += b; continue; }\n\n            // Only p independent rows\
    \ need conventional elimination.\n            int done = 0, active = 0;\n    \
    \        for (int j = 0; j < b && done < p; ++j) {\n                const int\
    \ bit = 1 << j;\n                int i = rank_+done;\n                while (i\
    \ < rank_+p && !(mask(i)&bit)) ++i;\n                if (i == rank_+p) continue;\n\
    \                const int r = rank_+done++;\n                a_[r].swap(a_[i]);\n\
    \                for (int v = rank_; v < rank_+p; ++v)\n                    if\
    \ (v != r && (mask(v)&bit)) add(a_[v], a_[r], word);\n                pivot_[col+j]\
    \ = r;\n                active |= bit;\n            }\n\n            // The identity\
    \ submatrix at the active columns gives\n            // coefficients in this new\
    \ basis by direct bit extraction.\n            const int rows = 1 << p;\n    \
    \        while (int(table.size()) < rows) table.emplace_back(total, 0);\n    \
    \        for (int h = 1; h < rows; ++h) {\n                int j = std::countr_zero(unsigned(h)),\
    \ prev = h&(h-1);\n                span[h] = span[prev] | (mask(rank_+j)&active);\n\
    \                index[span[h]] = h;\n                const auto& y = a_[rank_+j];\n\
    \                for (int v = word; v < total; ++v)\n                    table[h][v]\
    \ = table[prev][v] ^ y[v];\n            }\n            for (int i = 0; i < m_;\
    \ ++i) {\n                if (rank_ <= i && i < rank_+p) continue;\n         \
    \       int h = index[mask(i)&active];\n                if (h) add(a_[i], table[h],\
    \ word);\n            }\n            rank_ += p;\n            col += b;\n    \
    \    }\n    }\n\npublic:\n    BinarySystem(int columns, const std::vector<Row>&\
    \ rows, int panel_bits = 8)\n        : n_(columns), m_(0), width_(0) {\n     \
    \   if (n_ < 0 || panel_bits < 1 || panel_bits > 10)\n            throw std::invalid_argument(\"\
    binary matrix shape or panel size\");\n        if (rows.size() > INT_MAX) throw\
    \ std::length_error(\"too many binary equations\");\n        m_ = int(rows.size());\n\
    \        width_ = words(n_);\n        for (const auto& r : rows) check(r,n_);\n\
    \        pivot_.assign(n_, -1);\n        a_.reserve(m_);\n        for (int i =\
    \ 0; i < m_; ++i) {\n            a_.emplace_back(width_+words(m_), 0);\n     \
    \       std::copy(rows[i].begin(), rows[i].end(), a_.back().begin());\n      \
    \      a_.back()[width_+i/64] |= std::uint64_t(1) << (i%64);\n        }\n    \
    \    eliminate(panel_bits);\n    }\n    int rank() const { return rank_; }\n\n\
    \    Answer solve(const Row& rhs) const {\n        check(rhs, m_);\n        std::vector<unsigned\
    \ char> reduced(rank_);\n        for (int i = m_-1; i >= 0; --i) {\n         \
    \   std::uint64_t x = 0;\n            for (int j = 0; j < words(m_); ++j)\n  \
    \              x ^= a_[i][width_+j] & rhs[j];\n            int bit = std::popcount(x)&1;\n\
    \            if (i < rank_) reduced[i] = static_cast<unsigned char>(bit);\n  \
    \          else if (bit) return {false, {}, transform(i)};\n        }\n      \
    \  Row x(width_, 0);\n        for (int j = 0; j < n_; ++j)\n            if (pivot_[j]\
    \ >= 0 && reduced[pivot_[j]]) set(x, j);\n        return {true, std::move(x),\
    \ {}};\n    }\n\n    std::vector<Row> kernel() const {\n        std::vector<Row>\
    \ out;\n        out.reserve(n_-rank_);\n        for (int free = 0; free < n_;\
    \ ++free) if (pivot_[free] < 0) {\n            Row x(width_, 0);\n           \
    \ set(x, free);\n            for (int j = 0; j < n_; ++j)\n                if\
    \ (pivot_[j] >= 0 && get(a_[pivot_[j]], free)) set(x, j);\n            out.push_back(std::move(x));\n\
    \        }\n        return out;\n    }\n\n    std::optional<std::vector<Row>>\
    \ inverse() const {\n        if (rank_ != n_ || m_ != n_) return std::nullopt;\n\
    \        std::vector<Row> inv;\n        inv.reserve(n_);\n        for (int i :\
    \ pivot_) inv.push_back(transform(i));\n        return inv;\n    }\n};\n} // namespace\
    \ eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/BinarySystem.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/linear-algebra/BinarySystem.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <climits>\n#include <cstddef>\n\
    #include <cstdint>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Packed matrix over F_2. Bit j\
    \ of a row lives at word j/64, bit j%64.\n// Store U with U*A reduced; a zero\
    \ row can then certify inconsistency.\nclass BinarySystem {\npublic:\n    using\
    \ Row = std::vector<std::uint64_t>;\n    struct Answer { bool feasible; Row solution,\
    \ obstruction; };\n\nprivate:\n    int n_, m_, rank_ = 0, width_;\n    std::vector<Row>\
    \ a_;\n    std::vector<int> pivot_;\n\n    static int words(int n) { return n/64\
    \ + (n%64 != 0); }\n    static void check(const Row& row, int n) {\n        if\
    \ (row.size() != std::size_t(words(n)) ||\n            (n%64 && (row.back() >>\
    \ (n%64)) != 0))\n            throw std::invalid_argument(\"packed binary vector\"\
    );\n    }\n    static void set(Row& row, int j) {\n        row[j/64] |= std::uint64_t(1)\
    \ << (j%64);\n    }\n    static bool get(const Row& row, int j) {\n        return\
    \ ((row[j/64] >> (j%64)) & 1) != 0;\n    }\n    static void add(Row& a, const\
    \ Row& b, int start) {\n        for (int j = start; j < int(a.size()); ++j) a[j]\
    \ ^= b[j];\n    }\n    Row transform(int i) const {\n        return {a_[i].begin()+width_,\
    \ a_[i].end()};\n    }\n\n    // At entry, rows rank_..m_ vanish in all preceding\
    \ columns.\n    // A panel never straddles a word. Select a maximal independent\n\
    \    // set of its short masks before touching the long rows.\n    void eliminate(int\
    \ bits) {\n        const int size = 1 << bits, total = width_+words(m_);\n   \
    \     std::vector<int> span(size), index(size);\n        std::vector<Row> table;\n\
    \        for (int col = 0; col < n_ && rank_ < m_;) {\n            const int word\
    \ = col/64, shift = col%64;\n            const int b = std::min({bits, n_-col,\
    \ 64-shift});\n            const int limit = 1 << b;\n            auto mask =\
    \ [&](int i) {\n                return int((a_[i][word] >> shift) & std::uint64_t(limit-1));\n\
    \            };\n            std::fill_n(index.begin(), limit, -1);\n        \
    \    index[0] = 0;\n            int p = 0;\n            for (int i = rank_; i\
    \ < m_ && p < b; ++i) {\n                int x = mask(i);\n                if\
    \ (index[x] >= 0) continue;\n                int old = 1 << p;\n             \
    \   for (int j = 0; j < old; ++j) {\n                    span[old+j] = span[j]^x;\n\
    \                    index[span[old+j]] = old+j;\n                }\n        \
    \        a_[rank_+p].swap(a_[i]);\n                ++p;\n            }\n     \
    \       if (!p) { col += b; continue; }\n\n            // Only p independent rows\
    \ need conventional elimination.\n            int done = 0, active = 0;\n    \
    \        for (int j = 0; j < b && done < p; ++j) {\n                const int\
    \ bit = 1 << j;\n                int i = rank_+done;\n                while (i\
    \ < rank_+p && !(mask(i)&bit)) ++i;\n                if (i == rank_+p) continue;\n\
    \                const int r = rank_+done++;\n                a_[r].swap(a_[i]);\n\
    \                for (int v = rank_; v < rank_+p; ++v)\n                    if\
    \ (v != r && (mask(v)&bit)) add(a_[v], a_[r], word);\n                pivot_[col+j]\
    \ = r;\n                active |= bit;\n            }\n\n            // The identity\
    \ submatrix at the active columns gives\n            // coefficients in this new\
    \ basis by direct bit extraction.\n            const int rows = 1 << p;\n    \
    \        while (int(table.size()) < rows) table.emplace_back(total, 0);\n    \
    \        for (int h = 1; h < rows; ++h) {\n                int j = std::countr_zero(unsigned(h)),\
    \ prev = h&(h-1);\n                span[h] = span[prev] | (mask(rank_+j)&active);\n\
    \                index[span[h]] = h;\n                const auto& y = a_[rank_+j];\n\
    \                for (int v = word; v < total; ++v)\n                    table[h][v]\
    \ = table[prev][v] ^ y[v];\n            }\n            for (int i = 0; i < m_;\
    \ ++i) {\n                if (rank_ <= i && i < rank_+p) continue;\n         \
    \       int h = index[mask(i)&active];\n                if (h) add(a_[i], table[h],\
    \ word);\n            }\n            rank_ += p;\n            col += b;\n    \
    \    }\n    }\n\npublic:\n    BinarySystem(int columns, const std::vector<Row>&\
    \ rows, int panel_bits = 8)\n        : n_(columns), m_(0), width_(0) {\n     \
    \   if (n_ < 0 || panel_bits < 1 || panel_bits > 10)\n            throw std::invalid_argument(\"\
    binary matrix shape or panel size\");\n        if (rows.size() > INT_MAX) throw\
    \ std::length_error(\"too many binary equations\");\n        m_ = int(rows.size());\n\
    \        width_ = words(n_);\n        for (const auto& r : rows) check(r,n_);\n\
    \        pivot_.assign(n_, -1);\n        a_.reserve(m_);\n        for (int i =\
    \ 0; i < m_; ++i) {\n            a_.emplace_back(width_+words(m_), 0);\n     \
    \       std::copy(rows[i].begin(), rows[i].end(), a_.back().begin());\n      \
    \      a_.back()[width_+i/64] |= std::uint64_t(1) << (i%64);\n        }\n    \
    \    eliminate(panel_bits);\n    }\n    int rank() const { return rank_; }\n\n\
    \    Answer solve(const Row& rhs) const {\n        check(rhs, m_);\n        std::vector<unsigned\
    \ char> reduced(rank_);\n        for (int i = m_-1; i >= 0; --i) {\n         \
    \   std::uint64_t x = 0;\n            for (int j = 0; j < words(m_); ++j)\n  \
    \              x ^= a_[i][width_+j] & rhs[j];\n            int bit = std::popcount(x)&1;\n\
    \            if (i < rank_) reduced[i] = static_cast<unsigned char>(bit);\n  \
    \          else if (bit) return {false, {}, transform(i)};\n        }\n      \
    \  Row x(width_, 0);\n        for (int j = 0; j < n_; ++j)\n            if (pivot_[j]\
    \ >= 0 && reduced[pivot_[j]]) set(x, j);\n        return {true, std::move(x),\
    \ {}};\n    }\n\n    std::vector<Row> kernel() const {\n        std::vector<Row>\
    \ out;\n        out.reserve(n_-rank_);\n        for (int free = 0; free < n_;\
    \ ++free) if (pivot_[free] < 0) {\n            Row x(width_, 0);\n           \
    \ set(x, free);\n            for (int j = 0; j < n_; ++j)\n                if\
    \ (pivot_[j] >= 0 && get(a_[pivot_[j]], free)) set(x, j);\n            out.push_back(std::move(x));\n\
    \        }\n        return out;\n    }\n\n    std::optional<std::vector<Row>>\
    \ inverse() const {\n        if (rank_ != n_ || m_ != n_) return std::nullopt;\n\
    \        std::vector<Row> inv;\n        inv.reserve(n_);\n        for (int i :\
    \ pivot_) inv.push_back(transform(i));\n        return inv;\n    }\n};\n} // namespace\
    \ eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/linear-algebra/BinarySystem.hpp
  requiredBy:
  - tests/binary_system.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-inverse-matrix-mod-2.test.cpp
  - verify/verify-yosupo-math/yosupo-system-of-linear-equations-mod-2.test.cpp
documentation_of: fast/linear-algebra/BinarySystem.hpp
layout: document
title: "\u4E8C\u5143\u4F53 GF(2) \u306E\u9023\u7ACB\u4E00\u6B21\u65B9\u7A0B\u5F0F\u30FB\
  \u6838\u30FB\u9006\u884C\u5217\uFF08\u30D3\u30C3\u30C8\u8A70\u3081\uFF09"
---

二元体上の長方形行列を前処理して、同じ係数行列で右辺を変えた照会に答える。矛盾の証明書、核の基底、正則な場合の逆行列も返す。

## API

`eez::fast::BinarySystem(columns,rows,panel_bits=8)`。行数は入力行配列の長さ、列数は非負。行とベクトルは `Row=std::vector<std::uint64_t>`、0-index 成分 $$j$$ を word $$j/64$$ の下位から $$j\bmod64$$ bit に格納。word 数は必要最小限で、末尾の余りビットを 0 にする。空の行列・0 列も可。パネル幅は 1〜10 bit。寸法、パネル幅、余りビット等が不正なら `std::invalid_argument`、行数が `INT_MAX` を超えれば `std::length_error`。

- `rank()`: 行列の階数。`solve(rhs)`: 行数に対応する右辺を受け取る。`feasible` のとき `solution` が任意解の一つ（自由変数は 0）。不能なら `obstruction` が $$y^TA=0, y^Tb=1$$ の行結合を表す。該当しない側は空。
- `kernel()`: 各自由変数を一つずつ立てた核の基底。
- `inverse()`: 正方かつ正則なら逆行列、そうでなければ `nullopt`。

```cpp
#include "fast/linear-algebra/BinarySystem.hpp"
#include <cassert>
int main(){
    using B=eez::fast::BinarySystem;
    B f(2, { {3},{3} }); // x0+x1 が二行
    auto ok=f.solve({3}), no=f.solve({1});
    assert(f.rank()==1 && ok.feasible && ok.solution[0]==1);
    assert(!no.feasible && no.obstruction[0]==3);
    assert(f.kernel()[0][0]==3 && !f.inverse());
}
```

## 仕組みと計算量

$$[A\mid I]$$ に行基本変形を施して $$[R\mid U]$$ を保持する。$$R=UA$$ は掃き出し済みなので、同じ $$U$$ を各右辺へ作用すればよい。$$R$$ の零行に対応する $$Ub$$ が 1 なら、対応する $$U$$ の行が矛盾証明になる。正則なら $$R=I$$ なので $$U=A^{-1}$$。

パネルは一つの word 内に収める。未処理行はすでに左の列で 0 になっている。小さい bitmask に対する**張る空間への所属**でパネル内の独立行を選び、その独立行だけを通常の掃き出しで単位ピボットにする。対応する単位ピボット列を読めば、任意のパネル内行を消す線形結合が決まる。高々 $$2^p$$ 個の組合せ行を、最下位 bit を一つ落とした組合せから XOR で生成し、各行へ一回の表引き・XOR を行う。すでに確定したピボット列は変わらない。

列数 $$n$$、行数 $$m$$、$$W=\lceil n/64\rceil+\lceil m/64\rceil$$、パネル幅 $$p$$。空でない行列では一パネルに $O((m+p^2+2^p)W)$ word 演算、パネル数は $O(\lceil n/p\rceil)$。保存する行は $O(mW+n)$ words、作業表は $O(2^pW)$。入力の密度にかかわらず $$U$$ はビット詰めの密行列。`solve` は $$O(m\lceil m/64\rceil+n)$$、自由列がある場合の基底出力は $O(n(n-r))$（$r$ は階数）。自由列がない場合は列の走査に $O(n)$、逆行列出力は $$O(n\lceil n/64\rceil)$$。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 試行中央値。4096×4096 の密行列では幅 4／8／10 の前処理が 0.147／0.0920／0.109 秒。通常のビット詰め掃き出し（同じく $$U$$ 保存）は各試行組で 0.418／0.375／0.395 秒。幅 8 の 40 照会は 9.30 ms 対、通常の前処理済み行列 6.32 ms。この実装の主な優位は前処理であり、照会自体の高速化ではない。独立な残差確認に 2.45 ms、比較データ込み約 16 MiB。

3072×6144 の広い密行列は構築 0.0699 秒対 0.253 秒。同サイズで階数 1536、可解と矛盾を 20 件ずつでは 0.0281 秒対 0.106 秒、40 照会 2.45 ms 対 3.75 ms。4096×4096 の疎な階数 2048 の例では 30.7 ms 対 84.1 ms。いずれも解または矛盾証明を直接照合。32 列・31 行を 300 個、一右辺では本実装 5.38 ms＋照会 0.083 ms、専用一右辺掃き出し 2.20 ms。小さい系では表構築が割に合わない。

Library Checker の [System of Linear Equations (Mod 2)](https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2) と [Inverse Matrix (Mod 2)](https://judge.yosupo.jp/problem/inverse_matrix_mod_2) の計 73 公式ケースをローカル照合。不能の線形結合証明や繰り返し照会は独立テストで確認する。
