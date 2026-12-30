---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_37.cpp
    title: tests/sequence_transforms/range2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborDistinctFaceChoices.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborDistinctFaceChoices.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NeighborDistinctFaceChoices.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborDistinctFaceChoices.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborDistinctFaceChoices.hpp.html\n\
    #pragma once\n#include <array>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int neighbor_distinct_face_choices(const std::vector<std::array<int, 2>>\
    \ &cards,\n                                          int mod = 998244353) {\n\
    \  if (mod <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\");\n\
    \  }\n  if (cards.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"too many cards\");\n  }\n  if (cards.empty()) {\n\
    \    return 1 % mod;\n  }\n  std::array<std::int64_t, 2> w{1, 1};\n  for (std::size_t\
    \ i = 1; i < cards.size(); ++i) {\n    std::array<std::int64_t, 2> t{};\n    for\
    \ (int a = 0; a < 2; ++a) {\n      for (int b = 0; b < 2; ++b) {\n        if (cards[i\
    \ - 1][a] != cards[i][b]) {\n          t[b] += w[a];\n        }\n      }\n   \
    \ }\n    w = {t[0] % mod, t[1] % mod};\n  }\n  return int((w[0] + w[1]) % mod);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NeighborDistinctFaceChoices.hpp
  requiredBy:
  - tests/sequence_transforms/range2_37.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NeighborDistinctFaceChoices.hpp
layout: document
title: "\u5404\u4F4D\u7F6E\u306E2\u5019\u88DC\u304B\u3089\u9078\u3073\u96A3\u63A5\u5024\
  \u304C\u7570\u306A\u308B\u5217\u306E\u500B\u6570"
---

各位置に整数の候補が二つずつある。位置ごとに片方を選び、すべての隣接項が異なる選び方を数える。二候補が同値でも選択を区別する。

## API

`eez::daily::neighbor_distinct_face_choices(cards,mod=998244353)`

表裏の向きで区別した総数を指定法で返す。 両面が同じ値でも向きは別とする。空の並びは 1 通り。$M>0$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborDistinctFaceChoices.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(neighbor_distinct_face_choices({ {1,2},{4,2},{3,4} })==4);
}
~~~

## 成立する理由

末尾の面を固定した二状態を保つ。前の表示値と異なる場合に限りその状態数を足すと、すべての向き列をちょうど一度ずつ数える。

**関連問題：** [ABC291D](https://atcoder.jp/contests/abc291/tasks/abc291_d)
