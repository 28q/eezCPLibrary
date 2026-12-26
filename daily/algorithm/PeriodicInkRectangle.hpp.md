---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_13.cpp
    title: tests/sequence_grid2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_13_samples.cpp
    title: tests/sequence_grid2_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicInkRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicInkRectangle.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PeriodicInkRectangle.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicInkRectangle.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicInkRectangle.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass PeriodicInkRectangle {\n  int h_, w_;\n  std::vector<std::vector<int>>\
    \ pref_;\n  std::int64_t origin(std::int64_t r, std::int64_t c) const {\n    auto\
    \ i = r / h_, j = c / w_, y = r % h_, x = c % w_;\n    return i * j * pref_[h_][w_]\
    \ + i * pref_[h_][x] + j * pref_[y][w_] + pref_[y][x];\n  }\n\npublic:\n  explicit\
    \ PeriodicInkRectangle(const Bits &tile) {\n    auto [h, w] = detail::bits(tile);\n\
    \    if (!h || !w) {\n      throw std::invalid_argument(\"empty tile\");\n   \
    \ }\n    h_ = h;\n    w_ = w;\n    pref_.assign(h + 1, std::vector<int>(w + 1));\n\
    \    for (int r = 0; r < h; ++r) {\n      int row = 0;\n      for (int c = 0;\
    \ c < w; ++c) {\n        row += tile[r][c] == '1';\n        pref_[r + 1][c + 1]\
    \ = pref_[r][c + 1] + row;\n      }\n    }\n  }\n  std::int64_t count(std::int64_t\
    \ top, std::int64_t left, std::int64_t bottom,\n                     std::int64_t\
    \ right) const {\n    if (top < 0 || left < 0 || bottom < top || right < left\
    \ || bottom > 1000000001 ||\n        right > 1000000001) {\n      throw std::invalid_argument(\"\
    rectangle\");\n    }\n    return (origin(bottom, right) - origin(top, right))\
    \ -\n           (origin(bottom, left) - origin(top, left));\n  }\n};\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicInkRectangle.hpp
  requiredBy:
  - tests/sequence_grid2_13_samples.cpp
  - tests/sequence_grid2_13.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicInkRectangle.hpp
layout: document
title: "\u7121\u9650\u306B\u53CD\u5FA9\u3059\u308B\u4E8C\u5024\u30BF\u30A4\u30EB\u306E\
  \u6307\u5B9A\u77E9\u5F62\u306B\u3042\u308B\u30A4\u30F3\u30AF\u7DCF\u91CF"
---

H×W の二値タイルを第1象限に縦横に繰り返す。与えた半開矩形に含まれる黒セル数を各クエリで求める。

## API

`PeriodicInkRectangle t(tile); t.count(top,left,bottom,right)`。座標は0以上で 10^9+1 以下。黒は1。高さまたは幅が0のクエリは0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PeriodicInkRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    PeriodicInkRectangle t({"10","01"});
    assert(t.count(0,0,3,3)==5);
}
~~~
{% endraw %}

## 正当性

原点からの矩形は完全タイルの格子と右・下の端片と隅の4項に分かれる。元のタイルの2次元累積和で各端片を定数時間に求め、原点矩形の4項の包除で指定矩形を取り出す。

## 計算量・制約

前処理時間・領域 $O(HW)$、1問い合わせ $O(1)$。
