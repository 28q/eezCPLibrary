---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_14.cpp
    title: tests/sequence_grid2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_14_samples.cpp
    title: tests/sequence_grid2_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaxSignedPathProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxSignedPathProduct.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MaxSignedPathProduct.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MaxSignedPathProduct.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxSignedPathProduct.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::int64_t> max_signed_path_product(const Matrix &a)\
    \ {\n  auto [h, w] = detail::shape(a);\n  if (h < 1 || w < 1 || h > 15 || w >\
    \ 15) {\n    throw std::invalid_argument(\"board limit\");\n  }\n  using P = std::pair<std::int64_t,\
    \ std::int64_t>;\n  std::vector<P> dp(w);\n  for (int r = 0; r < h; ++r) {\n \
    \   for (int c = 0; c < w; ++c) {\n      int x = a[r][c];\n      if (x < -4 ||\
    \ x > 4) {\n        throw std::invalid_argument(\"entry limit\");\n      }\n \
    \     if (!r && !c) {\n        dp[c] = {x, x};\n        continue;\n      }\n \
    \     P range = r ? dp[c] : dp[c - 1];\n      if (r && c) {\n        range.first\
    \ = std::min(range.first, dp[c - 1].first);\n        range.second = std::max(range.second,\
    \ dp[c - 1].second);\n      }\n      auto p = range.first * x, q = range.second\
    \ * x;\n      dp[c] = {std::min(p, q), std::max(p, q)};\n    }\n  }\n  if (dp.back().second\
    \ < 0) {\n    return std::nullopt;\n  }\n  return dp.back().second;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaxSignedPathProduct.hpp
  requiredBy:
  - tests/sequence_grid2_14_samples.cpp
  - tests/sequence_grid2_14.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaxSignedPathProduct.hpp
layout: document
title: "\u6B63\u8CA0\u306E\u30BB\u30EB\u7A4D\u304C\u6700\u5927\u306B\u306A\u308B\u5358\
  \u8ABF\u8DEF\u3092\u5270\u4F59\u306E\u5927\u5C0F\u3068\u6DF7\u540C\u305B\u305A\u9078\
  \u3076"
---

1..15行・列、絶対値4以下の整数盤で、左上から右下へ右・下移動する。訪問値の積について、非負を達成する最大のものを求める。

## API

`max_signed_path_product(a)`。値そのものを比較する。剰余出力が必要なら、最大値を選び終わった後で呼出し側が還元する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaxSignedPathProduct.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(max_signed_path_product({{-1,-2},{-3,-1}})==std::nullopt);
    assert(max_signed_path_product({{-1,0},{2,-1}})==2);
}
~~~
{% endraw %}

## 正当性

同じセルで最大の接頭積と最小の接頭積を保持する。次セル値が負なら大小は逆転し、正なら順序不変、0ならすべて0になる。両極値の遷移だけで最終極値を失わない。

## 計算量・制約

時間 $O(HW)$、領域 $O(W)$。全中間積の絶対値は $4^{29}$ 以下で int64 に収まる。
