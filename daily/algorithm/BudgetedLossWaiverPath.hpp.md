---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_24.cpp
    title: tests/sequence_grid2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_24_samples.cpp
    title: tests/sequence_grid2_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedLossWaiverPath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedLossWaiverPath.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BudgetedLossWaiverPath.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedLossWaiverPath.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedLossWaiverPath.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::int64_t> budgeted_loss_waiver_path(const Matrix\
    \ &a, int k) {\n  auto [h, w] = detail::shape(a);\n  if (k < 0) {\n    throw std::invalid_argument(\"\
    budget\");\n  }\n  if (!h || !w) {\n    return std::nullopt;\n  }\n  k = std::min<std::int64_t>(k,\
    \ std::int64_t(h) + w - 1);\n  using I = std::int64_t;\n  const I bad = std::numeric_limits<I>::min();\n\
    \  if (std::int64_t(w) * (I(k) + 1) > 20000000) {\n    throw std::length_error(\"\
    states\");\n  }\n  std::vector<std::vector<I>> dp(w, std::vector<I>(k + 1, bad));\n\
    \  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      int\
    \ v = a[r][c];\n      if (!r && !c) {\n        dp[c][0] = v;\n        if (v <\
    \ 0 && k) {\n          dp[c][1] = 0;\n        }\n        continue;\n      }\n\
    \      for (int j = k; j >= 0; --j) {\n        I old = std::max(dp[c][j], c ?\
    \ dp[c - 1][j] : bad), keep = old == bad ? bad : old + v;\n        if (j && v\
    \ < 0) {\n          keep = std::max(keep, std::max(dp[c][j - 1], c ? dp[c - 1][j\
    \ - 1] : bad));\n        }\n        dp[c][j] = keep;\n      }\n    }\n  }\n  return\
    \ *std::max_element(dp.back().begin(), dp.back().end());\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetedLossWaiverPath.hpp
  requiredBy:
  - tests/sequence_grid2_24.cpp
  - tests/sequence_grid2_24_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetedLossWaiverPath.hpp
layout: document
title: "\u640D\u5931\u3092\u3044\u304F\u3064\u304B\u7121\u52B9\u5316\u3067\u304D\u308B\
  \u53F3\u4E0B\u8DEF\u306E\u5229\u76CA\u3092\u6700\u5927\u5316\u3059\u308B"
---

損益が整数で書かれた各マスを右か下に進む。始点と終点を含み、通った負のマスを高々 K 個だけ 0 とみなせるとき、利益の最大値を求める。

## API

`budgeted_loss_waiver_path(coins,k)`。入力 int32、結果 int64。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BudgetedLossWaiverPath.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(budgeted_loss_waiver_path({{-8,2},{1,-3}},1)==-1);
}
~~~
{% endraw %}

## 正当性

各マスについて無効化を使った回数別に最良値を持つ。そのまま受け取る遷移と、負の値だけ無効化する遷移を、上と左から比較する。始点も同じ二択を処理する。

## 計算量・制約

$K\leftarrow\min(K,H+W-1)$ として時間 $O(HW(K+1))$、空間 $O(W(K+1))$。
