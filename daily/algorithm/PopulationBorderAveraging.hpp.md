---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_09.cpp
    title: tests/sequence_grid2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_09_samples.cpp
    title: tests/sequence_grid2_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PopulationBorderAveraging.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PopulationBorderAveraging.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PopulationBorderAveraging.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PopulationBorderAveraging.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PopulationBorderAveraging.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct PopulationResult {\n  std::int64_t days;\n  Matrix board;\n};\ninline\
    \ PopulationResult population_border_averaging(Matrix a, int low, int high) {\n\
    \  auto [h, w] = detail::shape(a);\n  if (!h || !w || low <= 0 || low > high)\
    \ {\n    throw std::invalid_argument(\"limits\");\n  }\n  for (auto &row : a)\
    \ {\n    for (int x : row) {\n      if (x < 0) {\n        throw std::invalid_argument(\"\
    population\");\n      }\n    }\n  }\n  int n = h * w;\n  std::int64_t days = 0;\n\
    \  for (;;) {\n    Matrix next = a;\n    std::vector<char> used(n);\n    bool\
    \ changed = false;\n    for (int start = 0; start < n; ++start) {\n      if (!used[start])\
    \ {\n        std::vector<int> component{start};\n        used[start] = 1;\n  \
    \      std::int64_t sum = 0;\n        for (std::size_t k = 0; k < component.size();\
    \ ++k) {\n          int v = component[k], i = v / w, j = v % w;\n          sum\
    \ += a[i][j];\n          for (int d = 0; d < 4; ++d) {\n            int r = i\
    \ + detail::dr[d], c = j + detail::dc[d];\n            if (r < 0 || r >= h ||\
    \ c < 0 || c >= w || used[r * w + c]) {\n              continue;\n           \
    \ }\n            auto diff = std::abs(std::int64_t(a[i][j]) - a[r][c]);\n    \
    \        if (diff >= low && diff <= high) {\n              used[r * w + c] = 1;\n\
    \              component.push_back(r * w + c);\n            }\n          }\n \
    \       }\n        if (component.size() > 1) {\n          changed = true;\n  \
    \        int value = static_cast<int>(sum / static_cast<std::int64_t>(component.size()));\n\
    \          for (int v : component) {\n            next[v / w][v % w] = value;\n\
    \          }\n        }\n      }\n    }\n    if (!changed) {\n      return {days,\
    \ std::move(a)};\n    }\n    if (days == std::numeric_limits<std::int64_t>::max())\
    \ {\n      throw std::overflow_error(\"days\");\n    }\n    ++days;\n    a = std::move(next);\n\
    \  }\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PopulationBorderAveraging.hpp
  requiredBy:
  - tests/sequence_grid2_09.cpp
  - tests/sequence_grid2_09_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PopulationBorderAveraging.hpp
layout: document
title: "\u4EBA\u53E3\u5DEE\u304C\u6307\u5B9A\u7BC4\u56F2\u306E\u56FD\u5883\u3092\u958B\
  \u304D\u9023\u7D50\u6210\u5206\u3054\u3068\u306B\u5747\u3059"
---

非負の人口盤と整数 L,R に対し、隣接セルの人口差の絶対値が L 以上 R 以下の国境をすべて開く。できた各連結成分を平均の床に同時更新する。国境が一つも開かなくなるまでの日数と最終盤を求める。

## API

`population_border_averaging(a,l,r)`。$1\le L\le R$。その日の成分を調べるときは前日の値のみを使う。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PopulationBorderAveraging.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=population_border_averaging({{50,30},{20,40}},20,50);
    assert(p.days==1&&(p.board==Matrix{{35,35},{35,35}}));
}
~~~
{% endraw %}

## 正当性

同日の開放辺は更新前の値だけで決まる。一日の全成分で和と大きさを先に決めれば同時更新を再現する。Lが正なので非自明な成分には異なる整数があり、非負整数の平方和は平均化と切り捨てで厳密に下がる。したがって有限回で安定する。

## 計算量・制約

セル数 $N$、実際の更新日数 $D$ に対し時間 $O(N+DN)$、領域 $O(N)$。
