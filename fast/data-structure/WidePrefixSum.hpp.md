---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/wide_prefix_sum.cpp
    title: benchmarks/wide_prefix_sum.cpp
  - icon: ':warning:'
    path: tests/wide_prefix_sum.cpp
    title: tests/wide_prefix_sum.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-point-add-range-sum-wide.test.cpp
    title: verify/verify-yosupo-ds/yosupo-point-add-range-sum-wide.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/WidePrefixSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/WidePrefixSum.hpp
  bundledCode: "#line 2 \"fast/data-structure/WidePrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/WidePrefixSum.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n#if defined(__AVX2__)\n#include <immintrin.h>\n#endif\n\nnamespace\
    \ eez::fast {\n\n// Point addition and half-open range sums modulo 2^32/2^64.\n\
    // Store each node's *exclusive* child prefixes in one aligned cache line.\ntemplate<class\
    \ U = std::uint64_t>\nclass WidePrefixSum {\n    static_assert(std::is_same_v<U,\
    \ std::uint32_t> || std::is_same_v<U, std::uint64_t>);\n    static constexpr unsigned\
    \ B = 64 / sizeof(U);\n    static constexpr unsigned LOG = B == 8 ? 3 : 4;\n \
    \   static constexpr int MAX_LEVELS = (31 + LOG - 1) / LOG;\n    struct alignas(64)\
    \ Block { U value[B]{}; };\n    std::vector<Block> data_;\n    std::array<unsigned,\
    \ MAX_LEVELS> offset_{};\n    int n_ = 0, levels_ = 0;\n    void init(int n) {\n\
    \        if (n < 0) throw std::length_error(\"WidePrefixSum: negative size\");\n\
    \        n_ = n;\n        // Materialise a sentinel slot for prefix_sum(n), even\
    \ on a block boundary.\n        unsigned slots = static_cast<unsigned>(n) + 1,\
    \ total = 0;\n        do {\n            unsigned blocks = (slots - 1) / B + 1;\n\
    \            offset_[levels_++] = total;\n            total += blocks;\n     \
    \       slots = blocks;\n        } while (slots > 1);\n        data_.resize(total);\n\
    \    }\n    static constexpr auto masks() {\n        std::array<Block, B> a{};\n\
    \        for (unsigned j = 0; j < B; ++j)\n            for (unsigned k = j + 1;\
    \ k < B; ++k) a[j].value[k] = ~U(0);\n        return a;\n    }\n    static inline\
    \ void add_block(Block& b, unsigned j, U delta) noexcept {\n#if defined(__AVX2__)\n\
    \        alignas(64) static constexpr auto mask = masks();\n        __m256i val;\n\
    \        if constexpr (sizeof(U) == 8) val = _mm256_set1_epi64x(std::bit_cast<std::int64_t>(delta));\n\
    \        else val = _mm256_set1_epi32(std::bit_cast<std::int32_t>(delta));\n \
    \       auto* dst = reinterpret_cast<__m256i*>(b.value);\n        auto* bits =\
    \ reinterpret_cast<const __m256i*>(mask[j].value);\n        for (unsigned k =\
    \ 0; k < 2; ++k) {\n            __m256i a = _mm256_load_si256(dst+k);\n      \
    \      __m256i d = _mm256_and_si256(val, _mm256_load_si256(bits+k));\n       \
    \     if constexpr (sizeof(U) == 8) a = _mm256_add_epi64(a,d);\n            else\
    \ a = _mm256_add_epi32(a,d);\n            _mm256_store_si256(dst+k,a);\n     \
    \   }\n#else\n        for (unsigned k=j+1; k<B; ++k) b.value[k] += delta;\n#endif\n\
    \    }\n    template<unsigned L>\n    U get_level(unsigned x) const noexcept {\n\
    \        if constexpr (L >= MAX_LEVELS) return 0;\n        else {\n          \
    \  unsigned p = x >> (L*LOG);\n            return data_[offset_[L] + p/B].value[p\
    \ % B];\n        }\n    }\n    template<unsigned L>\n    void add_level(unsigned\
    \ x, U delta) noexcept {\n        if constexpr (L < MAX_LEVELS) {\n          \
    \  unsigned p = x >> (L*LOG);\n            add_block(data_[offset_[L] + p/B],\
    \ p % B, delta);\n        }\n    }\n    template<class F> static void visit(int\
    \ levels, F f) noexcept {\n        // A fixed shift per level exposes independent\
    \ loads to the processor.\n        switch (levels) {\n        case 11: f.template\
    \ operator()<10>(); [[fallthrough]];\n        case 10: f.template operator()<9>();\
    \ [[fallthrough]];\n        case 9: f.template operator()<8>(); [[fallthrough]];\n\
    \        case 8: f.template operator()<7>(); [[fallthrough]];\n        case 7:\
    \ f.template operator()<6>(); [[fallthrough]];\n        case 6: f.template operator()<5>();\
    \ [[fallthrough]];\n        case 5: f.template operator()<4>(); [[fallthrough]];\n\
    \        case 4: f.template operator()<3>(); [[fallthrough]];\n        case 3:\
    \ f.template operator()<2>(); [[fallthrough]];\n        case 2: f.template operator()<1>();\
    \ [[fallthrough]];\n        case 1: f.template operator()<0>(); break;\n     \
    \   }\n    }\npublic:\n    explicit WidePrefixSum(int n = 0) { init(n); }\n  \
    \  explicit WidePrefixSum(const std::vector<U>& a) {\n        if (a.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"WidePrefixSum: size exceeds int\");\n \
    \       init(static_cast<int>(a.size()));\n        for (std::size_t i=0; i<a.size();\
    \ ++i) data_[i/B].value[i%B] = a[i];\n        for (int l=0; l<levels_; ++l) {\n\
    \            unsigned start=offset_[l], end=l+1<levels_ ? offset_[l+1] : static_cast<unsigned>(data_.size());\n\
    \            for (unsigned b=0;b<end-start;++b) {\n                U sum=0;\n\
    \                for (U& v : data_[start+b].value) { U t=v; v=sum; sum+=t; }\n\
    \                if (l+1<levels_) data_[end+b/B].value[b%B]=sum;\n           \
    \ }\n        }\n    }\n    int size() const noexcept { return n_; }\n    std::size_t\
    \ storage_bytes() const noexcept { return sizeof(Block)*data_.capacity(); }\n\
    \    void add(int i, U delta) noexcept {\n        assert(0<=i && i<n_);\n    \
    \    visit(levels_, [&]<unsigned L>() { add_level<L>(static_cast<unsigned>(i),delta);\
    \ });\n    }\n    U prefix_sum(int r) const noexcept {\n        assert(0<=r &&\
    \ r<=n_);\n        U sum=0;\n        visit(levels_, [&]<unsigned L>() { sum+=get_level<L>(static_cast<unsigned>(r));\
    \ });\n        return sum;\n    }\n    U sum(int l, int r) const noexcept {\n\
    \        assert(0<=l && l<=r && r<=n_);\n        // Ancestor prefix terms above\
    \ the highest differing digit cancel.\n        unsigned diff = static_cast<unsigned>(l\
    \ ^ r);\n        if (diff < B) {\n            const U* v = data_[static_cast<unsigned>(l)/B].value;\n\
    \            return v[static_cast<unsigned>(r)%B] - v[static_cast<unsigned>(l)%B];\n\
    \        }\n        const int levels = (std::bit_width(diff) + LOG - 1) / LOG;\n\
    \        U left=0,right=0;\n        visit(levels, [&]<unsigned L>() {\n      \
    \      left+=get_level<L>(static_cast<unsigned>(l));\n            right+=get_level<L>(static_cast<unsigned>(r));\n\
    \        });\n        return right-left;\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/WidePrefixSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/WidePrefixSum.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n#if defined(__AVX2__)\n#include <immintrin.h>\n#endif\n\nnamespace\
    \ eez::fast {\n\n// Point addition and half-open range sums modulo 2^32/2^64.\n\
    // Store each node's *exclusive* child prefixes in one aligned cache line.\ntemplate<class\
    \ U = std::uint64_t>\nclass WidePrefixSum {\n    static_assert(std::is_same_v<U,\
    \ std::uint32_t> || std::is_same_v<U, std::uint64_t>);\n    static constexpr unsigned\
    \ B = 64 / sizeof(U);\n    static constexpr unsigned LOG = B == 8 ? 3 : 4;\n \
    \   static constexpr int MAX_LEVELS = (31 + LOG - 1) / LOG;\n    struct alignas(64)\
    \ Block { U value[B]{}; };\n    std::vector<Block> data_;\n    std::array<unsigned,\
    \ MAX_LEVELS> offset_{};\n    int n_ = 0, levels_ = 0;\n    void init(int n) {\n\
    \        if (n < 0) throw std::length_error(\"WidePrefixSum: negative size\");\n\
    \        n_ = n;\n        // Materialise a sentinel slot for prefix_sum(n), even\
    \ on a block boundary.\n        unsigned slots = static_cast<unsigned>(n) + 1,\
    \ total = 0;\n        do {\n            unsigned blocks = (slots - 1) / B + 1;\n\
    \            offset_[levels_++] = total;\n            total += blocks;\n     \
    \       slots = blocks;\n        } while (slots > 1);\n        data_.resize(total);\n\
    \    }\n    static constexpr auto masks() {\n        std::array<Block, B> a{};\n\
    \        for (unsigned j = 0; j < B; ++j)\n            for (unsigned k = j + 1;\
    \ k < B; ++k) a[j].value[k] = ~U(0);\n        return a;\n    }\n    static inline\
    \ void add_block(Block& b, unsigned j, U delta) noexcept {\n#if defined(__AVX2__)\n\
    \        alignas(64) static constexpr auto mask = masks();\n        __m256i val;\n\
    \        if constexpr (sizeof(U) == 8) val = _mm256_set1_epi64x(std::bit_cast<std::int64_t>(delta));\n\
    \        else val = _mm256_set1_epi32(std::bit_cast<std::int32_t>(delta));\n \
    \       auto* dst = reinterpret_cast<__m256i*>(b.value);\n        auto* bits =\
    \ reinterpret_cast<const __m256i*>(mask[j].value);\n        for (unsigned k =\
    \ 0; k < 2; ++k) {\n            __m256i a = _mm256_load_si256(dst+k);\n      \
    \      __m256i d = _mm256_and_si256(val, _mm256_load_si256(bits+k));\n       \
    \     if constexpr (sizeof(U) == 8) a = _mm256_add_epi64(a,d);\n            else\
    \ a = _mm256_add_epi32(a,d);\n            _mm256_store_si256(dst+k,a);\n     \
    \   }\n#else\n        for (unsigned k=j+1; k<B; ++k) b.value[k] += delta;\n#endif\n\
    \    }\n    template<unsigned L>\n    U get_level(unsigned x) const noexcept {\n\
    \        if constexpr (L >= MAX_LEVELS) return 0;\n        else {\n          \
    \  unsigned p = x >> (L*LOG);\n            return data_[offset_[L] + p/B].value[p\
    \ % B];\n        }\n    }\n    template<unsigned L>\n    void add_level(unsigned\
    \ x, U delta) noexcept {\n        if constexpr (L < MAX_LEVELS) {\n          \
    \  unsigned p = x >> (L*LOG);\n            add_block(data_[offset_[L] + p/B],\
    \ p % B, delta);\n        }\n    }\n    template<class F> static void visit(int\
    \ levels, F f) noexcept {\n        // A fixed shift per level exposes independent\
    \ loads to the processor.\n        switch (levels) {\n        case 11: f.template\
    \ operator()<10>(); [[fallthrough]];\n        case 10: f.template operator()<9>();\
    \ [[fallthrough]];\n        case 9: f.template operator()<8>(); [[fallthrough]];\n\
    \        case 8: f.template operator()<7>(); [[fallthrough]];\n        case 7:\
    \ f.template operator()<6>(); [[fallthrough]];\n        case 6: f.template operator()<5>();\
    \ [[fallthrough]];\n        case 5: f.template operator()<4>(); [[fallthrough]];\n\
    \        case 4: f.template operator()<3>(); [[fallthrough]];\n        case 3:\
    \ f.template operator()<2>(); [[fallthrough]];\n        case 2: f.template operator()<1>();\
    \ [[fallthrough]];\n        case 1: f.template operator()<0>(); break;\n     \
    \   }\n    }\npublic:\n    explicit WidePrefixSum(int n = 0) { init(n); }\n  \
    \  explicit WidePrefixSum(const std::vector<U>& a) {\n        if (a.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"WidePrefixSum: size exceeds int\");\n \
    \       init(static_cast<int>(a.size()));\n        for (std::size_t i=0; i<a.size();\
    \ ++i) data_[i/B].value[i%B] = a[i];\n        for (int l=0; l<levels_; ++l) {\n\
    \            unsigned start=offset_[l], end=l+1<levels_ ? offset_[l+1] : static_cast<unsigned>(data_.size());\n\
    \            for (unsigned b=0;b<end-start;++b) {\n                U sum=0;\n\
    \                for (U& v : data_[start+b].value) { U t=v; v=sum; sum+=t; }\n\
    \                if (l+1<levels_) data_[end+b/B].value[b%B]=sum;\n           \
    \ }\n        }\n    }\n    int size() const noexcept { return n_; }\n    std::size_t\
    \ storage_bytes() const noexcept { return sizeof(Block)*data_.capacity(); }\n\
    \    void add(int i, U delta) noexcept {\n        assert(0<=i && i<n_);\n    \
    \    visit(levels_, [&]<unsigned L>() { add_level<L>(static_cast<unsigned>(i),delta);\
    \ });\n    }\n    U prefix_sum(int r) const noexcept {\n        assert(0<=r &&\
    \ r<=n_);\n        U sum=0;\n        visit(levels_, [&]<unsigned L>() { sum+=get_level<L>(static_cast<unsigned>(r));\
    \ });\n        return sum;\n    }\n    U sum(int l, int r) const noexcept {\n\
    \        assert(0<=l && l<=r && r<=n_);\n        // Ancestor prefix terms above\
    \ the highest differing digit cancel.\n        unsigned diff = static_cast<unsigned>(l\
    \ ^ r);\n        if (diff < B) {\n            const U* v = data_[static_cast<unsigned>(l)/B].value;\n\
    \            return v[static_cast<unsigned>(r)%B] - v[static_cast<unsigned>(l)%B];\n\
    \        }\n        const int levels = (std::bit_width(diff) + LOG - 1) / LOG;\n\
    \        U left=0,right=0;\n        visit(levels, [&]<unsigned L>() {\n      \
    \      left+=get_level<L>(static_cast<unsigned>(l));\n            right+=get_level<L>(static_cast<unsigned>(r));\n\
    \        });\n        return right-left;\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/WidePrefixSum.hpp
  requiredBy:
  - benchmarks/wide_prefix_sum.cpp
  - tests/wide_prefix_sum.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-point-add-range-sum-wide.test.cpp
documentation_of: fast/data-structure/WidePrefixSum.hpp
layout: document
title: "\u7B26\u53F7\u306A\u3057\u6574\u6570\u5217\u306E\u70B9\u52A0\u7B97\u30FB\u533A\
  \u9593\u548C\uFF08\u9AD8\u5206\u5C90\u6728\uFF09"
---

長さ $N$ の整数列と点加算・半開区間の照会列に対し、
各照会 $[l,r)$ の和 $\sum_{i=l}^{r-1}a_i$ を $2^w$ で割った余りを求めます。
$w=32,64$ のどちらかを選びます。総和が型の範囲内なら通常の整数和と一致します。

## API

`#include "fast/data-structure/WidePrefixSum.hpp"`。名前空間は `eez::fast` です。

| 呼び出し | 結果 |
| --- | --- |
| `WidePrefixSum<U> ds(n)` | 要素数 $n$ の零列を作る。 |
| `WidePrefixSum<U> ds(a)` | `vector<U>` の値から作る。 |
| `ds.add(i, d)` | $a_i$ に $d$ を加える。代入ではない。 |
| `ds.prefix_sum(r)` | $[0,r)$ の和を返す。 |
| `ds.sum(l, r)` | $[l,r)$ の和を返す。空区間は $0$。 |
| `ds.size()`, `ds.storage_bytes()` | 要素数、確保したブロックのバイト数を返す。後者はオブジェクトと静的なSIMDマスクを除く。 |

- `U` は `std::uint32_t` または `std::uint64_t`（省略時は64ビット）。
- 添字は 0 始まり。$0\le i<N$、$0\le l\le r\le N$ が呼び出し側の条件です。
  $N=0$ も有効です。長さは `int` で表せる非負整数とし、利用可能メモリにも従います。負の長さ、または `INT_MAX` を超える長さのベクタには `length_error`。添字の前提違反はリリースビルドで検査されません。
- 通常の C++20 で利用でき、AVX2 無効時はスカラー実装になります。
  `-mavx2` でビルドしたバイナリの実行には AVX2 が必要です。実行時の命令セット切替はしません。
  複数の翻訳単位からこのヘッダーを使うときは、すべて同じ AVX2 設定でコンパイルしてください。
- 任意のモノイド、区間最小値、境界探索を扱う汎用セグメント木ではありません。

```cpp
#include "fast/data-structure/WidePrefixSum.hpp"
#include <cassert>
#include <cstdint>
#include <vector>
int main() {
    eez::fast::WidePrefixSum<std::uint64_t> a(std::vector<std::uint64_t>{2, 7, 1});
    a.add(1, 4);
    assert(a.sum(1, 3) == 12);  // 11 + 1
    assert(a.prefix_sum(0) == 0);
}
```

## 計算量

1 ブロックは64バイトで、分岐数 $B=64/\mathrm{sizeof}(U)$ です。
各ノードは、その子に入る直前までの総和を $B$ 個持ちます。

| 操作 | 時間 | 内容 |
| --- | --- | --- |
| 構築 | $O(N)$ | 子ブロックの総和を上へ渡し、各ブロックを排他的累積和に変換。 |
| 点加算 | $O(\log_B N)$ | 各段で、更新した子より後のスロットにだけ加算。AVX2 なら1段につき32バイトのベクトル2本を処理。 |
| 累積和・区間和 | $O(\log_B N)$ | 各段のスロットを読んで加算。区間両端の共通の上位桁は差で消えるため読まない。 |
| 両端点が同一ブロックの区間和 | $O(1)$ | 末端の累積和スロット2個の差。右端が次のブロックの先頭なら、この条件には当てはまらない。 |

空間は $O(N)$。$r=N$ も同じ方法で読めるよう、末端に番兵スロットを用意しています。
$B$ は固定で、$N\le 1$ のコストは定数です。スカラーの更新は各段で最大 $B-1$ 個のワードを書き換えます。

## 実測と選び方

AMD EPYC 9V74、GCC 14.2、単一コア固定、双方とも `-O3 -DNDEBUG -march=native`。
比較対象は [AtCoder Library の fenwick_tree](https://github.com/atcoder/ac-library/blob/864245a00b00dd008d1abfdc239618fdb7d139da/atcoder/fenwicktree.hpp)。
各条件で同じ25万操作を処理し、構築・乱数生成を除いてウォームアップ後5回の中央値を取ります。
速度比は「ACLの時間÷本実装の時間」。すべてのチェックサムを照合しています。

| 型・要素数 | 操作列 | 本実装 ns/操作 | ACL ns/操作 | 速度比 |
| --- | --- | ---: | ---: | ---: |
| 32 bit・20万 | 一様、更新50% | 12.94 | 19.50 | 1.51 |
| 32 bit・100万 | 一様、更新90% | 10.19 | 35.72 | 3.51 |
| 32 bit・100万 | 一様、更新100% | 9.45 | 40.85 | 4.32 |
| 64 bit・100万 | 長さ16以下、照会のみ | 12.79 | 40.22 | 3.15 |
| 64 bit・100万 | 一様、照会のみ | 43.42 | 44.97 | 1.04 |
| 64 bit・100万 | 連続256点に集中、更新90% | 19.37 | 16.27 | 0.84 |

最後の条件では ACL の方が速く、照会のみで更新がない場合は静的な累積和表のほうがシンプルです。
100万要素のブロック領域は32ビットで 4,266,880 B、64ビットで 9,143,168 B
（ACLの要素領域は 4,000,000 B、8,000,000 B）。速度と引き換えに少し多くメモリを使います。
プロセッサ・キャッシュ・入力分布に依存する値で、倍率の保証はありません。

[比較手順とコード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/wide_prefix_sum.cpp)・
[120条件の測定値](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/results/wide_prefix_sum_epyc.csv)。
実装はこのライブラリ用に新規に記述しました。高分岐の累積和木に関する背景：[Pibiri & Venturini, Practical Trade-Offs for the Prefix-Sum Problem](https://arxiv.org/abs/2006.14552)。

## 検証

[Point Add Range Sum](https://judge.yosupo.jp/problem/point_add_range_sum) の制約では64ビットで総和が収まります。
公式生成入力21件をローカルで処理し、入力・出力の公開 SHA-256 と、参照解の出力に一致しました。
32/64ビットの桁あふれ、空・端点、2冪付近・同一ブロックの区間は別の素朴な広幅累積和でも照合しています。
