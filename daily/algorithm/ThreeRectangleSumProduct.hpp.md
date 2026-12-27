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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeRectangleSumProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeRectangleSumProduct.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThreeRectangleSumProduct.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeRectangleSumProduct.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeRectangleSumProduct.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::int64_t> three_rectangle_sum_product(const Bits\
    \ &a) {\n  auto [h, w] = detail::shape(a);\n  if (h > 50 || w > 50) {\n    throw\
    \ std::length_error(\"side\");\n  }\n  std::vector<std::vector<int>> p(h + 1,\
    \ std::vector<int>(w + 1));\n  for (int i = 0; i < h; ++i) {\n    for (int j =\
    \ 0; j < w; ++j) {\n      char x = a[i][j];\n      if (x < '0' || x > '9') {\n\
    \        throw std::invalid_argument(\"digit\");\n      }\n      p[i + 1][j +\
    \ 1] = p[i][j + 1] + p[i + 1][j] - p[i][j] + (x - '0');\n    }\n  }\n  if (h *\
    \ w < 3) {\n    return std::nullopt;\n  }\n  auto sum = [&](int i, int j, int\
    \ k, int l) { return p[k][l] - p[i][l] - p[k][j] + p[i][j]; };\n  std::int64_t\
    \ ans = 0;\n  int s = p[h][w];\n  auto test = [&](int x, int y) { ans = std::max(ans,\
    \ std::int64_t(x) * y * (s - x - y)); };\n  for (int i = 1; i < h; ++i) {\n  \
    \  for (int j = i + 1; j < h; ++j) {\n      test(p[i][w], sum(i, 0, j, w));\n\
    \    }\n  }\n  for (int i = 1; i < w; ++i) {\n    for (int j = i + 1; j < w; ++j)\
    \ {\n      test(p[h][i], sum(0, i, h, j));\n    }\n  }\n  for (int i = 1; i <\
    \ h; ++i) {\n    for (int j = 1; j < w; ++j) {\n      int tl = p[i][j], tr = p[i][w]\
    \ - tl, bl = p[h][j] - tl, br = s - tl - tr - bl;\n      test(tl, tr);\n     \
    \ test(bl, br);\n      test(tl, bl);\n      test(tr, br);\n    }\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeRectangleSumProduct.hpp
  requiredBy:
  - tests/sequence_grid2_18.cpp
  - tests/sequence_grid2_18_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeRectangleSumProduct.hpp
layout: document
title: "\u6570\u5B57\u76E4\u3092\u4E09\u9577\u65B9\u5F62\u306B\u5207\u3063\u3066\u4E09\
  \u3064\u306E\u548C\u306E\u7A4D\u3092\u6700\u5927\u5316\u3059\u308B"
---

非負の数字が並んだ盤を三つの空でない軸平行長方形に分け、それぞれに含まれる数字の和の積を最大化する。

## API

`three_rectangle_sum_product(digits)`。0–9 の文字盤。各辺50以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeRectangleSumProduct.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(three_rectangle_sum_product({"123"})==6);
}
~~~
{% endraw %}

## 正当性

三長方形による敷き詰めでは盤を貫く境界線が少なくとも一本ある。二本の平行な切れ目と、一本目の片側を垂直に切る四向きの全六形を列挙する。領域和は二次元累積和で得る。

## 計算量・制約

時間 $O(HW+H^2+W^2)$、空間 $O(HW)$。
