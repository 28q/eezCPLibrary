---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/affine_xor_intersection.cpp
    title: tests/affine_xor_intersection.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-intersection-of-f2-vector-spaces.test.cpp
    title: verify/verify-yosupo-math/yosupo-intersection-of-f2-vector-spaces.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorIntersection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/AffineXorIntersection.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/AffineXorIntersection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorIntersection.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <span>\n#include <type_traits>\n#include <variant>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<class Word = std::uint64_t>\n\
    class AffineXorIntersection {\n    static_assert(std::is_integral_v<Word> && std::is_unsigned_v<Word>\
    \ && !std::is_same_v<Word, bool>);\n    static constexpr int width = std::numeric_limits<Word>::digits;\n\
    \    static_assert(width == 8 || width == 16 || width == 32 || width == 64);\n\
    \n    struct Row { Word value = 0, left = 0; };\n    std::array<Row, width> pivots_{};\n\
    \    std::vector<Word> directions_;\n\n    static Word bit(int i) { return Word(Word(1)\
    \ << i); }\n    static int head(Word x) { return std::bit_width(x) - 1; }\n\n\
    public:\n    struct Hit { Word origin; };\n    struct Disjoint { Word parity_mask;\
    \ };\n    using Answer = std::variant<Hit, Disjoint>;\n\n    AffineXorIntersection(std::span<const\
    \ Word> u, std::span<const Word> v) {\n        std::array<Word, width> intersection{};\n\
    \        const auto insert = [&](Row row) {\n            while (row.value) {\n\
    \                const int h = head(row.value);\n                if (!pivots_[h].value)\
    \ { pivots_[h] = row; return; }\n                row.value ^= pivots_[h].value;\n\
    \                row.left ^= pivots_[h].left;\n            }\n            // A\
    \ kernel relation of the combined generators yields a common direction.\n    \
    \        while (row.left) {\n                const int h = head(row.left);\n \
    \               if (!intersection[h]) { intersection[h] = row.left; return; }\n\
    \                row.left ^= intersection[h];\n            }\n        };\n   \
    \     for (Word x : u) insert({x, x});\n        for (Word x : v) insert({x, 0});\n\
    \        for (Word x : intersection) if (x) directions_.push_back(x);\n    }\n\
    \n    std::span<const Word> directions() const { return directions_; }\n\n   \
    \ Answer query(Word a, Word b) const {\n        Word residual = a ^ b, left =\
    \ 0;\n        for (int h = width; h-- > 0;) {\n            const auto& pivot =\
    \ pivots_[h];\n            if ((residual & bit(h)) && pivot.value) {\n       \
    \         residual ^= pivot.value;\n                left ^= pivot.left;\n    \
    \        }\n        }\n        if (!residual) return Hit{Word(a ^ left)};\n\n\
    \        // Pick a nonpivot residual bit, then satisfy pivot equations bottom-up.\n\
    \        const int r = std::countr_zero(residual);\n        Word mask = bit(r);\n\
    \        for (int h = r + 1; h < width; ++h)\n            if (std::popcount(Word(mask\
    \ & pivots_[h].value)) % 2) mask |= bit(h);\n        return Disjoint{mask};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/AffineXorIntersection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorIntersection.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <span>\n#include <type_traits>\n#include <variant>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<class Word = std::uint64_t>\n\
    class AffineXorIntersection {\n    static_assert(std::is_integral_v<Word> && std::is_unsigned_v<Word>\
    \ && !std::is_same_v<Word, bool>);\n    static constexpr int width = std::numeric_limits<Word>::digits;\n\
    \    static_assert(width == 8 || width == 16 || width == 32 || width == 64);\n\
    \n    struct Row { Word value = 0, left = 0; };\n    std::array<Row, width> pivots_{};\n\
    \    std::vector<Word> directions_;\n\n    static Word bit(int i) { return Word(Word(1)\
    \ << i); }\n    static int head(Word x) { return std::bit_width(x) - 1; }\n\n\
    public:\n    struct Hit { Word origin; };\n    struct Disjoint { Word parity_mask;\
    \ };\n    using Answer = std::variant<Hit, Disjoint>;\n\n    AffineXorIntersection(std::span<const\
    \ Word> u, std::span<const Word> v) {\n        std::array<Word, width> intersection{};\n\
    \        const auto insert = [&](Row row) {\n            while (row.value) {\n\
    \                const int h = head(row.value);\n                if (!pivots_[h].value)\
    \ { pivots_[h] = row; return; }\n                row.value ^= pivots_[h].value;\n\
    \                row.left ^= pivots_[h].left;\n            }\n            // A\
    \ kernel relation of the combined generators yields a common direction.\n    \
    \        while (row.left) {\n                const int h = head(row.left);\n \
    \               if (!intersection[h]) { intersection[h] = row.left; return; }\n\
    \                row.left ^= intersection[h];\n            }\n        };\n   \
    \     for (Word x : u) insert({x, x});\n        for (Word x : v) insert({x, 0});\n\
    \        for (Word x : intersection) if (x) directions_.push_back(x);\n    }\n\
    \n    std::span<const Word> directions() const { return directions_; }\n\n   \
    \ Answer query(Word a, Word b) const {\n        Word residual = a ^ b, left =\
    \ 0;\n        for (int h = width; h-- > 0;) {\n            const auto& pivot =\
    \ pivots_[h];\n            if ((residual & bit(h)) && pivot.value) {\n       \
    \         residual ^= pivot.value;\n                left ^= pivot.left;\n    \
    \        }\n        }\n        if (!residual) return Hit{Word(a ^ left)};\n\n\
    \        // Pick a nonpivot residual bit, then satisfy pivot equations bottom-up.\n\
    \        const int r = std::countr_zero(residual);\n        Word mask = bit(r);\n\
    \        for (int h = r + 1; h < width; ++h)\n            if (std::popcount(Word(mask\
    \ & pivots_[h].value)) % 2) mask |= bit(h);\n        return Disjoint{mask};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/AffineXorIntersection.hpp
  requiredBy:
  - tests/affine_xor_intersection.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-intersection-of-f2-vector-spaces.test.cpp
documentation_of: daily/linear-algebra/AffineXorIntersection.hpp
layout: document
title: "XOR \u30A2\u30D5\u30A3\u30F3\u7A7A\u9593\u306E\u5171\u901A\u90E8\u5206\u3068\
  \u5206\u96E2\u8A3C\u660E"
---

固定した2つの XOR 線形空間 U、V に対して、原点のずらし方を変えながら
`(a XOR U) ∩ (b XOR V)` を調べます。共通部分が空なら、そのことを検証できるパリティマスクを返します。

## API

`eez::daily::AffineXorIntersection<Word>(generators_u, generators_v)` を構築します。
生成元は `std::span<const Word>` です。Word は8・16・32・64ビットの符号なし整数で、既定は `uint64_t` です。
線型従属・重複・ゼロを含む生成元列も使えます。

- `directions()`：共通の方向空間 U∩V の線型独立な基底を読み取り専用 span で返します。
  基底の各要素は最上位のセットビットの位置が異なります。span は索引の生存中だけ有効です。
- `query(a,b)`：`std::variant<Hit, Disjoint>` を返します。
  - `Hit{origin}`：共通部分中の1点。共通部分の全体は origin と U∩V の要素との XOR です。
  - `Disjoint{parity_mask}`：U、V の全ての生成元 g に対して
    `popcount(parity_mask & g)` は偶数、`popcount(parity_mask & (a^b))` は奇数です。
    従って、2つのアフィン空間はこのパリティの値で分離されています。

```cpp
#include "daily/linear-algebra/AffineXorIntersection.hpp"
#include <cassert>
#include <cstdint>
#include <variant>

int main() {
    using Index = eez::daily::AffineXorIntersection<std::uint64_t>;
    const std::uint64_t u[]{1, 2}, v[]{2, 4};
    const Index index(u, v);
    assert(index.directions().size() == 1 && index.directions()[0] == 2);
    assert(std::holds_alternative<Index::Hit>(index.query(1, 4)));
    assert(std::get<Index::Disjoint>(index.query(8, 0)).parity_mask == 8);
}
```

## アルゴリズムと計算量

U と V の生成元を同じ消去表に挿入し、消去行には U 側で選んだ生成元の XOR も記録します。
全体の合成値が0になった従属関係から、共通方向の基底を作ります。
原点の差 a XOR b が消去できれば、U 側の成分を a に加えて共通原点が得られます。
消去できなければ残った非ピボットビットを1つ選び、各消去行とのパリティが0となるよう
ピボット側のビットを下位から決めます。

ビット幅 W、生成元数 n,m に対し、構築 $O(WK)$（$K=n+m>0$）、照会 $O(W)$、
構築データのメモリは $O(W)$。生成元がなければ構築は $O(W)$。元の生成元を保持しておく必要はありません。

検証：[Intersection of F₂ Vector Spaces](https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces)（原点を移さない場合）。
アフィン原点と分離証明は、別の部分集合全探索で検証します。
