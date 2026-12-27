---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_34.cpp
    title: tests/sequence_grid2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_34_samples.cpp
    title: tests/sequence_grid2_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedColumnVariationChain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedColumnVariationChain.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BoundedColumnVariationChain.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedColumnVariationChain.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedColumnVariationChain.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<int> bounded_column_variation_chain(const Matrix &a, std::int64_t\
    \ limit) {\n  auto [h, w] = detail::shape(a);\n  if (limit < 0) {\n    throw std::invalid_argument(\"\
    limit\");\n  }\n  if (!w) {\n    return {};\n  }\n  std::vector<int> len(w, 1),\
    \ pred(w, -1);\n  for (int j = 1; j < w; ++j) {\n    for (int i = 0; i < j; ++i)\
    \ {\n      if (len[i] + 1 <= len[j]) {\n        continue;\n      }\n      bool\
    \ ok = true;\n      for (int r = 0; r < h; ++r) {\n        if (std::abs(std::int64_t(a[r][i])\
    \ - a[r][j]) > limit) {\n          ok = false;\n          break;\n        }\n\
    \      }\n      if (ok) {\n        len[j] = len[i] + 1;\n        pred[j] = i;\n\
    \      }\n    }\n  }\n  int end = std::max_element(len.begin(), len.end()) - len.begin();\n\
    \  std::vector<int> answer;\n  for (; end >= 0; end = pred[end]) {\n    answer.push_back(end);\n\
    \  }\n  std::reverse(answer.begin(), answer.end());\n  return answer;\n}\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoundedColumnVariationChain.hpp
  requiredBy:
  - tests/sequence_grid2_34.cpp
  - tests/sequence_grid2_34_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedColumnVariationChain.hpp
layout: document
title: "\u5168\u884C\u306E\u96A3\u63A5\u5DEE\u3092\u4E0A\u9650\u4EE5\u4E0B\u306B\u4FDD\
  \u3064\u6700\u9577\u306E\u5217\u90E8\u5206\u5217\u3092\u5FA9\u5143\u3059\u308B"
---

整数盤と上限Lに対し、列を順番を保って残し、すべての行で残した隣接2列の値の差がL以下になる最長の選び方を求める。

## API

`bounded_column_variation_chain(a,limit)`。上限は非負。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BoundedColumnVariationChain.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{1,-1,1},{2,2,2}}; assert((bounded_column_variation_chain(a,1)==std::vector<int>{0,2}));
}
~~~
{% endraw %}

## 正当性

列iからjへ続けられる条件は二列だけで決まる。jを最後にした最長の長さは条件を満たすi<jの最長値+1であり、直前の列を記録すると最適な部分列が復元できる。

## 計算量・制約

時間 $O(HW^2)$、補助空間 $O(W)$。
