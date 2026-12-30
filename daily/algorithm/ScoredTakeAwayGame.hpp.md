---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_41.cpp
    title: tests/sequence_transforms/range2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ScoredTakeAwayGame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoredTakeAwayGame.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ScoredTakeAwayGame.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoredTakeAwayGame.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ScoredTakeAwayGame.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ScoredTakeAwayProfile\
    \ {\n  std::vector<int> points, first;\n};\ninline ScoredTakeAwayProfile scored_take_away_game(int\
    \ n, std::vector<int> d) {\n  if (n < 0) {\n    throw std::invalid_argument(\"\
    negative heap\");\n  }\n  if (n > std::numeric_limits<int>::max() / 2 ||\n   \
    \   d.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"game too large\");\n  }\n  std::sort(d.begin(), d.end());\n\
    \  d.erase(std::unique(d.begin(), d.end()), d.end());\n  if (d.empty() || d.front()\
    \ != 1) {\n    throw std::invalid_argument(\"positive moves including one required\"\
    );\n  }\n  ScoredTakeAwayProfile q{std::vector<int>(n + 1), std::vector<int>(n\
    \ + 1)};\n  for (int j = 1; j <= n; ++j) {\n    for (int a : d) {\n      if (a\
    \ > j) {\n        break;\n      }\n      int z = j - q.points[j - a];\n      if\
    \ (!q.first[j] || z > q.points[j]) {\n        q.points[j] = z;\n        q.first[j]\
    \ = a;\n      }\n    }\n  }\n  return q;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ScoredTakeAwayGame.hpp
  requiredBy:
  - tests/sequence_transforms/range2_41.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ScoredTakeAwayGame.hpp
layout: document
title: "\u8A31\u53EF\u6570\u305A\u3064\u4EA4\u4E92\u306B\u6E1B\u7B97\u3059\u308B\u5F97\
  \u70B9\u30B2\u30FC\u30E0\u306E\u5148\u624B\u6700\u5927\u53D6\u5F97\u6570"
---

一山から指定集合のいずれかの個数を取り、取った石を得点にする。二人が互いに自分の得点を最大化するとき、各山サイズの先手得点と最適な初手を求める。

## API

`eez::daily::scored_take_away_game(n,moves)`

0 から指定山サイズまでの得点と初手をまとめて返す。 取り方に 1 が必要。全て正。これにより必ず空で終わり総得点は初期石数。山 0 の初手は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $M$ 種の手に対し $O(M\log M+NM+N)$ 時間、$O(M+N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ScoredTakeAwayGame.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=scored_take_away_game(5,{1,3}); assert(q.points[5]==4 && q.first[5]==3);
}
~~~

## 成立する理由

$j$ 個から $d$ 個取ると、残りの先手役は相手に変わる。相手が残りの状態で得られる最適値を $j$ から引くと自分の最終得点になる。

**関連問題：** [ABC270D](https://atcoder.jp/contests/abc270/tasks/abc270_d)
