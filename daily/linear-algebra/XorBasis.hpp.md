---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/tree/StaticTreePathXorBasis.hpp
    title: "\u6728\u306E\u30D1\u30B9\u4E0A\u306E\u90E8\u5206\u96C6\u5408 XOR \u57FA\
      \u5E95 (StaticTreePathXorBasis)"
  - icon: ':warning:'
    path: tests/daily_static_tree_path_xor_basis.cpp
    title: tests/daily_static_tree_path_xor_basis.cpp
  - icon: ':warning:'
    path: tests/xor_basis.cpp
    title: tests/xor_basis.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/XorBasis.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/XorBasis.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/XorBasis.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/XorBasis.hpp.html\n\
    \n#include <array>\n#include <cassert>\n#include <concepts>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <type_traits>\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::unsigned_integral Word = std::uint64_t>\n    requires (!std::same_as<Word,\
    \ bool> && std::same_as<Word, std::remove_cv_t<Word>>)\nclass XorBasis {\n   \
    \ static constexpr int bits = std::numeric_limits<Word>::digits;\n    std::array<Word,\
    \ bits> pivot{};\n    std::array<int, bits> inserted{};\n    int count = 0;\n\n\
    \    static bool bit(Word x, int k) { return (x >> k) & Word(1); }\n\npublic:\n\
    \    int rank() const { return count; }\n\n    bool insert(Word x) {\n       \
    \ for (int i = bits; i-- > 0;) if (bit(x, i)) {\n            if (pivot[i]) x ^=\
    \ pivot[i];\n            else {\n                pivot[i] = x;\n             \
    \   inserted[count++] = i;\n                return true;\n            }\n    \
    \    }\n        return false;\n    }\n    Word minimum(Word offset = 0) const\
    \ {\n        for (int i = bits; i-- > 0;)\n            if (bit(offset, i)) offset\
    \ ^= pivot[i];\n        return offset;\n    }\n    Word maximum(Word offset =\
    \ 0) const {\n        for (int i = bits; i-- > 0;)\n            if (!bit(offset,\
    \ i)) offset ^= pivot[i];\n        return offset;\n    }\n    bool contains(Word\
    \ x) const { return minimum(x) == 0; }\n\n    // k is the zero-based index of\
    \ a distinct value in offset XOR span.\n    std::optional<Word> kth(Word offset,\
    \ Word k) const {\n        if (count < bits && (k >> count) != 0) return std::nullopt;\n\
    \        int r = count;\n        for (int i = bits; i-- > 0;) if (pivot[i]) {\n\
    \            // After assigning higher pivots, this pivot splits the remaining\n\
    \            // values equally into the 0-bit and 1-bit halves.\n            if\
    \ (bit(offset, i) != bit(k, --r)) offset ^= pivot[i];\n        }\n        return\
    \ offset;\n    }\n\n    // Tokens denote depths on the current history (not discarded\
    \ branches).\n    int snapshot() const { return count; }\n    void rollback(int\
    \ token) {\n        assert(0 <= token && token <= count);\n        while (count\
    \ > token) pivot[inserted[--count]] = 0;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/XorBasis.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/XorBasis.hpp.html\n\
    \n#include <array>\n#include <cassert>\n#include <concepts>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <type_traits>\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::unsigned_integral Word = std::uint64_t>\n    requires (!std::same_as<Word,\
    \ bool> && std::same_as<Word, std::remove_cv_t<Word>>)\nclass XorBasis {\n   \
    \ static constexpr int bits = std::numeric_limits<Word>::digits;\n    std::array<Word,\
    \ bits> pivot{};\n    std::array<int, bits> inserted{};\n    int count = 0;\n\n\
    \    static bool bit(Word x, int k) { return (x >> k) & Word(1); }\n\npublic:\n\
    \    int rank() const { return count; }\n\n    bool insert(Word x) {\n       \
    \ for (int i = bits; i-- > 0;) if (bit(x, i)) {\n            if (pivot[i]) x ^=\
    \ pivot[i];\n            else {\n                pivot[i] = x;\n             \
    \   inserted[count++] = i;\n                return true;\n            }\n    \
    \    }\n        return false;\n    }\n    Word minimum(Word offset = 0) const\
    \ {\n        for (int i = bits; i-- > 0;)\n            if (bit(offset, i)) offset\
    \ ^= pivot[i];\n        return offset;\n    }\n    Word maximum(Word offset =\
    \ 0) const {\n        for (int i = bits; i-- > 0;)\n            if (!bit(offset,\
    \ i)) offset ^= pivot[i];\n        return offset;\n    }\n    bool contains(Word\
    \ x) const { return minimum(x) == 0; }\n\n    // k is the zero-based index of\
    \ a distinct value in offset XOR span.\n    std::optional<Word> kth(Word offset,\
    \ Word k) const {\n        if (count < bits && (k >> count) != 0) return std::nullopt;\n\
    \        int r = count;\n        for (int i = bits; i-- > 0;) if (pivot[i]) {\n\
    \            // After assigning higher pivots, this pivot splits the remaining\n\
    \            // values equally into the 0-bit and 1-bit halves.\n            if\
    \ (bit(offset, i) != bit(k, --r)) offset ^= pivot[i];\n        }\n        return\
    \ offset;\n    }\n\n    // Tokens denote depths on the current history (not discarded\
    \ branches).\n    int snapshot() const { return count; }\n    void rollback(int\
    \ token) {\n        assert(0 <= token && token <= count);\n        while (count\
    \ > token) pivot[inserted[--count]] = 0;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/XorBasis.hpp
  requiredBy:
  - tests/xor_basis.cpp
  - tests/daily_static_tree_path_xor_basis.cpp
  - daily/tree/StaticTreePathXorBasis.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/XorBasis.hpp
layout: document
title: "\u9806\u4F4D\u691C\u7D22\u3068\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u304C\u3067\
  \u304D\u308B XOR \u57FA\u5E95 (XorBasis)"
---

整数を XOR で組み合わせて作れる値の集合を管理します。
値の追加や巻き戻しに加えて、作れる値の最小値・最大値・指定順位の値を返します。
初期値に XOR して得られる値の集合についても、同じ検索ができます。

```cpp
#include "daily/linear-algebra/XorBasis.hpp"

int main() {
    eez::daily::XorBasis<> b;
    b.insert(3);
    int saved = b.snapshot();
    if (!b.insert(5) || b.insert(6)) return 1;
    // 0, 3, 5, 6 のうち小さいほうから 0 始まりで 2 番目は 5。
    if (b.kth(0, 2) != 5 || b.maximum(8) != 14) return 1;
    b.rollback(saved);
    return b.rank() != 1 || b.contains(5);
}
```

## API

型名は `eez::daily::XorBasis<Word>` です。
`Word` の既定型は `std::uint64_t`。修飾のない符号なし整数型を指定します
（`bool` を除く）。

| 操作 | 意味 |
| --- | --- |
| `bool insert(Word x)` | 値を追加する。作れる値の集合が広がった場合は true |
| `int rank() const` | 基底の次元 |
| `bool contains(Word x) const` | x を作れるか |
| `Word minimum(Word offset = 0) const` | 作れる各値に offset を XOR したときの最小値 |
| `Word maximum(Word offset = 0) const` | 同じ集合での最大値 |
| `std::optional<Word> kth(Word offset, Word k) const` | 同じ集合の異なる値を昇順に並べたときの 0 始まりの第 k 要素 |
| `int snapshot() const` | 現在の履歴の深さを印として返す |
| `void rollback(int token)` | 現在の履歴に残っている印まで巻き戻す |

空集合からの XOR は 0 なので、追加前でも 0 は作れます。
k が範囲外なら `std::nullopt` を返します。
完全階数のときは `Word` で表せるすべての k が有効です。
印は現在の履歴の深さであって、巻き戻した先から別の追加をした後、
前の履歴へ分岐し直すためのものではありません。

## 仕組みと計算量

各基底ベクトルの最上位ビットを互いに異ならせます。
上位の基底から順に見ると、その最上位ビットの値が 0 の候補と
1 の候補に半分ずつ分かれます。
順位のビットを上から読んで、どちらの半分へ進むかを選びます。
追加で既存の基底を書き換えないため、巻き戻しは追加した基底を取り除くだけです。

`Word` のビット数を B とすると、検索と追加は O(B)、領域は O(B)。
`rank` と `snapshot` は O(1)、`rollback` は取り除く基底数に比例します。
C++20 で動作し、AVX2 は不要です。
