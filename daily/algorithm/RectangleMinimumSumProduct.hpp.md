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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleMinimumSumProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleMinimumSumProduct.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RectangleMinimumSumProduct.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleMinimumSumProduct.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleMinimumSumProduct.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t rectangle_minimum_sum_product(const Matrix &a) {\n  auto\
    \ [h, w] = detail::shape(a);\n  for (auto &row : a) {\n    for (int x : row) {\n\
    \      if (x < 0) {\n        throw std::invalid_argument(\"negative entries\"\
    );\n      }\n    }\n  }\n  int H = std::min(h, w), W = std::max(h, w);\n  using\
    \ L = std::int64_t;\n  L ans = 0;\n  for (int t = 0; t < H; ++t) {\n    std::vector<int>\
    \ low(W, std::numeric_limits<int>::max()), left(W), st;\n    std::vector<L> sum(W),\
    \ p(W + 1);\n    for (int b = t; b < H; ++b) {\n      st.clear();\n      for (int\
    \ j = 0; j < W; ++j) {\n        int x = h <= w ? a[b][j] : a[j][b];\n        low[j]\
    \ = std::min(low[j], x);\n        sum[j] += x;\n        p[j + 1] = p[j] + sum[j];\n\
    \        while (!st.empty() && low[st.back()] >= low[j]) {\n          st.pop_back();\n\
    \        }\n        left[j] = st.empty() ? 0 : st.back() + 1;\n        st.push_back(j);\n\
    \      }\n      st.clear();\n      for (int j = W - 1; j >= 0; --j) {\n      \
    \  while (!st.empty() && low[st.back()] >= low[j]) {\n          st.pop_back();\n\
    \        }\n        int end = st.empty() ? W : st.back();\n        L s = p[end]\
    \ - p[left[j]];\n        if (low[j] && s > std::numeric_limits<L>::max() / low[j])\
    \ {\n          throw std::overflow_error(\"rectangle product\");\n        }\n\
    \        ans = std::max(ans, s * low[j]);\n        st.push_back(j);\n      }\n\
    \    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RectangleMinimumSumProduct.hpp
  requiredBy:
  - tests/sequence_grid2_19.cpp
  - tests/sequence_grid2_19_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RectangleMinimumSumProduct.hpp
layout: document
title: "\u9577\u65B9\u5F62\u5185\u306E\u6700\u5C0F\u5024\u3068\u7DCF\u548C\u306E\u7A4D\
  \u3092\u6700\u5927\u5316\u3059\u308B"
---

非負整数の盤に対し、空でない軸平行長方形に含まれる最小値と総和の積の最大値を求める。

## API

`rectangle_minimum_sum_product(a)`。値は非負 int32。答えが int64 を超えれば overflow_error。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RectangleMinimumSumProduct.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(rectangle_minimum_sum_product({{1,4},{2,3}})==21);
}
~~~
{% endraw %}

## 正当性

二つの行境界を固定し、列ごとの和と最小値を保持する。ある列の最小値を全体の最小としたとき、より小さい列の直前まで左右に広げても非負の和は減らない。この幅を単調スタックで、和を累積和で求める。

## 計算量・制約

$a=\min(H,W), b=\max(H,W)$ として時間 $O(a^2b)$、追加空間 $O(b)$。
