---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_halving_multiset_transform.cpp
    title: tests/daily_halving_multiset_transform.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HalvingMultisetTransform.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalvingMultisetTransform.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/HalvingMultisetTransform.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalvingMultisetTransform.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HalvingMultisetTransform.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct HalvingMultisetMatch {\n    std::size_t target_index;\n\
    \    unsigned halvings; // 0..64; repeat x /= 2, do not shift a uint64_t by 64.\n\
    };\nstruct HalvingMultisetPlan {\n    std::uint64_t operations;\n    std::vector<HalvingMultisetMatch>\
    \ by_source;\n};\n\nnamespace halving_multiset_detail {\nusing U = std::uint64_t;\n\
    using Entry = std::tuple<U, unsigned, std::size_t>;\n// The descendants of x are\
    \ the words with binary prefix x. Left alignment\n// followed by length orders\
    \ a prefix before its zero-padded extensions.\ninline Entry key(U x, std::size_t\
    \ i) {\n    unsigned d = static_cast<unsigned>(std::bit_width(x));\n    return\
    \ {d ? x << (64 - d) : U{0}, d, i};\n}\ntemplate<class Emit>\ninline bool match(std::span<const\
    \ U> p, std::span<const U> q, Emit emit) {\n    if (p.size() != q.size()) return\
    \ false;\n    std::set<Entry> available;\n    for (std::size_t i=0; i<p.size();\
    \ ++i) available.insert(key(p[i], i));\n    std::vector<std::size_t> order(q.size());\n\
    \    std::iota(order.begin(), order.end(), std::size_t{0});\n    // Every proper\
    \ descendant is larger than its ancestor.\n    std::sort(order.begin(), order.end(),\
    \ [&](auto i, auto j) { return q[i] > q[j]; });\n    for (auto j : order) {\n\
    \        const U to = q[j];\n        auto it = available.lower_bound(key(to,0));\n\
    \        if (it == available.end()) return false;\n        auto [left, d, i] =\
    \ *it;\n        (void)left;\n        const auto h = static_cast<unsigned>(std::bit_width(to));\n\
    \        if (d < h || (h != 0 && (p[i] >> (d-h)) != to)) return false;\n     \
    \   emit(i,j,d-h);\n        available.erase(it);\n    }\n    return true;\n}\n\
    struct Count {\n    U value = 0;\n    bool overflow = false;\n    void add(unsigned\
    \ d) {\n        if (d > std::numeric_limits<U>::max()-value) overflow = true;\n\
    \        else value += d;\n    }\n    U exact() const {\n        if (overflow)\
    \ throw std::overflow_error(\"halving operation count exceeds uint64_t\");\n \
    \       return value;\n    }\n};\n} // namespace halving_multiset_detail\n\ninline\
    \ bool halving_multiset_can_transform(std::span<const std::uint64_t> p,\n    \
    \                                      std::span<const std::uint64_t> q) {\n \
    \   return halving_multiset_detail::match(p,q,[](auto,auto,auto){});\n}\ninline\
    \ std::optional<std::uint64_t> halving_multiset_min_operations(\n        std::span<const\
    \ std::uint64_t> p, std::span<const std::uint64_t> q) {\n    halving_multiset_detail::Count\
    \ count;\n    if (!halving_multiset_detail::match(p,q,[&](auto,auto,unsigned d){count.add(d);}))\
    \ return std::nullopt;\n    return count.exact();\n}\ninline std::optional<HalvingMultisetPlan>\
    \ halving_multiset_plan(\n        std::span<const std::uint64_t> p, std::span<const\
    \ std::uint64_t> q) {\n    if (p.size() != q.size()) return std::nullopt;\n  \
    \  HalvingMultisetPlan w{0,std::vector<HalvingMultisetMatch>(p.size())};\n   \
    \ halving_multiset_detail::Count count;\n    if (!halving_multiset_detail::match(p,q,[&](std::size_t\
    \ i,std::size_t j,unsigned d) {\n        w.by_source[i]={j,d}; count.add(d);\n\
    \    })) return std::nullopt;\n    w.operations = count.exact();\n    return w;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HalvingMultisetTransform.hpp
  requiredBy:
  - tests/daily_halving_multiset_transform.cpp
  timestamp: '2026-12-24 01:17:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HalvingMultisetTransform.hpp
layout: document
title: "\u8981\u7D20\u3092\u5207\u308A\u6368\u3066\u534A\u6E1B\u3057\u3066 2 \u3064\
  \u306E\u591A\u91CD\u96C6\u5408\u3092\u4E00\u81F4\u3055\u305B\u308B"
---

## 問題

非負整数列 $P,Q$ が与えられる。$P$ の要素を 1 個選び、その値 $x$ を $\lfloor x/2\rfloor$ に置き換える。並べ替えは無料とする。$P$ を多重集合として $Q$ に一致させられるかを判定し、可能なら最小操作数と各要素の行き先を求める。$Q$ の値は変更しない。

例えば $P=(8,7,0), Q=(0,3,2)$ は 3 手。$8\to4\to2$ に 2 手、$7\to3$ に 1 手で、元の 0 はそのまま残す。$P=(4,5),Q=(2,3)$ は不可。どちらも 2 にはできるが、3 にはできない。

## API

- `halving_multiset_can_transform(P,Q)`：到達できるときだけ `true`。
- `halving_multiset_min_operations(P,Q)`：到達可能なら最小操作数、そうでなければ `nullopt`。
- `halving_multiset_plan(P,Q)`：最小操作数 `operations` と、入力順の対応 `by_source` を返す。`by_source[i] = {j,d}` は $P_i$ を $d$ 回半減して $Q_j$ にすることを表す。$j$ は 0 始まりで重複しない。同値の要素の対応は一意とは限らない。

引数は `span<const uint64_t>`。長さ不一致は不可。空列同士は 0 手。総操作数が `uint64_t` に収まらない場合は、操作数を返す 2 関数だけが `overflow_error` を投げる。1 要素の半減回数は最大 64。C++ の 64 ビット整数に対する 64 ビットシフトは未定義なので、復元では次のように繰り返し 2 で割ればよい。

~~~cpp
#include "daily/algorithm/HalvingMultisetTransform.hpp"
#include <cassert>
#include <cstdint>
#include <vector>
int main() {
    const std::vector<std::uint64_t> p{8,7,0}, q{0,3,2};
    auto w = eez::daily::halving_multiset_plan(p,q);
    assert(w && w->operations == 3);
    for (std::size_t i=0; i<p.size(); ++i) {
        auto [j,d] = w->by_source[i];
        auto v = p[i];
        while (d != 0) { v /= 2; --d; }
        assert(v == q[j]);
    }
}
~~~

## 必要十分条件と計算量

0 を根、正整数 $v$ の親を $\lfloor v/2\rfloor$ とする木を考える。$P_i$ は自分自身を含む祖先にだけ移れる。従って長さが等しく、各部分木の中で **入力の要素数が目標の要素数以上** であることが必要である。これは十分でもある。目標を値の降順（子孫から祖先）に処理すると、目標 $v$ の部分木では、それまでにその部分木内の目標の数だけ入力が使われている。まだ必要な入力が少なくとも 1 個残るので、その中の任意の 1 個を使える。

正整数を先頭の 1 を含む二進列とみなすと、部分木は同じ接頭辞を持つ列の連続区間になる。二進列を 64 桁に左詰めした値、桁数、元の位置の順に未使用入力を平衡木に保持し、目標の部分木の先頭を 1 回の二分探索で探す。0 はすべての要素を含む根として扱う。

$h(x)$ を二進表記の桁数（$h(0)=0$）とする。正の値を 1 回半減するたびに $h$ はちょうど 1 減る。従って可能な対応ならどれを選んでも、不要な $0\to0$ を除いた手数は $\sum_i h(P_i)-\sum_j h(Q_j)$ に等しく、最小である。長さ $N$ に対して時間 $O(N\log N)$、追加領域 $O(N)$。
