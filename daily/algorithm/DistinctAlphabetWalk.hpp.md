---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_18.cpp
    title: tests/sequence_grid2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_18_samples.cpp
    title: tests/sequence_grid2_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctAlphabetWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctAlphabetWalk.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistinctAlphabetWalk.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctAlphabetWalk.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctAlphabetWalk.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_set>\n\
    namespace eez::daily::board {\ninline int distinct_alphabet_walk(const Bits &a,\
    \ Cell s) {\n  auto [h, w] = detail::shape(a);\n  if (s.r < 0 || s.r >= h || s.c\
    \ < 0 || s.c >= w) {\n    throw std::invalid_argument(\"start\");\n  }\n  std::vector<std::uint32_t>\
    \ bit(h * w);\n  for (int i = 0; i < h * w; ++i) {\n    char x = a[i / w][i %\
    \ w];\n    if (x < 'A' || x > 'Z') {\n      throw std::invalid_argument(\"uppercase\"\
    );\n    }\n    bit[i] = 1u << (x - 'A');\n  }\n  std::unordered_set<std::uint64_t>\
    \ seen;\n  int best = 0;\n  auto dfs = [&](auto &&self, int i, std::uint32_t b)\
    \ -> void {\n    if (!seen.insert((std::uint64_t(i) << 26) | b).second) {\n  \
    \    return;\n    }\n    best = std::max(best, std::popcount(b));\n    for (int\
    \ k = 0; k < 4; ++k) {\n      int r = i / w + detail::dr[k], c = i % w + detail::dc[k];\n\
    \      if (r >= 0 && r < h && c >= 0 && c < w && !(b & bit[r * w + c])) {\n  \
    \      self(self, r * w + c, b | bit[r * w + c]);\n      }\n    }\n  };\n  int\
    \ i = s.r * w + s.c;\n  dfs(dfs, i, bit[i]);\n  return best;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctAlphabetWalk.hpp
  requiredBy:
  - tests/sequence_grid2_18_samples.cpp
  - tests/sequence_grid2_18.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctAlphabetWalk.hpp
layout: document
title: "\u4E00\u5EA6\u8AAD\u3093\u3060\u82F1\u5B57\u3092\u518D\u3073\u8AAD\u307E\u305A\
  \u306B\u6B69\u3051\u308B\u6700\u5927\u9577"
---

英大文字からなる盤面と開始セルに対し、上下左右に1歩ずつ歩き、通過した各文字を高々1回だけ読む。開始セルを含む最大の長さを求める。

## API

`distinct_alphabet_walk(board,start)`。英大文字26種類。進行方向の制限はない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctAlphabetWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(distinct_alphabet_walk({"ABC","BAA"},{0,0})==3);
}
~~~
{% endraw %}

## 正当性

使用文字集合をビット集合にしてその場で未使用の隣文字だけを試す。文字が増えるため循環せず、集合と位置が同じ状態からは同じ最善長が得られる。

## 計算量・制約

$S=HW$、実際に訪れた異なる状態数を $V$ として平均時間・空間 $O(S+V)$。最悪では指数的。深さは26以下。
