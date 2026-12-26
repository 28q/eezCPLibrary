---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_07.cpp
    title: tests/sequence_grid2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_07_samples.cpp
    title: tests/sequence_grid2_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingDiscErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingDiscErasure.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RotatingDiscErasure.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingDiscErasure.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingDiscErasure.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Matrix rotating_disc_erasure(Matrix a,\n                         \
    \           const std::vector<std::pair<int, std::int64_t>> &commands) {\n  auto\
    \ [h, w] = detail::shape(a);\n  if (!h || !w) {\n    throw std::invalid_argument(\"\
    empty\");\n  }\n  for (auto &row : a) {\n    for (int v : row) {\n      if (v\
    \ <= 0) {\n        throw std::invalid_argument(\"positive entries\");\n      }\n\
    \    }\n  }\n  for (auto [every, dist] : commands) {\n    if (every <= 0) {\n\
    \      throw std::invalid_argument(\"disc multiple\");\n    }\n    int k = static_cast<int>((dist\
    \ % w + w) % w);\n    for (std::int64_t j = every; j <= h; j += every) {\n   \
    \   std::rotate(a[j - 1].begin(), a[j - 1].end() - k, a[j - 1].end());\n    }\n\
    \    std::vector<char> gone(h * w);\n    bool any = false;\n    std::int64_t sum\
    \ = 0;\n    int count = 0;\n    for (int i = 0; i < h; ++i) {\n      for (int\
    \ j = 0; j < w; ++j) {\n        if (a[i][j]) {\n          sum += a[i][j];\n  \
    \        ++count;\n          auto match = [&](int r, int c) {\n            if\
    \ (a[r][c] == a[i][j]) {\n              gone[i * w + j] = gone[r * w + c] = 1;\n\
    \              any = true;\n            }\n          };\n          if (w > 1)\
    \ {\n            match(i, (j + 1) % w);\n          }\n          if (i + 1 < h)\
    \ {\n            match(i + 1, j);\n          }\n        }\n      }\n    }\n  \
    \  for (int i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n      \
    \  if (a[i][j]) {\n          if (any) {\n            if (gone[i * w + j]) {\n\
    \              a[i][j] = 0;\n            }\n          } else {\n            auto\
    \ v = std::int64_t(a[i][j]) * count;\n            a[i][j] += (v < sum) - (v >\
    \ sum);\n          }\n        }\n      }\n    }\n  }\n  return a;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RotatingDiscErasure.hpp
  requiredBy:
  - tests/sequence_grid2_07_samples.cpp
  - tests/sequence_grid2_07.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RotatingDiscErasure.hpp
layout: document
title: "\u5186\u76E4\u3092\u56DE\u3057\u3066\u96A3\u63A5\u7B49\u5024\u3092\u6D88\u3057\
  \u3001\u6D88\u3048\u306A\u3044\u3068\u304D\u5E73\u5747\u3078\u8FD1\u4ED8\u3051\u308B"
---

同じ数の目盛を持つ同心円盤に正整数を書き込む。指定番号の倍数の円盤を回し、円周または半径方向に等しい数で隣接する全セルを同時に消す。対象なしなら残った各値を全体平均に向けて1変化させる。全指示後の状態を求める。

## API

`rotating_disc_erasure(a,commands)`。行が円盤。各組は (1始まりの円盤番号の倍数, 符号付き回転量)。正は行を右へ。初期値は正32ビット。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RotatingDiscErasure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=rotating_disc_erasure({{1,1,3},{4,5,6}},{{1,0}});
    assert((r==Matrix{{0,0,3},{4,5,6}}));
}
~~~
{% endraw %}

## 正当性

指定円盤を循環シフト後、等値接触の両端を消去候補に印してから一斉に消す。候補がなければ、値×個数と総和を比較すれば平均との大小を浮動小数点なしで判定できる。

## 計算量・制約

セル数 $N=HW$、命令数 $Q$ に対し時間 $O(N+QN)$、領域 $O(N)$。
