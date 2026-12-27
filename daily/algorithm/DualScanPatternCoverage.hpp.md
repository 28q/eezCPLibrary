---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_34.cpp
    title: tests/sequence_grid2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_34_samples.cpp
    title: tests/sequence_grid2_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DualScanPatternCoverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualScanPatternCoverage.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DualScanPatternCoverage.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DualScanPatternCoverage.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualScanPatternCoverage.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct DualScanHits {\n  int count;\n  Bits cells;\n};\ninline DualScanHits\
    \ dual_scan_pattern_coverage(const std::vector<std::string> &a,\n            \
    \                                   const std::string &word) {\n  auto [h, w]\
    \ = detail::shape(a);\n  if (word.empty()) {\n    throw std::invalid_argument(\"\
    empty word\");\n  }\n  int n = h * w;\n  DualScanHits out{0, Bits(h, std::string(w,\
    \ '0'))};\n  if (word.size() > std::size_t(n)) {\n    return out;\n  }\n  int\
    \ m = word.size();\n  std::vector<int> pi(m);\n  for (int i = 1, j = 0; i < m;\
    \ ++i) {\n    while (j && word[i] != word[j]) {\n      j = pi[j - 1];\n    }\n\
    \    if (word[i] == word[j]) {\n      ++j;\n    }\n    pi[i] = j;\n  }\n  for\
    \ (int dir = 0; dir < 2; ++dir) {\n    std::vector<int> diff(n + 1);\n    for\
    \ (int t = 0, j = 0; t < n; ++t) {\n      char ch = dir ? a[t % h][t / h] : a[t\
    \ / w][t % w];\n      while (j && word[j] != ch) {\n        j = pi[j - 1];\n \
    \     }\n      if (word[j] == ch) {\n        ++j;\n      }\n      if (j == m)\
    \ {\n        ++diff[t - m + 1];\n        --diff[t + 1];\n        j = pi[j - 1];\n\
    \      }\n    }\n    for (int t = 0, v = 0; t < n; ++t) {\n      v += diff[t];\n\
    \      int r = dir ? t % h : t / w, c = dir ? t / h : t % w;\n      if (!dir)\
    \ {\n        out.cells[r][c] = v ? '1' : '0';\n      } else {\n        out.cells[r][c]\
    \ = (v && out.cells[r][c] == '1') ? '1' : '0';\n        out.count += out.cells[r][c]\
    \ == '1';\n      }\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DualScanPatternCoverage.hpp
  requiredBy:
  - tests/sequence_grid2_34.cpp
  - tests/sequence_grid2_34_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DualScanPatternCoverage.hpp
layout: document
title: "\u884C\u8D70\u67FB\u30FB\u5217\u8D70\u67FB\u306E\u4E21\u65B9\u3067\u8A9E\u306E\
  \u51FA\u73FE\u306B\u542B\u307E\u308C\u308B\u30BB\u30EB\u3092\u6C42\u3081\u308B"
---

文字盤を行優先または列優先につないだ各列から指定語を探す。行末・列末をまたぐ出現も認め、両走査のどこかの出現に含まれるセルを求める。

## API

`dual_scan_pattern_coverage(board,word)`。語は空でないバイト文字列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DualScanPatternCoverage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=dual_scan_pattern_coverage({"ab","ba"},"ab"); assert(p.count==1);
}
~~~
{% endraw %}

## 正当性

行優先・列優先それぞれをKMPで走査し、各一致区間の始点終点を差分更新する。累積後、二通りの添字を同じ盤上座標に戻して交差を取るため、重複する出現も正確に扱える。

## 計算量・制約

時間・空間ともに $O(HW+L)$（語長 $L$）。
