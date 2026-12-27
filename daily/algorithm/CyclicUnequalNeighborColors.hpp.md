---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_34.cpp
    title: tests/sequence_transforms/range2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicUnequalNeighborColors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicUnequalNeighborColors.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CyclicUnequalNeighborColors.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicUnequalNeighborColors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicUnequalNeighborColors.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct UnequalCycleColoring {\n  int count;\n  std::vector<int> color;\n};\ninline\
    \ UnequalCycleColoring cyclic_unequal_neighbor_colors(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  UnequalCycleColoring out{int(n > 0), std::vector<int>(n)};\n\
    \  int equal = -1;\n  bool diff = false;\n  for (int i = 0; i < n; ++i) {\n  \
    \  int j = i + 1 == n ? 0 : i + 1;\n    if (a[i] == a[j]) {\n      equal = i;\n\
    \    } else {\n      diff = true;\n    }\n  }\n  if (!diff) {\n    return out;\n\
    \  }\n  out.count = 2;\n  int start = (equal + 1) % n;\n  for (int k = 0; k <\
    \ n; ++k) {\n    out.color[(k + start) % n] = k % 2;\n  }\n  if (n % 2 && equal\
    \ < 0) {\n    out.count = 3;\n    out.color[n - 1] = 2;\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CyclicUnequalNeighborColors.hpp
  requiredBy:
  - tests/sequence_transforms/range2_34.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicUnequalNeighborColors.hpp
layout: document
title: "\u5186\u5468\u3067\u5024\u304C\u7570\u306A\u308B\u96A3\u4EBA\u3092\u7570\u8272\
  \u306B\u3059\u308B\u6700\u5C11\u5F69\u8272"
---

円周上のラベル列を彩色し、隣接ラベルが異なる箇所の両端だけに異色を要求する。使う色数を最小化し、実際の彩色を求める。

## API

`eez::daily::cyclic_unequal_neighbor_colors(a)`

最少色数と 0 始まりの色番号列。元ラベルが同じ隣人を異色にしてもよい。 元ラベルは任意の int。空列は 0 色、一点では 1 色。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicUnequalNeighborColors.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=cyclic_unequal_neighbor_colors({3,1,2}); assert(q.count==3);
}
~~~

## 成立する理由

制約辺がなければ 1 色。偶数長の全周は交互に塗れる。奇数長でも同ラベルの辺を一つ切れれば残る道を 2 色で塗れる。どの辺にも制約がある奇数閉路だけが 3 色を要する。

**関連問題：** [CF1328D](https://codeforces.com/contest/1328/problem/D)
