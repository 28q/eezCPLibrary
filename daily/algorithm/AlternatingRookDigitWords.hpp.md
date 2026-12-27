---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_26.cpp
    title: tests/sequence_grid2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_26_samples.cpp
    title: tests/sequence_grid2_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingRookDigitWords.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingRookDigitWords.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingRookDigitWords.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingRookDigitWords.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingRookDigitWords.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::uint32_t alternating_rook_digit_words(const\
    \ Bits &a, int rounds, std::uint32_t mod) {\n  auto [h, w] = detail::shape(a);\n\
    \  if (!h || !w || h > 12 || w > 12 || rounds < 0 || !mod) {\n    throw std::invalid_argument(\"\
    board bounds\");\n  }\n  using T = std::array<int, 10>;\n  std::vector<T> row(1\
    \ << h), col(1 << w);\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c\
    \ < w; ++c) {\n      int x = a[r][c] - '0';\n      if (x < 0 || x > 9) {\n   \
    \     throw std::invalid_argument(\"digit\");\n      }\n      row[1 << r][x] |=\
    \ 1 << c;\n      col[1 << c][x] |= 1 << r;\n    }\n  }\n  for (auto *p : {&row,\
    \ &col}) {\n    for (int m = 1; m < int(p->size()); ++m) {\n      if (m & (m -\
    \ 1)) {\n        for (int d = 0; d < 10; ++d) {\n          (*p)[m][d] = (*p)[m\
    \ & -m][d] | (*p)[m & (m - 1)][d];\n        }\n      }\n    }\n  }\n  std::vector<std::uint32_t>\
    \ q(row.size());\n  q.back() = 1 % mod;\n  auto advance = [&](const auto &table,\
    \ int size) {\n    std::vector<std::uint32_t> next(size);\n    for (int m = 1;\
    \ m < int(q.size()); ++m) {\n      if (q[m]) {\n        for (int t : table[m])\
    \ {\n          if (t) {\n            next[t] = (std::uint64_t(next[t]) + q[m])\
    \ % mod;\n          }\n        }\n      }\n    }\n    q.swap(next);\n  };\n  for\
    \ (int k = 0; k < rounds; ++k) {\n    advance(row, col.size());\n    advance(col,\
    \ row.size());\n  }\n  std::uint64_t out = 0;\n  for (auto x : q) {\n    out +=\
    \ x;\n  }\n  return out % mod;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingRookDigitWords.hpp
  requiredBy:
  - tests/sequence_grid2_26_samples.cpp
  - tests/sequence_grid2_26.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingRookDigitWords.hpp
layout: document
title: "\u4EA4\u4E92\u306E\u6A2A\u79FB\u52D5\u30FB\u7E26\u79FB\u52D5\u3067\u8AAD\u3081\
  \u308B\u7570\u306A\u308B\u6570\u5B57\u5217\u3092\u6570\u3048\u308B"
---

任意のマスから始め、同じ行の好きなマスに移動して数字を読み、次に同じ列で同様に読む。これを N 回行って得られる異なる数字列の個数を求める。同じマスに留まってもよい。

## API

`alternating_rook_digit_words(board,rounds,mod)`。各辺12以下、数字0–9、正の法。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingRookDigitWords.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(alternating_rook_digit_words({"11","11"},15,17)==1);
}
~~~
{% endraw %}

## 正当性

語の接頭辞を固定すると、次の横移動の出発可能行集合（縦では列集合）が一意に決まる。読んだ数字ごとに可能な到着列集合または到着行集合の和を取り、空集合に至る語は除く。集合が同じ接頭辞は個数を合算し、同じ語の複数経路は数えない。

## 計算量・制約

$B=\max(H,W)$、前計算時間 $O(HW+B2^B)$、遷移時間 $O(N2^B)$、空間 $O(2^B)$（数字10種類）。
