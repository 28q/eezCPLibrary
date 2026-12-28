---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_43.cpp
    title: tests/sequence_grid2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_43_samples.cpp
    title: tests/sequence_grid2_43_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumRowChoiceOr.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumRowChoiceOr.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MinimumRowChoiceOr.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumRowChoiceOr.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumRowChoiceOr.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct RowChoiceOr {\n  std::uint32_t mask;\n  std::vector<std::size_t> columns;\n\
    };\ninline std::optional<RowChoiceOr>\nminimum_row_choice_or(const std::vector<std::vector<std::uint32_t>>\
    \ &a) {\n  for (auto &r : a) {\n    if (r.empty()) {\n      return {};\n    }\n\
    \  }\n  std::uint32_t mask = ~std::uint32_t(0);\n  for (int bit = 31; bit >= 0;\
    \ --bit) {\n    auto try_mask = mask ^ (std::uint32_t(1) << bit);\n    bool ok\
    \ = true;\n    for (auto &r : a) {\n      if (std::none_of(r.begin(), r.end(),\
    \ [&](auto x) { return !(x & ~try_mask); })) {\n        ok = false;\n        break;\n\
    \      }\n    }\n    if (ok) {\n      mask = try_mask;\n    }\n  }\n  RowChoiceOr\
    \ z{mask, {}};\n  for (auto &r : a) {\n    z.columns.push_back(std::find_if(r.begin(),\
    \ r.end(), [&](auto x) { return !(x & ~mask); }) -\n                        r.begin());\n\
    \  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumRowChoiceOr.hpp
  requiredBy:
  - tests/sequence_grid2_43.cpp
  - tests/sequence_grid2_43_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumRowChoiceOr.hpp
layout: document
title: "\u5404\u5019\u88DC\u884C\u304B\u3089\u4E00\u9805\u3092\u9078\u3093\u3067\u5168\
  \u4F53\u306E\u30D3\u30C3\u30C8OR\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

非負32bit整数の候補を行ごとに与える。各行からちょうど一つずつ選び、全選択値のビットORの数値を最小にする。

## API

`minimum_row_choice_or(rows)`。空の行集合のORは0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumRowChoiceOr.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::vector<std::uint32_t>> a{{1,2},{2,4}}; auto z=minimum_row_choice_or(a);assert(z && z->mask==2);
}
~~~
{% endraw %}

## 正当性

許可ビット集合Mで各行にMの部分集合である値が一つ以上あれば、そのビットだけで全行を選べる。上位ビットから消して可否を調べれば数値の辞書順最小が得られる。

## 計算量・制約

候補総数 $V$、固定32bitとして時間 $O(32V)$、追加空間 $O(H)$。
