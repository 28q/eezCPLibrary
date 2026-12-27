---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_19.cpp
    title: tests/sequence_grid2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_19_samples.cpp
    title: tests/sequence_grid2_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AreaCappedRectangleLedger.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AreaCappedRectangleLedger.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AreaCappedRectangleLedger.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AreaCappedRectangleLedger.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AreaCappedRectangleLedger.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass AreaCappedRectangleLedger {\n  using L = std::int64_t;\n  std::vector<L>\
    \ val;\n\npublic:\n  explicit AreaCappedRectangleLedger(const Matrix &a) {\n \
    \   auto [h, w] = detail::shape(a);\n    if (h > 100 || w > 100) {\n      throw\
    \ std::length_error(\"side\");\n    }\n    std::vector<std::vector<L>> p(h + 1,\
    \ std::vector<L>(w + 1));\n    for (int i = 0; i < h; ++i) {\n      for (int j\
    \ = 0; j < w; ++j) {\n        p[i + 1][j + 1] = p[i + 1][j] + p[i][j + 1] - p[i][j]\
    \ + a[i][j];\n      }\n    }\n    val.assign(h * w + 1, std::numeric_limits<L>::min());\n\
    \    for (int i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n    \
    \    for (int r = i + 1; r <= h; ++r) {\n          for (int c = j + 1; c <= w;\
    \ ++c) {\n            int area = (r - i) * (c - j);\n            val[area] = std::max(val[area],\
    \ p[r][c] - p[r][j] - p[i][c] + p[i][j]);\n          }\n        }\n      }\n \
    \   }\n    for (std::size_t k = 1; k < val.size(); ++k) {\n      val[k] = std::max(val[k],\
    \ val[k - 1]);\n    }\n  }\n  std::optional<L> best(int p) const {\n    if (p\
    \ < 0) {\n      throw std::invalid_argument(\"area\");\n    }\n    if (!p || val.size()\
    \ == 1) {\n      return std::nullopt;\n    }\n    return val[std::min<std::size_t>(p,\
    \ val.size() - 1)];\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AreaCappedRectangleLedger.hpp
  requiredBy:
  - tests/sequence_grid2_19.cpp
  - tests/sequence_grid2_19_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AreaCappedRectangleLedger.hpp
layout: document
title: "\u9762\u7A4D\u4E0A\u9650\u3054\u3068\u306E\u9577\u65B9\u5F62\u6700\u5927\u548C\
  \u3092\u524D\u8A08\u7B97\u3059\u308B"
---

符号付き整数の盤に対し、面積が P 以下の空でない長方形の総和の最大値を多数の P について求める。

## API

`AreaCappedRectangleLedger(a)`、`best(p)`。辺長100以下。上限は非負で盤面より大きくてもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AreaCappedRectangleLedger.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    AreaCappedRectangleLedger a({{-3,8},{4,2}}); assert(a.best(2)==10);
}
~~~
{% endraw %}

## 正当性

二次元累積和で各長方形の和を求め、面積がちょうど等しいものの最大をバケット化する。その接頭最大を取れば面積以下の最適値になる。

## 計算量・制約

構築時間 $O(H^2W^2)$、空間 $O(HW)$、問い合わせ $O(1)$。
