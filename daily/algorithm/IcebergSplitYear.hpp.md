---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_08.cpp
    title: tests/sequence_grid2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_08_samples.cpp
    title: tests/sequence_grid2_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IcebergSplitYear.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IcebergSplitYear.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IcebergSplitYear.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/IcebergSplitYear.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IcebergSplitYear.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::int64_t> iceberg_split_year(Matrix a) {\n  auto\
    \ [h, w] = detail::shape(a);\n  int n = h * w;\n  for (auto &row : a) {\n    for\
    \ (int x : row) {\n      if (x < 0) {\n        throw std::invalid_argument(\"\
    height\");\n      }\n    }\n  }\n  std::int64_t year = 0;\n  for (;;) {\n    int\
    \ start = -1, total = 0;\n    for (int v = 0; v < n; ++v) {\n      if (a[v / w][v\
    \ % w]) {\n        start = v;\n        ++total;\n      }\n    }\n    if (!total)\
    \ {\n      return std::nullopt;\n    }\n    std::vector<char> seen(n), loss(n);\n\
    \    std::queue<int> q;\n    q.push(start);\n    seen[start] = 1;\n    int component\
    \ = 0;\n    std::int64_t jump = std::numeric_limits<std::int64_t>::max();\n  \
    \  while (!q.empty()) {\n      int u = q.front();\n      q.pop();\n      ++component;\n\
    \      int i = u / w, j = u % w;\n      for (int d = 0; d < 4; ++d) {\n      \
    \  int r = i + detail::dr[d], c = j + detail::dc[d];\n        if (r < 0 || r >=\
    \ h || c < 0 || c >= w || !a[r][c]) {\n          ++loss[u];\n          continue;\n\
    \        }\n        int v = r * w + c;\n        if (!seen[v]) {\n          seen[v]\
    \ = 1;\n          q.push(v);\n        }\n      }\n      if (loss[u]) {\n     \
    \   jump = std::min(jump, (std::int64_t(a[i][j]) + loss[u] - 1) / loss[u]);\n\
    \      }\n    }\n    if (component < total) {\n      return year;\n    }\n   \
    \ year += jump;\n    for (int v = 0; v < n; ++v) {\n      if (loss[v]) {\n   \
    \     a[v / w][v % w] =\n            static_cast<std::int32_t>(std::max<std::int64_t>(0,\
    \ a[v / w][v % w] - jump * loss[v]));\n      }\n    }\n  }\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IcebergSplitYear.hpp
  requiredBy:
  - tests/sequence_grid2_08_samples.cpp
  - tests/sequence_grid2_08.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IcebergSplitYear.hpp
layout: document
title: "\u6B63\u30BB\u30EB\u306E\u5024\u3092\u96F6\u8FD1\u508D\u6570\u3060\u3051\u6E1B\
  \u3089\u3059\u53CD\u5FA9\u306E\u521D\u56DE\u6210\u5206\u5206\u88C2\u6642\u523B"
---

各セルに氷山の高さがあり、0は海で盤外も海とする。毎年、年初に四近傍に接する海セル数だけ高さを減らし、0未満を0にする。正のセルが初めて二成分以上になる年、または分裂しないまま消えることを求める。

## API

`iceberg_split_year(a)`。初期高さは非負32ビット。既に二成分以上なら0。巨大な高さに対しても空白年をまとめて飛ばす。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IcebergSplitYear.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(iceberg_split_year({{6,1,6}})==1);
}
~~~
{% endraw %}

## 正当性

高さが正のセルの集合が変わるまでは各セルの年間の減少量が一定。露出セルの高さを減少量で割って切り上げた最少年数だけまとめて進める。この間に消えるセルは無いため連結性が変化せず、次の事象時刻のみ調べれば十分。

## 計算量・制約

セル数 $N=HW$、消失が起きる異なる年数 $E\leq N$ として時間 $O(N+EN)$、領域 $O(N)$。
