---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_53.cpp
    title: tests/sequence_transforms/range2_53.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedTrayDrainRefillCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedTrayDrainRefillCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SharedTrayDrainRefillCount.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedTrayDrainRefillCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedTrayDrainRefillCount.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::uint64_t shared_tray_drain_refill_count(std::vector<int>\
    \ piles) {\n  using U = std::uint64_t;\n  if (piles.empty()) {\n    return 1;\n\
    \  }\n  if (piles.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"too many piles\");\n  }\n  for (int x : piles)\
    \ {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative pile\");\n\
    \    }\n  }\n  std::sort(piles.begin(), piles.end());\n  auto floor_sum = [](U\
    \ n, U m, U a, U b) {\n    U ans = 0;\n    while (true) {\n      if (a >= m) {\n\
    \        ans += n * (n - 1) / 2 * (a / m);\n        a %= m;\n      }\n      if\
    \ (b >= m) {\n        ans += n * (b / m);\n        b %= m;\n      }\n      U y\
    \ = a * n + b;\n      if (y < m) {\n        return ans;\n      }\n      n = y\
    \ / m;\n      b = y % m;\n      std::swap(a, m);\n    }\n  };\n  U n = piles.size(),\
    \ drained = U(piles.front()) * n, total = 0;\n  for (std::size_t i = 0; i < piles.size();)\
    \ {\n    std::size_t j = i + 1;\n    while (j < piles.size() && piles[j] == piles[i])\
    \ {\n      ++j;\n    }\n    U width = j == piles.size() ? 1 : U(piles[j] - piles[i]);\n\
    \    total += width + floor_sum(width, n, n - j, drained);\n    drained += width\
    \ * (n - j);\n    i = j;\n  }\n  return total;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SharedTrayDrainRefillCount.hpp
  requiredBy:
  - tests/sequence_transforms/range2_53.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedTrayDrainRefillCount.hpp
layout: document
title: "\u5168\u76BF\u306E\u4E00\u6589\u56DE\u53CE\u3068\u5747\u7B49\u88DC\u5145\u3067\
  \u5230\u9054\u3059\u308B\u914D\u5217\u3092\u6570\u3048\u308B"
---

非負整数列の全正要素から1ずつ袋に回収するか、袋から全要素へ1ずつ配る操作を行う。空の袋から始めて到達できる配列の種類数を求める。

## API

`eez::daily::shared_tray_drain_refill_count(piles)`

袋が不足する補充は不可。並べた皿の状態数を符号なし64ビットで正確に返す。 非負の int。空配列の状態は1種類。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(N+2))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SharedTrayDrainRefillCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(shared_tray_drain_refill_count({1,1})==2);
}
~~~

## 成立する理由

すべての状態は各成分の正部分 max(0,a_i−x) に共通量 y を足したもの。x が初期最少値以上なら最大値と最小値の差から x が一意。回収済み数を N で割った床以下の各 y は実現可能で、その数を高さの間でまとめて床和する。

**関連問題：** [ABC313G](https://atcoder.jp/contests/abc313/tasks/abc313_g)
