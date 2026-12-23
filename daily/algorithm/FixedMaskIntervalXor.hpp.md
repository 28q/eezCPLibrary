---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_fixed_mask_interval_xor.cpp
    title: tests/daily_fixed_mask_interval_xor.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedMaskIntervalXor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedMaskIntervalXor.hpp
  bundledCode: "#line 2 \"daily/algorithm/FixedMaskIntervalXor.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedMaskIntervalXor.hpp.html\n\
    #include <concepts>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <ranges>\n#include <type_traits>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass FixedXorIntervals {\npublic:\n    enum class\
    \ Shape { all, prefix, suffix, fixed_length };\n    static constexpr FixedXorIntervals\
    \ all() { return {Shape::all, 0}; }\n    static constexpr FixedXorIntervals prefix()\
    \ { return {Shape::prefix, 0}; }\n    static constexpr FixedXorIntervals suffix()\
    \ { return {Shape::suffix, 0}; }\n    static constexpr FixedXorIntervals fixed_length(std::size_t\
    \ k) { return {Shape::fixed_length, k}; }\n    constexpr Shape shape() const {\
    \ return shape_; }\n    constexpr std::size_t length() const { return length_;\
    \ }\nprivate:\n    constexpr FixedXorIntervals(Shape s, std::size_t k) : shape_(s),\
    \ length_(k) {}\n    Shape shape_;\n    std::size_t length_;\n};\n\nstruct FixedMaskXorInterval\
    \ {\n    std::size_t left, right;  // [left, right)\n};\n\nnamespace fixed_mask_interval_xor_detail\
    \ {\ntemplate<class P, class Q, class Emit>\nbool scan(const P& p, const Q& q,\
    \ std::uint64_t mask, FixedXorIntervals allowed, Emit emit) {\n    using A = std::ranges::range_value_t<P>;\n\
    \    using B = std::ranges::range_value_t<Q>;\n    static_assert(std::integral<A>\
    \ && std::integral<B> && sizeof(A) <= sizeof(std::uint64_t)\n                \
    \  && sizeof(B) <= sizeof(std::uint64_t));\n    const std::size_t n = p.size();\n\
    \    if (n != q.size()) return false;\n    bool changed = false;\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        const auto d = std::uint64_t(p[i]) ^ std::uint64_t(q[i]);\n\
    \        if (d && d != mask) return false;\n        changed |= d != 0;\n    }\n\
    \    if (!changed) return true;\n\n    const auto bit = [&](std::size_t i) { return\
    \ std::uint64_t(p[i]) != std::uint64_t(q[i]); };\n    using Shape = FixedXorIntervals::Shape;\n\
    \    if (allowed.shape() == Shape::fixed_length) {\n        const auto k = allowed.length();\n\
    \        if (!k || k > n) return false;  // no nonempty interval of this length\n\
    \        for (std::size_t r = 0; r < k; ++r) {\n            bool start = false;\n\
    \            for (std::size_t i = r;;) {\n                // At boundary i, starts\
    \ at i and ends from i-k jointly change coverage.\n                start ^= bit(i)\
    \ != (i && bit(i - 1));\n                if (start) {\n                    if\
    \ (k > n - i) return false;\n                    emit(i, i + k);\n           \
    \     }\n                if (k >= n - i) break;\n                i += k;\n   \
    \         }\n        }\n    } else {\n        bool previous = false;\n       \
    \ std::size_t open = 0;\n        for (std::size_t i = 0; i < n; ++i) {\n     \
    \       const bool b = bit(i);\n            if (b != previous) {\n           \
    \     if (allowed.shape() == Shape::suffix) emit(i, n);\n                else\
    \ if (allowed.shape() == Shape::prefix) {\n                    if (i) emit(0,\
    \ i);\n                } else if (b) open = i;\n                else emit(open,\
    \ i);\n            }\n            previous = b;\n        }\n        if (previous)\
    \ {\n            if (allowed.shape() == Shape::prefix) emit(0, n);\n         \
    \   if (allowed.shape() == Shape::all) emit(open, n);\n        }\n    }\n    return\
    \ true;\n}\n}  // namespace fixed_mask_interval_xor_detail\n\n// Each move XORs\
    \ exactly the same literal mask into all entries of one allowed\n// nonempty interval.\
    \ Different masks or index-dependent values are not supported.\ntemplate<class\
    \ P, class Q>\nstd::optional<std::size_t> fixed_mask_interval_xor_count(\n   \
    \     const P& p, const Q& q, std::uint64_t mask, FixedXorIntervals allowed =\
    \ FixedXorIntervals::all()) {\n    std::size_t count = 0;\n    if (!fixed_mask_interval_xor_detail::scan(p,\
    \ q, mask, allowed,\n            [&](std::size_t, std::size_t) { ++count; }))\
    \ return std::nullopt;\n    return count;\n}\n\n// Shortest witness. Its intervals\
    \ commute and are not necessarily in starting-index order.\ntemplate<class P,\
    \ class Q>\nstd::optional<std::vector<FixedMaskXorInterval>> fixed_mask_interval_xor_plan(\n\
    \        const P& p, const Q& q, std::uint64_t mask, FixedXorIntervals allowed\
    \ = FixedXorIntervals::all()) {\n    std::vector<FixedMaskXorInterval> ranges;\n\
    \    if (!fixed_mask_interval_xor_detail::scan(p, q, mask, allowed,\n        \
    \    [&](std::size_t l, std::size_t r) { ranges.push_back({l, r}); })) return\
    \ std::nullopt;\n    return ranges;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedMaskIntervalXor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedMaskIntervalXor.hpp.html\n\
    #include <concepts>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <ranges>\n#include <type_traits>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass FixedXorIntervals {\npublic:\n    enum class\
    \ Shape { all, prefix, suffix, fixed_length };\n    static constexpr FixedXorIntervals\
    \ all() { return {Shape::all, 0}; }\n    static constexpr FixedXorIntervals prefix()\
    \ { return {Shape::prefix, 0}; }\n    static constexpr FixedXorIntervals suffix()\
    \ { return {Shape::suffix, 0}; }\n    static constexpr FixedXorIntervals fixed_length(std::size_t\
    \ k) { return {Shape::fixed_length, k}; }\n    constexpr Shape shape() const {\
    \ return shape_; }\n    constexpr std::size_t length() const { return length_;\
    \ }\nprivate:\n    constexpr FixedXorIntervals(Shape s, std::size_t k) : shape_(s),\
    \ length_(k) {}\n    Shape shape_;\n    std::size_t length_;\n};\n\nstruct FixedMaskXorInterval\
    \ {\n    std::size_t left, right;  // [left, right)\n};\n\nnamespace fixed_mask_interval_xor_detail\
    \ {\ntemplate<class P, class Q, class Emit>\nbool scan(const P& p, const Q& q,\
    \ std::uint64_t mask, FixedXorIntervals allowed, Emit emit) {\n    using A = std::ranges::range_value_t<P>;\n\
    \    using B = std::ranges::range_value_t<Q>;\n    static_assert(std::integral<A>\
    \ && std::integral<B> && sizeof(A) <= sizeof(std::uint64_t)\n                \
    \  && sizeof(B) <= sizeof(std::uint64_t));\n    const std::size_t n = p.size();\n\
    \    if (n != q.size()) return false;\n    bool changed = false;\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        const auto d = std::uint64_t(p[i]) ^ std::uint64_t(q[i]);\n\
    \        if (d && d != mask) return false;\n        changed |= d != 0;\n    }\n\
    \    if (!changed) return true;\n\n    const auto bit = [&](std::size_t i) { return\
    \ std::uint64_t(p[i]) != std::uint64_t(q[i]); };\n    using Shape = FixedXorIntervals::Shape;\n\
    \    if (allowed.shape() == Shape::fixed_length) {\n        const auto k = allowed.length();\n\
    \        if (!k || k > n) return false;  // no nonempty interval of this length\n\
    \        for (std::size_t r = 0; r < k; ++r) {\n            bool start = false;\n\
    \            for (std::size_t i = r;;) {\n                // At boundary i, starts\
    \ at i and ends from i-k jointly change coverage.\n                start ^= bit(i)\
    \ != (i && bit(i - 1));\n                if (start) {\n                    if\
    \ (k > n - i) return false;\n                    emit(i, i + k);\n           \
    \     }\n                if (k >= n - i) break;\n                i += k;\n   \
    \         }\n        }\n    } else {\n        bool previous = false;\n       \
    \ std::size_t open = 0;\n        for (std::size_t i = 0; i < n; ++i) {\n     \
    \       const bool b = bit(i);\n            if (b != previous) {\n           \
    \     if (allowed.shape() == Shape::suffix) emit(i, n);\n                else\
    \ if (allowed.shape() == Shape::prefix) {\n                    if (i) emit(0,\
    \ i);\n                } else if (b) open = i;\n                else emit(open,\
    \ i);\n            }\n            previous = b;\n        }\n        if (previous)\
    \ {\n            if (allowed.shape() == Shape::prefix) emit(0, n);\n         \
    \   if (allowed.shape() == Shape::all) emit(open, n);\n        }\n    }\n    return\
    \ true;\n}\n}  // namespace fixed_mask_interval_xor_detail\n\n// Each move XORs\
    \ exactly the same literal mask into all entries of one allowed\n// nonempty interval.\
    \ Different masks or index-dependent values are not supported.\ntemplate<class\
    \ P, class Q>\nstd::optional<std::size_t> fixed_mask_interval_xor_count(\n   \
    \     const P& p, const Q& q, std::uint64_t mask, FixedXorIntervals allowed =\
    \ FixedXorIntervals::all()) {\n    std::size_t count = 0;\n    if (!fixed_mask_interval_xor_detail::scan(p,\
    \ q, mask, allowed,\n            [&](std::size_t, std::size_t) { ++count; }))\
    \ return std::nullopt;\n    return count;\n}\n\n// Shortest witness. Its intervals\
    \ commute and are not necessarily in starting-index order.\ntemplate<class P,\
    \ class Q>\nstd::optional<std::vector<FixedMaskXorInterval>> fixed_mask_interval_xor_plan(\n\
    \        const P& p, const Q& q, std::uint64_t mask, FixedXorIntervals allowed\
    \ = FixedXorIntervals::all()) {\n    std::vector<FixedMaskXorInterval> ranges;\n\
    \    if (!fixed_mask_interval_xor_detail::scan(p, q, mask, allowed,\n        \
    \    [&](std::size_t l, std::size_t r) { ranges.push_back({l, r}); })) return\
    \ std::nullopt;\n    return ranges;\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedMaskIntervalXor.hpp
  requiredBy:
  - tests/daily_fixed_mask_interval_xor.cpp
  timestamp: '2026-12-24 00:38:58+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedMaskIntervalXor.hpp
layout: document
title: "\u540C\u3058\u30DE\u30B9\u30AF\u306E\u533A\u9593 XOR \u3067\u76EE\u6A19\u5217\
  \u306B\u5408\u308F\u305B\u308B"
---

整数列 $P,Q$ と固定値 $M$ が与えられる。一回の操作で、選んだ非空区間のすべての要素を $P_i \gets P_i \mathbin{\mathrm{xor}} M$ に置き換える。$Q$ に一致させる最小操作回数と、その回数を達成する区間列を求める。

区間の選び方は次の四通り。例えば $0000$ から $0110$ へは、$M=1$ なら長さ $2$ の区間を一回反転すればよい。長さ $3$ に限定すると到達できない。

| `FixedXorIntervals` の指定 | 一回で選べる区間 |
|---|---|
| `all()`（既定） | 任意の $[l,r)$ |
| `prefix()` | 先頭からの $[0,r)$ |
| `suffix()` | 末尾までの $[l,N)$ |
| `fixed_length(k)` | 長さがちょうど $k$ の $[l,l+k)$ |

## API

名前空間は `eez::daily`。入力は `begin()/end()`・`size()`・添字アクセスを持つ 64 ビット以下の整数の範囲（`vector<int>`、`array`、`vector<bool>` など）。各値は `uint64_t` に変換してビットを比較する。例えば符号付きの $-1$ は上位ビットもすべて $1$。32 ビットのビット列として扱う場合は、先に `uint32_t` に変換する。

- `fixed_mask_interval_xor_count(p,q,mask,allowed)`：最小回数（`optional<size_t>`）。$O(N)$ 時間、$O(1)$ 追加空間。
- `fixed_mask_interval_xor_plan(p,q,mask,allowed)`：最適な区間 `{left,right}` を格納したベクトル。$O(N)$ 時間、出力に $O(K)$ 空間（$K$ は返す区間数）、それ以外は $O(1)$。区間順は保証しないが、どの順でも最終結果は同じ。
- 長さが異なるか、指定した区間だけでは一致しない場合は `std::nullopt`。等しい列は空列を含めて $0$ 回。$M=0$、または固定長が $k=0$ か $k>N$ の場合は等しい列だけが到達可能。

~~~cpp
#include "daily/algorithm/FixedMaskIntervalXor.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0,0}, q{0,1,1,0};
    auto plan = fixed_mask_interval_xor_plan(p, q, 1, FixedXorIntervals::fixed_length(2));
    assert(plan && plan->size() == 1);
    assert(plan->front().left == 1 && plan->front().right == 3);
    assert(!fixed_mask_interval_xor_count(p, q, 1, FixedXorIntervals::fixed_length(3)));
    assert(fixed_mask_interval_xor_count(p, q, 1, FixedXorIntervals::prefix()) == 2);
}
~~~

## 判定と最小性

各位置は元の値と、それに $M$ を XOR した値の二つしか取れない。このどちらでもない目標は到達不能。以下は $M\ne 0$ とし、反転が必要な位置を $b_i=1$、それ以外を $0$ と書く。

- **任意区間：** $1$ の連続部分ごとに一回反転する。外側に $0$ を置くと一操作で変わる境界は二つだけなので、これが最小。
- **prefix / suffix：** prefix では $b_{i-1}\ne b_i$ の境界 $i>0$ ごとに $[0,i)$ が必要（$b_N=0$）。suffix では同じ境界 $i<N$ ごとに $[i,N)$ が必要（$b_{-1}=0$）。他の prefix / suffix はその境界の左右を同時に反転するか、どちらにも触れない。
- **固定長：** $x_i$ を先頭 $i$ の区間の使用回数の偶奇とする。$b_{-1}=0$、負の添字の $x$ を $0$ とおくと、境界 $i$ で開始・終了する二種類の区間から
  $$
  x_i=b_i\mathbin{\mathrm{xor}}b_{i-1}\mathbin{\mathrm{xor}}x_{i-k}
  $$
  が強制される。$i+k>N$ となる位置で $x_i=1$ を要求されたら到達不能。そうでなければ $x_i=1$ の各区間を一回使うのが最短。同じ区間を二回使っても打ち消し合う。添字を $k$ で割った余りごとに走査すると $x_{i-k}$ を一つだけ覚えればよい。

## 検証

長さ $0$〜$9$ の全二値差分・四種類の区間を、実際の操作を辺にした幅優先探索と照合し、最短操作列も再生する。固定マスク外の差分、符号ビット、長さ $20$ 万の固定長問題も検査する。
