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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryImageQuadtree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryImageQuadtree.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BinaryImageQuadtree.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryImageQuadtree.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryImageQuadtree.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <string_view>\n\
    namespace eez::daily::board {\ninline std::string binary_image_quadtree(const\
    \ Bits &g) {\n  auto [h, w] = detail::bits(g);\n  if (!h || h != w || !std::has_single_bit(static_cast<unsigned>(h)))\
    \ {\n    throw std::invalid_argument(\"square power of two\");\n  }\n  std::vector<std::vector<int>>\
    \ sum(h + 1, std::vector<int>(w + 1));\n  for (int i = 0; i < h; ++i) {\n    int\
    \ row = 0;\n    for (int j = 0; j < w; ++j) {\n      row += g[i][j] == '1';\n\
    \      sum[i + 1][j + 1] = sum[i][j + 1] + row;\n    }\n  }\n  std::string out;\n\
    \  auto encode = [&](auto &&self, int r, int c, int width) -> void {\n    int\
    \ ones = (sum[r + width][c + width] - sum[r][c + width]) - (sum[r + width][c]\
    \ - sum[r][c]);\n    if (ones == 0 || ones == width * width) {\n      out.push_back(ones\
    \ ? '1' : '0');\n      return;\n    }\n    int k = width / 2;\n    out.push_back('(');\n\
    \    for (int i : {0, k}) {\n      for (int j : {0, k}) {\n        self(self,\
    \ r + i, c + j, k);\n      }\n    }\n    out.push_back(')');\n  };\n  encode(encode,\
    \ 0, 0, h);\n  return out;\n}\ninline Bits expand_binary_image_quadtree(int side,\
    \ std::string_view code) {\n  if (side <= 0 || !std::has_single_bit(static_cast<unsigned>(side))\
    \ ||\n      std::int64_t(side) * side > std::numeric_limits<int>::max() - 1) {\n\
    \    throw std::invalid_argument(\"size\");\n  }\n  Bits g(side, std::string(side,\
    \ '0'));\n  std::size_t pos = 0;\n  auto take = [&]() {\n    if (pos == code.size())\
    \ {\n      throw std::invalid_argument(\"incomplete image\");\n    }\n    return\
    \ code[pos++];\n  };\n  auto fill = [&](auto &&self, int r, int c, int n) -> void\
    \ {\n    char ch = take();\n    if (ch == '0' || ch == '1') {\n      for (int\
    \ i = r; i < r + n; ++i) {\n        std::fill_n(g[i].begin() + c, n, ch);\n  \
    \    }\n      return;\n    }\n    if (ch != '(' || n == 1) {\n      throw std::invalid_argument(\"\
    bad image node\");\n    }\n    int k = n / 2;\n    for (int i : {0, k}) {\n  \
    \    for (int j : {0, k}) {\n        self(self, r + i, c + j, k);\n      }\n \
    \   }\n    if (take() != ')') {\n      throw std::invalid_argument(\"missing closure\"\
    );\n    }\n  };\n  fill(fill, 0, 0, side);\n  if (pos != code.size()) {\n    throw\
    \ std::invalid_argument(\"trailing input\");\n  }\n  return g;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BinaryImageQuadtree.hpp
  requiredBy:
  - tests/sequence_grid2_09_samples.cpp
  - tests/sequence_grid2_09.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BinaryImageQuadtree.hpp
layout: document
title: "\u4E8C\u5024\u306E\u6B63\u65B9\u5F62\u753B\u50CF\u3092\u4E00\u69D8\u56DB\u5206\
  \u6728\u306B\u5727\u7E2E\u30FB\u5C55\u958B\u3059\u308B"
---

一辺が2の冪の二値画像に対し、全域同色なら1文字、異なるなら左上・右上・左下・右下の4領域を再帰的に記す正規表現を構成する。また、辺長と括弧表現から画像を展開できる。

## API

`binary_image_quadtree(g)` と `expand_binary_image_quadtree(side,text)`。葉は `0,1`、内部節は `(abcd)`。展開時は余分な文字・不足・過深を拒否。一様な4葉を明示する冗長表記も展開できる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BinaryImageQuadtree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(binary_image_quadtree({"10","01"})=="(1001)");
    assert((expand_binary_image_quadtree(2,"(1001)")==Bits{"10","01"}));
}
~~~
{% endraw %}

## 正当性

各セルから1の個数の二次元累積和を構築する。各正方形の1の数が0または面積と等しければ一様な葉で、そうでなければ規定順の四分が唯一の正規表現を与える。展開は同じ境界を再帰的に四分し、葉の担当領域を塗る。

## 計算量・制約

1辺 $N$ で時間・領域 $O(N^2)$。展開は妥当な入力で時間 $O(N^2)$、出力以外に $O(\log N)$ 領域。
