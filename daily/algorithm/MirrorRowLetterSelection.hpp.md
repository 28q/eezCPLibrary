---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_39.cpp
    title: tests/sequence_grid2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_39_samples.cpp
    title: tests/sequence_grid2_39_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MirrorRowLetterSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MirrorRowLetterSelection.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MirrorRowLetterSelection.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MirrorRowLetterSelection.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MirrorRowLetterSelection.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct MirrorRowLetterChoice {\n  std::string word;\n\
    \  std::vector<int> columns;\n};\ninline std::optional<MirrorRowLetterChoice>\
    \ mirror_row_letter_selection(const Bits &g) {\n  auto [h, w] = detail::shape(g);\n\
    \  MirrorRowLetterChoice z{std::string(h, ' '), std::vector<int>(h)};\n  for (int\
    \ i = 0; i < (h + 1) / 2; ++i) {\n    int j = h - 1 - i;\n    std::array<int,\
    \ 256> a, b;\n    a.fill(-1);\n    b.fill(-1);\n    for (int c = w - 1; c >= 0;\
    \ --c) {\n      a[static_cast<unsigned char>(g[i][c])] = c;\n      b[static_cast<unsigned\
    \ char>(g[j][c])] = c;\n    }\n    int t = 0;\n    while (t < 256 && (a[t] < 0\
    \ || b[t] < 0)) {\n      ++t;\n    }\n    if (t == 256) {\n      return {};\n\
    \    }\n    z.word[i] = z.word[j] = g[i][a[t]];\n    z.columns[i] = a[t];\n  \
    \  z.columns[j] = b[t];\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MirrorRowLetterSelection.hpp
  requiredBy:
  - tests/sequence_grid2_39.cpp
  - tests/sequence_grid2_39_samples.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MirrorRowLetterSelection.hpp
layout: document
title: "\u5404\u884C\u304B\u3089\u4E00\u6587\u5B57\u305A\u3064\u53D6\u308A\u8F9E\u66F8\
  \u9806\u6700\u5C0F\u306E\u56DE\u6587\u3068\u9078\u629E\u5217\u3092\u8FD4\u3059"
---

文字格子の各行から一つずつ文字を選び、上から順に連結して回文を作る。可能ならバイトの昇順で辞書順最小の回文と各行で選んだ列を求める。

## API

`mirror_row_letter_selection(board)`。空行列の結果は空の回文。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MirrorRowLetterSelection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("bz"); b.emplace_back("az");
    auto z=mirror_row_letter_selection(b); assert(z && z->word=="zz" && z->columns[0]==1);
}
~~~
{% endraw %}

## 正当性

対称位置の二行は同じ文字を選ぶ必要があり、それ以外の行対とは独立。外から共通文字の最小を選べば辞書順最小になる。

## 計算量・制約

時間 $O(H(W+256))$、追加空間 $O(H+256)$。
