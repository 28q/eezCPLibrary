---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_36.cpp
    title: tests/sequence_grid2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_36_samples.cpp
    title: tests/sequence_grid2_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TransparentDotFolds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TransparentDotFolds.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TransparentDotFolds.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TransparentDotFolds.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TransparentDotFolds.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\nnamespace\
    \ eez::daily::board {\nstruct TransparentFoldResult {\n  std::vector<std::pair<std::int64_t,\
    \ std::int64_t>> dots;\n  std::vector<std::size_t> counts;\n};\ninline TransparentFoldResult\
    \ transparent_dot_folds(const std::vector<Cell> &p,\n                        \
    \                           const std::vector<std::pair<char, int>> &folds) {\n\
    \  using I = std::int64_t;\n  std::set<std::pair<I, I>> a;\n  for (auto x : p)\
    \ {\n    a.emplace(x.r, x.c);\n  }\n  TransparentFoldResult out;\n  for (auto\
    \ [d, k] : folds) {\n    if (d != 'x' && d != 'y') {\n      throw std::invalid_argument(\"\
    fold axis\");\n    }\n    std::set<std::pair<I, I>> b;\n    for (auto [r, c] :\
    \ a) {\n      auto &x = d == 'x' ? c : r;\n      if (x > k) {\n        x = I(2)\
    \ * k - x;\n      }\n      b.emplace(r, c);\n    }\n    a.swap(b);\n    out.counts.push_back(a.size());\n\
    \  }\n  out.dots.assign(a.begin(), a.end());\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TransparentDotFolds.hpp
  requiredBy:
  - tests/sequence_grid2_36_samples.cpp
  - tests/sequence_grid2_36.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TransparentDotFolds.hpp
layout: document
title: "\u6307\u5B9A\u306E\u6298\u7DDA\u3067\u900F\u660E\u306A\u70B9\u7FA4\u3092\u6298\
  \u308A\u91CD\u306D\u308B"
---

整数格子上の点集合と縦・横の折線列に対し、各折線より大きい座標側を鏡映して点を重ねる。折線上は保持し、重なる点は一つになる。

## API

`transparent_dot_folds(dots,folds)`。dotsはCell(行,列)、折線の組は {'x',列} または {'y',行}。結果は (行,列) の64bit座標。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TransparentDotFolds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=transparent_dot_folds({{0,0},{0,4},{1,1}},{{'x',2}}); assert(z.counts[0]==2);
}
~~~
{% endraw %}

## 正当性

各点で折り方向の座標vを min(v,2k−v) に写すことが一回の折り操作。像の集合を取ることで、同じ場所に来た印を正しく一つへまとめる。

## 計算量・制約

初期点数 $N$、折り数 $F$。時間 $O((F+1)N\log(N+2))$、空間 $O(N+F)$。
