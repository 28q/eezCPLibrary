---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/edge_range_connectivity.cpp
    title: benchmarks/edge_range_connectivity.cpp
  - icon: ':warning:'
    path: daily/algorithm/SubarrayXorEndingIndex.hpp
    title: "\u9577\u3055\u5236\u7D04\u4ED8\u304D\u9023\u7D9A\u533A\u9593\u306E XOR\
      \ \u9806\u4F4D"
  - icon: ':warning:'
    path: daily/data-structure/EliasFano.hpp
    title: "Elias\u2013Fano \u306B\u3088\u308B\u5358\u8ABF\u6574\u6570\u5217\u306E\
      \u5727\u7E2E\u3068\u63A2\u7D22"
  - icon: ':warning:'
    path: daily/data-structure/StaticRangeDistinctValueIndex.hpp
    title: "\u533A\u9593\u5185\u306E\u7570\u306A\u308B\u5024\u306E\u500B\u6570\u30FB\
      \u9806\u4F4D"
  - icon: ':warning:'
    path: daily/string/FMIndex.hpp
    title: "FM-index\u306B\u3088\u308B\u30D0\u30A4\u30C8\u5217\u306E\u7167\u5408\u3068\
      \u51FA\u73FE\u4F4D\u7F6E"
  - icon: ':warning:'
    path: fast/graph/EdgeRangeConnectivity.hpp
    title: "\u8FBA\u5217\u306E\u533A\u9593\u306B\u304A\u3051\u308B\u9023\u7D50\u6210\
      \u5206\u6570\u30FB\u4E8C\u90E8\u6027"
  - icon: ':warning:'
    path: tests/daily_rank_inversion_rectangle.cpp
    title: tests/daily_rank_inversion_rectangle.cpp
  - icon: ':warning:'
    path: tests/daily_rollback_queues_and_rank.cpp
    title: tests/daily_rollback_queues_and_rank.cpp
  - icon: ':warning:'
    path: tests/daily_static_range_distinct_value_index.cpp
    title: tests/daily_static_range_distinct_value_index.cpp
  - icon: ':warning:'
    path: tests/daily_subarray_xor_ending_index.cpp
    title: tests/daily_subarray_xor_ending_index.cpp
  - icon: ':warning:'
    path: tests/daily_text_indices.cpp
    title: tests/daily_text_indices.cpp
  - icon: ':warning:'
    path: tests/fast_edge_range_connectivity.cpp
    title: tests/fast_edge_range_connectivity.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/StaticBitVector.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StaticBitVector.hpp
  bundledCode: "#line 2 \"daily/data-structure/StaticBitVector.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticBitVector.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <cstdint>\n#include <vector>\n\nnamespace eez::daily {\n\nclass StaticBitVector\
    \ {\n    std::size_t n_;\n    std::vector<std::uint64_t> words_;\n    std::vector<std::size_t>\
    \ prefix_;\n\n    static std::uint64_t mask(std::size_t n) {\n        return n\
    \ == 64 ? ~std::uint64_t(0) : (std::uint64_t(1) << n) - 1;\n    }\n\npublic:\n\
    \    explicit StaticBitVector(const std::vector<bool>& bits)\n        : n_(bits.size()),\
    \ words_(n_ / 64 + (n_ % 64 != 0)), prefix_(words_.size() + 1) {\n        for\
    \ (std::size_t i = 0; i < n_; ++i)\n            if (bits[i]) words_[i / 64] |=\
    \ std::uint64_t(1) << (i % 64);\n        for (std::size_t i = 0; i < words_.size();\
    \ ++i)\n            prefix_[i + 1] = prefix_[i] + std::popcount(words_[i]);\n\
    \    }\n\n    std::size_t size() const { return n_; }\n    bool get(std::size_t\
    \ i) const { assert(i < n_); return (words_[i / 64] >> (i % 64)) & 1; }\n\n  \
    \  std::size_t rank(std::size_t r, bool bit = true) const {\n        assert(r\
    \ <= n_);\n        auto ones = prefix_[r / 64];\n        if (r % 64) ones += std::popcount(words_[r\
    \ / 64] & mask(r % 64));\n        return bit ? ones : r - ones;\n    }\n\n   \
    \ std::size_t select(std::size_t k, bool bit = true) const {\n        if (k >=\
    \ rank(n_, bit)) return n_;\n        auto before = [&](std::size_t b) {\n    \
    \        const auto pos = b < words_.size() ? b * 64 : n_;\n            return\
    \ bit ? prefix_[b] : pos - prefix_[b];\n        };\n        std::size_t lo = 0,\
    \ hi = words_.size();\n        while (hi - lo > 1) {\n            const auto m\
    \ = lo + (hi - lo) / 2;\n            if (before(m) <= k) lo = m; else hi = m;\n\
    \        }\n        auto w = bit ? words_[lo] : ~words_[lo] & mask(std::min<std::size_t>(64,\
    \ n_ - lo * 64));\n        for (k -= before(lo); k; --k) w &= w - 1;\n       \
    \ return lo * 64 + std::countr_zero(w);\n    }\n\n    std::size_t next(std::size_t\
    \ i, bool bit = true) const { return select(rank(i, bit), bit); }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StaticBitVector.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/StaticBitVector.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <cstdint>\n#include <vector>\n\nnamespace eez::daily {\n\nclass StaticBitVector\
    \ {\n    std::size_t n_;\n    std::vector<std::uint64_t> words_;\n    std::vector<std::size_t>\
    \ prefix_;\n\n    static std::uint64_t mask(std::size_t n) {\n        return n\
    \ == 64 ? ~std::uint64_t(0) : (std::uint64_t(1) << n) - 1;\n    }\n\npublic:\n\
    \    explicit StaticBitVector(const std::vector<bool>& bits)\n        : n_(bits.size()),\
    \ words_(n_ / 64 + (n_ % 64 != 0)), prefix_(words_.size() + 1) {\n        for\
    \ (std::size_t i = 0; i < n_; ++i)\n            if (bits[i]) words_[i / 64] |=\
    \ std::uint64_t(1) << (i % 64);\n        for (std::size_t i = 0; i < words_.size();\
    \ ++i)\n            prefix_[i + 1] = prefix_[i] + std::popcount(words_[i]);\n\
    \    }\n\n    std::size_t size() const { return n_; }\n    bool get(std::size_t\
    \ i) const { assert(i < n_); return (words_[i / 64] >> (i % 64)) & 1; }\n\n  \
    \  std::size_t rank(std::size_t r, bool bit = true) const {\n        assert(r\
    \ <= n_);\n        auto ones = prefix_[r / 64];\n        if (r % 64) ones += std::popcount(words_[r\
    \ / 64] & mask(r % 64));\n        return bit ? ones : r - ones;\n    }\n\n   \
    \ std::size_t select(std::size_t k, bool bit = true) const {\n        if (k >=\
    \ rank(n_, bit)) return n_;\n        auto before = [&](std::size_t b) {\n    \
    \        const auto pos = b < words_.size() ? b * 64 : n_;\n            return\
    \ bit ? prefix_[b] : pos - prefix_[b];\n        };\n        std::size_t lo = 0,\
    \ hi = words_.size();\n        while (hi - lo > 1) {\n            const auto m\
    \ = lo + (hi - lo) / 2;\n            if (before(m) <= k) lo = m; else hi = m;\n\
    \        }\n        auto w = bit ? words_[lo] : ~words_[lo] & mask(std::min<std::size_t>(64,\
    \ n_ - lo * 64));\n        for (k -= before(lo); k; --k) w &= w - 1;\n       \
    \ return lo * 64 + std::countr_zero(w);\n    }\n\n    std::size_t next(std::size_t\
    \ i, bool bit = true) const { return select(rank(i, bit), bit); }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/StaticBitVector.hpp
  requiredBy:
  - fast/graph/EdgeRangeConnectivity.hpp
  - benchmarks/edge_range_connectivity.cpp
  - daily/algorithm/SubarrayXorEndingIndex.hpp
  - daily/data-structure/StaticRangeDistinctValueIndex.hpp
  - daily/data-structure/EliasFano.hpp
  - daily/string/FMIndex.hpp
  - tests/daily_subarray_xor_ending_index.cpp
  - tests/daily_rank_inversion_rectangle.cpp
  - tests/fast_edge_range_connectivity.cpp
  - tests/daily_static_range_distinct_value_index.cpp
  - tests/daily_rollback_queues_and_rank.cpp
  - tests/daily_text_indices.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/StaticBitVector.hpp
layout: document
title: "\u9759\u7684\u30D3\u30C3\u30C8\u5217\u306E rank / select"
---

更新のない $0,1$ の列に対して、先頭からの出現回数や指定した出現順の位置を求める。

## API

- `StaticBitVector(bits)`：`vector<bool>` から構築。`get(i)` で点を参照。
- `rank(r, bit=true)`：$[0,r)$ のうち `bit` と一致する数。
- `select(k, bit=true)`：$0$ 始まりで $k$ 番目の `bit` の添字。足りなければ `size()`。順位超過は有効な入力なので、アサート失敗にはならない。
- `next(i, bit=true)`：$i$ 以上で最初に `bit` と一致する添字。なければ `size()`。

`rank` と `next` は境界 0 と $N$ を含めて指定できる。`rank(N,bit)` は全体の個数、`next(N,bit)` は $N$。
`get(i)` は $0\le i<N$ のみ有効。添字範囲は assert で検査し、例外による検査はしない。
`false` でゼロの照会に切り替えます。最終ワードの未使用ビットは列に含めません。

## 計算量

長さ $N$ として、構築 $O(N)$、領域 $O(\lceil N/64\rceil)$ ワード（空なら定数）。
点・rank は $O(1)$。select・next はワードを二分探索した後、そのワードの高々 63 個の下位ビットを落として位置を求めるため最悪 $O(\log N)$。$N\le1$、または該当位置がないときは $O(1)$。
