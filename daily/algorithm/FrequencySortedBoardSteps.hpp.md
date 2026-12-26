---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_04.cpp
    title: tests/sequence_grid2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_04_samples.cpp
    title: tests/sequence_grid2_04_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FrequencySortedBoardSteps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FrequencySortedBoardSteps.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FrequencySortedBoardSteps.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FrequencySortedBoardSteps.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FrequencySortedBoardSteps.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<int> frequency_sorted_board_steps(Matrix a, Cell target,\
    \ std::int32_t value,\n                                                      \
    \ int limit = 100) {\n  auto [h, w] = detail::shape(a);\n  if (!h || !w || h >\
    \ 100 || w > 100 || target.r < 0 || target.c < 0 || limit < 0) {\n    throw std::invalid_argument(\"\
    dimensions\");\n  }\n  for (auto &row : a) {\n    for (auto x : row) {\n     \
    \ if (x < 0) {\n        throw std::invalid_argument(\"negative cell\");\n    \
    \  }\n    }\n  }\n  for (int t = 0;; ++t) {\n    if (target.r < h && target.c\
    \ < w && a[target.r][target.c] == value) {\n      return t;\n    }\n    if (t\
    \ == limit || !h || !w) {\n      return std::nullopt;\n    }\n    bool rows =\
    \ h >= w;\n    int n = rows ? h : w, len = rows ? w : h, width = 0;\n    Matrix\
    \ lists(n);\n    for (int i = 0; i < n; ++i) {\n      std::map<std::int32_t, int>\
    \ histogram;\n      for (int j = 0; j < len; ++j) {\n        auto x = rows ? a[i][j]\
    \ : a[j][i];\n        if (x) {\n          ++histogram[x];\n        }\n      }\n\
    \      std::vector<std::pair<int, std::int32_t>> sorted;\n      for (auto [x,\
    \ f] : histogram) {\n        sorted.push_back({f, x});\n      }\n      std::sort(sorted.begin(),\
    \ sorted.end());\n      for (auto [f, x] : sorted) {\n        if (lists[i].size()\
    \ == 100) {\n          break;\n        }\n        lists[i].push_back(x);\n   \
    \     lists[i].push_back(f);\n      }\n      width = std::max(width, static_cast<int>(lists[i].size()));\n\
    \    }\n    h = rows ? n : width;\n    w = rows ? width : n;\n    Matrix next(h,\
    \ std::vector<std::int32_t>(w));\n    for (int i = 0; i < n; ++i) {\n      for\
    \ (int j = 0; j < static_cast<int>(lists[i].size()); ++j) {\n        (rows ? next[i][j]\
    \ : next[j][i]) = lists[i][j];\n      }\n    }\n    a = std::move(next);\n  }\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FrequencySortedBoardSteps.hpp
  requiredBy:
  - tests/sequence_grid2_04.cpp
  - tests/sequence_grid2_04_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FrequencySortedBoardSteps.hpp
layout: document
title: "\u77ED\u3044\u8EF8\u3092\u5897\u3084\u3059\u983B\u5EA6\u9806\u30DA\u30A2\u6574\
  \u5217\u3067\u6307\u5B9A\u30BB\u30EB\u3092\u4F5C\u308B"
---

正整数と0の初期行列に対し、行数が列数以上なら各行、それ以外なら各列を同時変換する。0以外の値を（値,頻度）ペアにして頻度・値の順に並べるとき、指定セルが目標値になる最初の時刻を求める。

## API

`frequency_sorted_board_steps(a,target,value,limit=100)`。欠けた部分を0埋めし、各軸は100セルで打ち切る。現在の盤の外にある target は値0のセルとはみなさない。全値非負、縦横1〜100。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FrequencySortedBoardSteps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(frequency_sorted_board_steps({{1,1},{2,0}},{0,1},2)==1);
}
~~~
{% endraw %}

## 正当性

一列（または一行）の非零頻度を数え、相異なる値を（頻度,値）の辞書順に並べると次状態は一意。全列（行）の変換結果を用意した後に同時に置き換える。時刻0から順に判定するので最初に一致した時刻が答え。

## 計算量・制約

軸上限 $B=100$、手数制限 $T$。時間 $O(HW+T B^2\log B)$、領域 $O(B^2)$。
