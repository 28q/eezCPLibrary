---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_38.cpp
    title: tests/sequence_grid2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_38_samples.cpp
    title: tests/sequence_grid2_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LineFlipUniformRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineFlipUniformRectangle.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LineFlipUniformRectangle.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LineFlipUniformRectangle.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineFlipUniformRectangle.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct FlipRectangle {\n  Cell corner{0, 0};\n  int height = 0, width = 0;\n\
    \  std::string row_flip, col_flip;\n};\ninline FlipRectangle line_flip_uniform_rectangle(const\
    \ Bits &a) {\n  auto [h, w] = detail::bits(a);\n  FlipRectangle z;\n  if (!h ||\
    \ !w) {\n    return z;\n  }\n  auto use = [&](int r, int c, int y, int x) {\n\
    \    if (y * x > z.height * z.width) {\n      z.corner = {r, c};\n      z.height\
    \ = y;\n      z.width = x;\n    }\n  };\n  use(0, 0, 1, w);\n  use(0, 0, h, 1);\n\
    \  std::vector<int> hist(w, 0);\n  for (int r = 1; r < h; ++r) {\n    for (int\
    \ c = 0; c + 1 < w; ++c) {\n      bool good = (a[r][c] != a[r][c + 1]) == (a[r\
    \ - 1][c] != a[r - 1][c + 1]);\n      hist[c] = good ? hist[c] + 1 : 0;\n    }\n\
    \    std::vector<std::pair<int, int>> stack;\n    for (int c = 0; c < w; ++c)\
    \ {\n      int left = c;\n      while (!stack.empty() && stack.back().second >\
    \ hist[c]) {\n        auto [l, t] = stack.back();\n        stack.pop_back();\n\
    \        use(r - t, l, t + 1, c - l + 1);\n        left = l;\n      }\n      if\
    \ (hist[c] && (stack.empty() || stack.back().second != hist[c])) {\n        stack.emplace_back(left,\
    \ hist[c]);\n      }\n    }\n  }\n  auto [r, c] = z.corner;\n  for (int i = 0;\
    \ i < z.height; ++i) {\n    z.row_flip += a[r + i][c] == a[r][c] ? '0' : '1';\n\
    \  }\n  for (int i = 0; i < z.width; ++i) {\n    z.col_flip += a[r][c + i];\n\
    \  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LineFlipUniformRectangle.hpp
  requiredBy:
  - tests/sequence_grid2_38.cpp
  - tests/sequence_grid2_38_samples.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LineFlipUniformRectangle.hpp
layout: document
title: "\u884C\u30FB\u5217\u3092\u53CD\u8EE2\u3057\u3066\u5358\u8272\u306B\u3067\u304D\
  \u308B\u6700\u5927\u9577\u65B9\u5F62\u3092\u6C42\u3081\u308B"
---

0/1盤の任意の行・列を反転できる。反転後にすべて0となる軸平行部分長方形の最大面積と、そのための反転を求める。

## API

`line_flip_uniform_rectangle(board)`。長方形外の値は不問。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LineFlipUniformRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits a; a.emplace_back("01"); a.emplace_back("10");
    auto p=line_flip_uniform_rectangle(a); assert(p.height*p.width==4);
    for (int r=0;r<2;++r) for (int c=0;c<2;++c)
        assert((a[r][c]-'0')==((p.row_flip[r]-'0')^(p.col_flip[c]-'0')));
}
~~~
{% endraw %}

## 正当性

内部の各2×2の四隅XORが0であることが、全セルを行と列のXORの形で表せる必要十分条件。行ごとに連続する良い2×2の高さを蓄積し、単調スタックでその水平の最大区間を求める。高さ・幅に1ずつ戻した元盤面の面積で比較し、一行・一列も別に含める。

## 計算量・制約

時間 $O(HW)$、補助空間 $O(H+W)$。
