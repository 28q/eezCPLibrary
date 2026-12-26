---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_22.cpp
    title: tests/sequence_transforms/range2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneSwapPairDrain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSwapPairDrain.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OneSwapPairDrain.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSwapPairDrain.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneSwapPairDrain.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct PairDrainPlan {\n  int swap_left\
    \ = -1;\n  std::vector<int> edge_count;\n};\ninline std::optional<PairDrainPlan>\
    \ one_swap_pair_drain(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  for (int x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"\
    negative pile\");\n    }\n  }\n  std::vector<int> pre(n + 1, -1), suf(n + 1, -1);\n\
    \  pre[0] = suf[n] = 0;\n  for (int i = 0; i < n; ++i) {\n    if (pre[i] >= 0\
    \ && a[i] >= pre[i]) {\n      pre[i + 1] = a[i] - pre[i];\n    }\n  }\n  for (int\
    \ i = n - 1; i >= 0; --i) {\n    if (suf[i + 1] >= 0 && a[i] >= suf[i + 1]) {\n\
    \      suf[i] = a[i] - suf[i + 1];\n    }\n  }\n  PairDrainPlan out;\n  if (pre[n]\
    \ != 0) {\n    for (int i = 0; i + 1 < n; ++i) {\n      if (pre[i] >= 0 && suf[i\
    \ + 2] >= 0 && a[i + 1] >= pre[i] && a[i] >= suf[i + 2] &&\n          a[i + 1]\
    \ - pre[i] == a[i] - suf[i + 2]) {\n        out.swap_left = i;\n        break;\n\
    \      }\n    }\n    if (out.swap_left < 0) {\n      return std::nullopt;\n  \
    \  }\n  }\n  int left = 0;\n  for (int i = 0; i + 1 < n; ++i) {\n    int j = i;\n\
    \    if (out.swap_left >= 0) {\n      if (i == out.swap_left) {\n        j = i\
    \ + 1;\n      } else if (i == out.swap_left + 1) {\n        j = i - 1;\n     \
    \ }\n    }\n    left = a[j] - left;\n    out.edge_count.push_back(left);\n  }\n\
    \  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneSwapPairDrain.hpp
  requiredBy:
  - tests/sequence_transforms/range2_22.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneSwapPairDrain.hpp
layout: document
title: "\u96A3\u63A5\u4EA4\u63DB\u3092\u4E00\u5EA6\u3060\u3051\u8A31\u3057\u3066\u96A3\
  \u63A5\u30DA\u30A2\u6D88\u53BB\u3067\u5168\u70B9\u3092\u7A7A\u306B\u3059\u308B"
---

非負整数列で初めに高々一度だけ隣接交換し、その後は隣り合う二点から同時に一ずつ減らす。すべてを零にできるか求める。

## API

`eez::daily::one_swap_pair_drain(a)`

成功なら交換する左添字（−1 は不要）と各辺の減算回数、不能なら nullopt。 隣接関係は固定され、零になっても点は消えない。負値の入力は無効。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneSwapPairDrain.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=one_swap_pair_drain({1,1,2}); assert(p && p->swap_left==1);
}
~~~

## 成立する理由

左から処理すると各辺の必要回数は一意。交換候補の外側は左右から求めた残量が変わらない。交換した中央の辺について両辺から要求される回数が一致し非負であれば十分。

**関連問題：** [CF1474D](https://codeforces.com/contest/1474/problem/D)
