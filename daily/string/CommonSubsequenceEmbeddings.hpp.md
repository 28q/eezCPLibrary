---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_common_subsequence_embeddings.cpp
    title: tests/daily_common_subsequence_embeddings.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/CommonSubsequenceEmbeddings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/CommonSubsequenceEmbeddings.hpp
  bundledCode: "#line 2 \"daily/string/CommonSubsequenceEmbeddings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/CommonSubsequenceEmbeddings.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nstruct CommonSubsequenceEmbeddingFold {\n    T total;                  \
    \     // Includes the empty embedding pair.\n    std::vector<T> ending_at;   \
    \   // Nonempty pairs by their last index in the right sequence.\n};\n\n// add\
    \ is a commutative monoid with identity zero; each extend(_,i,j) is additive\n\
    // and preserves zero. empty is the contribution of the empty embedding pair.\n\
    template<class T, class Add, class Extend>\nCommonSubsequenceEmbeddingFold<T>\n\
    fold_common_subsequence_embeddings(std::size_t n, std::size_t m, T zero, T empty,\n\
    \                                   Add add, Extend extend) {\n    std::vector<T>\
    \ ending(m, zero);\n    if (m != 0) for (std::size_t i = 0; i < n; ++i) {\n  \
    \      T before = empty;\n        for (std::size_t j = 0; j < m; ++j) {\n    \
    \        const T old = ending[j];\n            ending[j] = add(old, extend(std::as_const(before),\
    \ i, j));\n            before = add(before, old);\n        }\n    }\n    T total\
    \ = empty;\n    for (std::size_t j = 0; j < m; ++j) {\n        const T value =\
    \ ending[j];\n        total = add(total, value);\n    }\n    return {std::move(total),\
    \ std::move(ending)};\n}\n\ntemplate<class A, class B, class Equal = std::equal_to<>>\n\
    CommonSubsequenceEmbeddingFold<std::uint64_t>\ncommon_subsequence_embedding_counts(const\
    \ A& a, const B& b, std::uint64_t mod,\n                                    Equal\
    \ eq = {}) {\n    using U = std::uint64_t;\n    if (!mod) throw std::invalid_argument(\"\
    common subsequence modulus must be nonzero\");\n    return fold_common_subsequence_embeddings(\n\
    \        a.size(), b.size(), U(0), U(1) % mod,\n        [mod](U x, U y) { return\
    \ x >= mod - y ? x - (mod - y) : x + y; },\n        [&](U prefix, std::size_t\
    \ i, std::size_t j) { return eq(a[i], b[j]) ? prefix : U(0); });\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/CommonSubsequenceEmbeddings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/CommonSubsequenceEmbeddings.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nstruct CommonSubsequenceEmbeddingFold {\n    T total;                  \
    \     // Includes the empty embedding pair.\n    std::vector<T> ending_at;   \
    \   // Nonempty pairs by their last index in the right sequence.\n};\n\n// add\
    \ is a commutative monoid with identity zero; each extend(_,i,j) is additive\n\
    // and preserves zero. empty is the contribution of the empty embedding pair.\n\
    template<class T, class Add, class Extend>\nCommonSubsequenceEmbeddingFold<T>\n\
    fold_common_subsequence_embeddings(std::size_t n, std::size_t m, T zero, T empty,\n\
    \                                   Add add, Extend extend) {\n    std::vector<T>\
    \ ending(m, zero);\n    if (m != 0) for (std::size_t i = 0; i < n; ++i) {\n  \
    \      T before = empty;\n        for (std::size_t j = 0; j < m; ++j) {\n    \
    \        const T old = ending[j];\n            ending[j] = add(old, extend(std::as_const(before),\
    \ i, j));\n            before = add(before, old);\n        }\n    }\n    T total\
    \ = empty;\n    for (std::size_t j = 0; j < m; ++j) {\n        const T value =\
    \ ending[j];\n        total = add(total, value);\n    }\n    return {std::move(total),\
    \ std::move(ending)};\n}\n\ntemplate<class A, class B, class Equal = std::equal_to<>>\n\
    CommonSubsequenceEmbeddingFold<std::uint64_t>\ncommon_subsequence_embedding_counts(const\
    \ A& a, const B& b, std::uint64_t mod,\n                                    Equal\
    \ eq = {}) {\n    using U = std::uint64_t;\n    if (!mod) throw std::invalid_argument(\"\
    common subsequence modulus must be nonzero\");\n    return fold_common_subsequence_embeddings(\n\
    \        a.size(), b.size(), U(0), U(1) % mod,\n        [mod](U x, U y) { return\
    \ x >= mod - y ? x - (mod - y) : x + y; },\n        [&](U prefix, std::size_t\
    \ i, std::size_t j) { return eq(a[i], b[j]) ? prefix : U(0); });\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/CommonSubsequenceEmbeddings.hpp
  requiredBy:
  - tests/daily_common_subsequence_embeddings.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/CommonSubsequenceEmbeddings.hpp
layout: document
title: "\u5171\u901A\u90E8\u5206\u5217\u3092\u4F5C\u308B\u6DFB\u5B57\u306E\u9078\u3073\
  \u65B9\u306E\u6570\u3048\u4E0A\u3052"
---

## 問題

2列 $A,B$ に対して、等しい値列になる部分列の添字の組を数える。
同じ値列でも、どちらかの添字集合が異なれば別の組とする。
全体に加え、$B$ の指定位置を最後に選ぶ組の数も求める。

## API

- `eez::daily::common_subsequence_embedding_counts(a,b,mod,eq=std::equal_to<>{})`：添字で参照できる2列、非零の `uint64_t` の法と一致判定を渡す。法が0なら `invalid_argument`。法は素数でなくてよく、1なら全結果が0になる。
- 返値の `total` は空列どうしの1組を含む。`ending_at[j]` は右列の位置 $j$ で終わる空でない組の数。どちらか一方の列が空なら空どうしの1組だけが残り、`ending_at` は長さ $$\lvert B\rvert$$ のゼロ配列になる。
- `fold_common_subsequence_embeddings(n,m,zero,empty,add,extend)`：重み付き版。`add` は単位元 `zero` の可換モノイド、`empty` は空の組の寄与。
- 各 `extend(x,i,j)` は、末尾に組 $(i,j)$ を足したときの寄与。重み付き版は元の列を受け取らないので、記号の一致条件を含む許可・禁止は `extend` 側で判定する。加法と零元を保つ写像を渡す。例えば許可する組には `x * w(i,j)`、禁止する組には `zero`。積は可換でなくてよい。

~~~cpp
#include "daily/string/CommonSubsequenceEmbeddings.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto count = eez::daily::common_subsequence_embedding_counts(
        std::vector<int>{1, 1}, std::vector<int>{1, 1}, 1000000007);
    assert(count.total == 6 && count.ending_at[0] == 2 && count.ending_at[1] == 3);
}
~~~

## 計算量

左列を一行ずつ走査する。右列の各位置について、前の行までにその位置で終わる組を集計しておく。
現在の行では、それより左で終わる組と空の組だけに末尾を足せる。

両列が非空なら時間 $O(NM)$、領域 $O(M)$。左列だけが空なら右列の初期化・集計に $O(M)$ 時間、右列が空なら定数時間・領域。一致判定や加算・拡張の1回の費用は一定とする。

## 検証問題

- [AtCoder ABC130 E: Common Subsequence](https://atcoder.jp/contests/abc130/tasks/abc130_e)
