---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_32.cpp
    title: tests/sequence_transforms/range2_32.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EvenPositionReversalGain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenPositionReversalGain.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EvenPositionReversalGain.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenPositionReversalGain.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EvenPositionReversalGain.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct EvenReversalResult {\n  std::int64_t sum;\n  int l, r;\n\
    };\ninline EvenReversalResult even_position_reversal_gain(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  int n = (int)a.size();\n  I base = 0, s = 0, best = 0;\n\
    \  std::array<I, 2> minval{0, std::numeric_limits<I>::max()};\n  std::array<int,\
    \ 2> at{};\n  int L = 0, R = 0;\n  for (int i = 0; i < n; ++i) {\n    if (i %\
    \ 2) {\n      s += a[i];\n    } else {\n      base += a[i];\n      s -= a[i];\n\
    \    }\n    int p = (i + 1) % 2;\n    if (minval[p] != std::numeric_limits<I>::max()\
    \ && s - minval[p] > best) {\n      best = s - minval[p];\n      L = at[p];\n\
    \      R = i + 1;\n    }\n    if (s < minval[p]) {\n      minval[p] = s;\n   \
    \   at[p] = i + 1;\n    }\n  }\n  return {base + best, L, R};\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EvenPositionReversalGain.hpp
  requiredBy:
  - tests/sequence_transforms/range2_32.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EvenPositionReversalGain.hpp
layout: document
title: "\u4E00\u5EA6\u306E\u533A\u9593\u53CD\u8EE2\u3067\u5076\u6570\u6DFB\u5B57\u306E\
  \u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数列の連続区間を高々一度だけ反転する。0 始まりの偶数添字にある要素和を最大にする区間を求める。

## API

`eez::daily::even_position_reversal_gain(a)`

最大の和と反転する半開区間。反転不要なら空区間。 任意の符号の int 値と空列に対応する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/EvenPositionReversalGain.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=even_position_reversal_gain({1,8,2}); assert(q.sum==10 && q.l==0 && q.r==2);
}
~~~

## 成立する理由

奇数長の反転では各要素の添字の偶奇は変わらない。偶数長では全てが反転するので、奇数位置を正、偶数位置を負にした符号付き区間和の最大化になる。始端・終端の偶奇が同じ場合だけ比較する。

**関連問題：** [CF1373D](https://codeforces.com/contest/1373/problem/D)
