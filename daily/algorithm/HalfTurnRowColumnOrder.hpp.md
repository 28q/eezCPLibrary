---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_12.cpp
    title: tests/sequence_grid2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_12_samples.cpp
    title: tests/sequence_grid2_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HalfTurnRowColumnOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalfTurnRowColumnOrder.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/HalfTurnRowColumnOrder.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/HalfTurnRowColumnOrder.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalfTurnRowColumnOrder.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::pair<std::vector<int>, std::vector<int>>>\nhalf_turn_row_column_order(const\
    \ Bits &g) {\n  auto [h, w] = detail::shape(g);\n  if (h < 1 || w < 1 || h > 12\
    \ || w > 12) {\n    throw std::invalid_argument(\"size 1..12\");\n  }\n  std::vector<int>\
    \ rows(h, -1);\n  using Result = std::pair<std::vector<int>, std::vector<int>>;\n\
    \  auto cols = [&]() -> std::optional<Result> {\n    std::map<std::string, std::vector<int>>\
    \ m;\n    for (int j = 0; j < w; ++j) {\n      std::string word;\n      for (int\
    \ r : rows) {\n        word += g[r][j];\n      }\n      m[word].push_back(j);\n\
    \    }\n    std::vector<int> c(w, -1);\n    int at = 0, middle = -1;\n    for\
    \ (auto const &[x, a] : m) {\n      auto y = x;\n      std::reverse(y.begin(),\
    \ y.end());\n      if (!m.contains(y) || m.find(y)->second.size() != a.size())\
    \ {\n        return std::nullopt;\n      }\n      if (x > y) {\n        continue;\n\
    \      }\n      if (x == y) {\n        std::size_t i = 0;\n        for (; i +\
    \ 1 < a.size(); i += 2) {\n          c[at] = a[i];\n          c[w - 1 - at] =\
    \ a[i + 1];\n          ++at;\n        }\n        if (i < a.size()) {\n       \
    \   if (middle >= 0) {\n            return std::nullopt;\n          }\n      \
    \    middle = a[i];\n        }\n      } else {\n        auto const &b = m.at(y);\n\
    \        for (std::size_t i = 0; i < a.size(); ++i) {\n          c[at] = a[i];\n\
    \          c[w - 1 - at] = b[i];\n          ++at;\n        }\n      }\n    }\n\
    \    if (w & 1) {\n      c[w / 2] = middle;\n    }\n    return Result{rows, c};\n\
    \  };\n  auto rec = [&](auto &&self, unsigned mask, int depth) -> std::optional<Result>\
    \ {\n    if (!mask) {\n      return cols();\n    }\n    int i = std::countr_zero(mask);\n\
    \    mask ^= 1u << i;\n    for (int j = i + 1; j < h; ++j) {\n      if ((mask\
    \ >> j) & 1u) {\n        rows[depth] = i;\n        rows[h - 1 - depth] = j;\n\
    \        if (auto found = self(self, mask ^ (1u << j), depth + 1)) {\n       \
    \   return found;\n        }\n      }\n    }\n    return std::nullopt;\n  };\n\
    \  unsigned full = (1u << h) - 1;\n  if (!(h & 1)) {\n    return rec(rec, full,\
    \ 0);\n  }\n  for (int center = 0; center < h; ++center) {\n    rows[h / 2] =\
    \ center;\n    if (auto found = rec(rec, full ^ (1u << center), 0)) {\n      return\
    \ found;\n    }\n  }\n  return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HalfTurnRowColumnOrder.hpp
  requiredBy:
  - tests/sequence_grid2_12_samples.cpp
  - tests/sequence_grid2_12.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HalfTurnRowColumnOrder.hpp
layout: document
title: "\u884C\u30FB\u5217\u3092\u4E26\u3079\u66FF\u3048\u3066180\u5EA6\u56DE\u8EE2\
  \u3067\u4E00\u81F4\u3059\u308B\u6587\u5B57\u76E4\u3092\u69CB\u6210\u3059\u308B"
---

12×12以下の文字盤の行・列をそれぞれ任意に並べ替える。180度回転して元と同じになる並びがあれば、その行順・列順を求める。

## API

`half_turn_row_column_order(g)`。各返却順列の先頭が出力の上／左に来る。任意のバイト文字を比較できる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/HalfTurnRowColumnOrder.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=half_turn_row_column_order({"abc","cba"});
    assert(x && x->first.size()==2 && x->second.size()==3);
}
~~~
{% endraw %}

## 正当性

上下で反転する行のペア順自体は実現可能性を変えないので、非順序ペア分割だけを列挙する。固定行順で各列を語として読むと、列はその逆語と対にする必要がある。回文語は同じ語同士で組み、奇数個の余りは中央1本まで。この条件は必要十分である。

## 計算量・制約

行ペア分割数を $P$（奇数行では中央行の選び方を含む）として時間 $O(PHW\log(W+1))$、領域 $O(HW)$。
