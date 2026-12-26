---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_21.cpp
    title: tests/sequence_transforms/range2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DecreasingLengthRisingSumChain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecreasingLengthRisingSumChain.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DecreasingLengthRisingSumChain.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecreasingLengthRisingSumChain.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DecreasingLengthRisingSumChain.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int decreasing_length_rising_sum_chain(const std::vector<int> &a) {\n \
    \ if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I = std::int64_t;\n\
    \  const int n = (int)a.size();\n  constexpr I invalid = std::numeric_limits<I>::min();\n\
    \  std::vector<I> pref(n + 1), old(n + 1, std::numeric_limits<I>::max()), next(n\
    \ + 1);\n  for (int i = 0; i < n; ++i) {\n    pref[i + 1] = pref[i] + a[i];\n\
    \  }\n  int k = 0;\n  for (int len = 1; static_cast<I>(len) * (len + 1) / 2 <=\
    \ n; ++len) {\n    std::fill(next.begin(), next.end(), invalid);\n    for (int\
    \ i = n - len; i >= 0; --i) {\n      I s = pref[i + len] - pref[i];\n      next[i]\
    \ = next[i + 1];\n      if (s < old[i + len]) {\n        next[i] = std::max(next[i],\
    \ s);\n      }\n    }\n    if (next[0] == invalid) {\n      break;\n    }\n  \
    \  old.swap(next);\n    k = len;\n  }\n  return k;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DecreasingLengthRisingSumChain.hpp
  requiredBy:
  - tests/sequence_transforms/range2_21.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DecreasingLengthRisingSumChain.hpp
layout: document
title: "\u9577\u3055\u304C\u4E00\u3064\u305A\u3064\u6E1B\u308A\u548C\u304C\u5897\u3048\
  \u308B\u975E\u4EA4\u5DEE\u533A\u9593\u3092\u6700\u3082\u591A\u304F\u9078\u3076"
---

列から左順で互いに交わらない区間を残す。長さが順に $k,k-1,\ldots,1$、区間和が厳密増加となる最大の $k$ を求める。

## API

`eez::daily::decreasing_length_rising_sum_chain(a)`

選べる区間数の最大値。空列は零。 入力は正に限らず任意の int。隣り合う区間は可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\sqrt N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DecreasingLengthRisingSumChain.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(decreasing_length_rising_sum_chain({1,1,4})==2);
}
~~~

## 成立する理由

長さ $k-1$ から始まる有効な鎖について、各接尾辞で先頭区間の和の最大値を持つ。その値より小さい区間和を左に付ければ鎖を延ばせる。必要な総長は三角数なので、段数は平方根で抑えられる。

**関連問題：** [CF1582E](https://codeforces.com/contest/1582/problem/E)
