---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_09.cpp
    title: tests/sequence_grid2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_09_samples.cpp
    title: tests/sequence_grid2_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CheckerPatchRepaints.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheckerPatchRepaints.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CheckerPatchRepaints.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CheckerPatchRepaints.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheckerPatchRepaints.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct CheckerPatch {\n  int edits;\n  Cell upper_left;\n  char first_color;\n\
    };\ninline CheckerPatch checker_patch_repaints(const Bits &g, int height, int\
    \ width) {\n  auto [h, w] = detail::bits(g);\n  if (height <= 0 || height > h\
    \ || width <= 0 || width > w) {\n    throw std::invalid_argument(\"patch\");\n\
    \  }\n  std::vector<std::vector<int>> sums(h + 1, std::vector<int>(w + 1));\n\
    \  for (int i = 0; i < h; ++i) {\n    int row = 0;\n    for (int j = 0; j < w;\
    \ ++j) {\n      row += (g[i][j] - '0') != ((i ^ j) & 1);\n      sums[i + 1][j\
    \ + 1] = sums[i][j + 1] + row;\n    }\n  }\n  CheckerPatch best{std::numeric_limits<int>::max(),\
    \ {0, 0}, '0'};\n  int area = height * width;\n  for (int i = 0; i <= h - height;\
    \ ++i) {\n    for (int j = 0; j <= w - width; ++j) {\n      int u = i + height,\
    \ v = j + width;\n      int wrong = (sums[u][v] - sums[i][v]) - (sums[u][j] -\
    \ sums[i][j]);\n      int count = std::min(wrong, area - wrong);\n      if (count\
    \ < best.edits) {\n        best = {count, {i, j}, static_cast<char>('0' + (((i\
    \ ^ j) & 1) ^ (wrong > area - wrong)))};\n      }\n    }\n  }\n  return best;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CheckerPatchRepaints.hpp
  requiredBy:
  - tests/sequence_grid2_09_samples.cpp
  - tests/sequence_grid2_09.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CheckerPatchRepaints.hpp
layout: document
title: "\u6307\u5B9A\u5BF8\u6CD5\u306E\u4E00\u9818\u57DF\u3092\u5E02\u677E\u6A21\u69D8\
  \u306B\u3059\u308B\u6700\u5C11\u5857\u308A\u66FF\u3048"
---

二値盤の中から指定された縦横の長方形を一つ選び、セルを個別に塗り替えてその部分だけを市松模様にする。左上をどちらの色にしてもよいときの最少回数と配置を求める。

## API

`checker_patch_repaints(g,height,width)`。両寸法が正で盤に収まること。同点では行優先の左上座標を優先する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CheckerPatchRepaints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=checker_patch_repaints({"000","010"},2,2);
    assert(v.edits==1);
}
~~~
{% endraw %}

## 正当性

盤全体に固定した市松色との不一致を0/1にする。区間内の不一致数を m とすれば、逆配色への不一致数は面積−m。2D累積和で各候補を定数時間で調べると最少が得られる。

## 計算量・制約

時間・領域 $O(HW)$。
