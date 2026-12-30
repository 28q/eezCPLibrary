---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_23.cpp
    title: tests/sequence_grid2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_23_samples.cpp
    title: tests/sequence_grid2_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CornerMotifFlagCompletions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerMotifFlagCompletions.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CornerMotifFlagCompletions.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CornerMotifFlagCompletions.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerMotifFlagCompletions.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_map>\n\
    namespace eez::daily::board {\ninline std::uint32_t corner_motif_flag_completions(Bits\
    \ a, std::uint32_t mod) {\n  auto [h, w] = detail::shape(a);\n  if (!mod) {\n\
    \    throw std::invalid_argument(\"mod\");\n  }\n  if (w > h) {\n    Bits b(w,\
    \ std::string(h, '?'));\n    for (int r = 0; r < h; ++r) {\n      for (int c =\
    \ 0; c < w; ++c) {\n        b[c][r] = a[r][c] == 'O' ? 'I' : a[r][c] == 'I' ?\
    \ 'O' : a[r][c];\n      }\n    }\n    a.swap(b);\n    std::swap(h, w);\n  }\n\
    \  if (w > 20) {\n    throw std::length_error(\"short side\");\n  }\n  using U\
    \ = std::uint32_t;\n  using L = std::uint64_t;\n  L all = 1 % mod;\n  std::unordered_map<U,\
    \ U> dp{{0, static_cast<U>(all)}}, next;\n  for (int r = 0; r < h; ++r) {\n  \
    \  for (int c = 0; c < w; ++c) {\n      char input = a[r][c];\n      if (input\
    \ == '?') {\n        all = all * 3 % mod;\n      } else if (input != 'J' && input\
    \ != 'O' && input != 'I') {\n        throw std::invalid_argument(\"flag\");\n\
    \      }\n      next.clear();\n      for (auto [state, ways] : dp) {\n       \
    \ U mask = state >> 1;\n        bool last = state & 1;\n        for (char x :\
    \ {'J', 'O', 'I'}) {\n          if (input != '?' && input != x) {\n          \
    \  continue;\n          }\n          if (x == 'I' && (mask >> c & 1)) {\n    \
    \        continue;\n          }\n          U m = mask & ~(1u << c);\n        \
    \  if (c && last && x == 'O') {\n            m |= 1u << (c - 1);\n          }\n\
    \          U key = (m << 1) | (c + 1 < w && x == 'J');\n          U &z = next[key];\n\
    \          z = (L(z) + ways) % mod;\n        }\n      }\n      dp.swap(next);\n\
    \    }\n  }\n  L no = 0;\n  for (auto [s, v] : dp) {\n    (void)s;\n    no = (no\
    \ + v) % mod;\n  }\n  return (all + mod - no) % mod;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CornerMotifFlagCompletions.hpp
  requiredBy:
  - tests/sequence_grid2_23.cpp
  - tests/sequence_grid2_23_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CornerMotifFlagCompletions.hpp
layout: document
title: "\u4E09\u6587\u5B57\u306E\u6307\u5B9A L \u5B57\u30D1\u30BF\u30FC\u30F3\u3092\
  \u5C11\u306A\u304F\u3068\u3082\u4E00\u3064\u542B\u3080\u88DC\u5B8C\u6570"
---

J・O・I と空欄でできた旗を三文字で埋める。J の右が O、同じ J の下が I となる位置を一つ以上持つ補完数を求める。

## API

`corner_motif_flag_completions(board,mod)`。? は未指定。短辺20以下。法は合成数でもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerMotifFlagCompletions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(corner_motif_flag_completions({"JO","I?"},100000)==3);
}
~~~
{% endraw %}

## 正当性

全補完数から、模様を一度も完成させない補完数を引く。行ごとに JO の開始列を保存し、その真下で I を置く遷移を禁止する。同時に直前の文字が J かを記録して新しい JO を確定する。転置時に O と I を入れ替えれば同じ模様になる。

## 計算量・制約

$W$ を短辺として、一般の上界は期待時間 $O(HW2^W)$、空間 $O(2^W+HW)$。実際のJO開始位置は隣接せず、到達したマスクだけを保持する。
