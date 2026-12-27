---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletMatrix.hpp
    title: "\u9759\u7684 Wavelet Matrix\uFF08\u533A\u9593\u9806\u4F4D\u30FB\u5EA6\u6570\
      \uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_31.cpp
    title: tests/sequence_transforms/range2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalMajorityActivationTimes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalMajorityActivationTimes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IntervalMajorityActivationTimes.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalMajorityActivationTimes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalMajorityActivationTimes.hpp.html\n\
    #pragma once\n#include \"../data-structure/WaveletMatrix.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\n\
    interval_majority_activation_times(int n, const std::vector<int> &events,\n  \
    \                                 const std::vector<std::pair<int, int>> &ranges)\
    \ {\n  if (n < 0) {\n    throw std::invalid_argument(\"negative length\");\n \
    \ }\n  if (n > std::numeric_limits<int>::max() / 2 ||\n      events.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many points or events\");\n  }\n\
    \  int q = int(events.size());\n  std::vector<int> initial(n, q + 1);\n  for (int\
    \ i = 0; i < q; ++i) {\n    int v = events[i];\n    if (v < 0 || v >= n) {\n \
    \     throw std::out_of_range(\"activation index\");\n    }\n    initial[v] =\
    \ std::min(initial[v], i + 1);\n  }\n  WaveletMatrix<int> data(initial);\n  std::vector<int>\
    \ answer;\n  answer.reserve(ranges.size());\n  for (auto [l, r] : ranges) {\n\
    \    if (l < 0 || r < l || r > n) {\n      throw std::out_of_range(\"range\");\n\
    \    }\n    int t = l == r ? q + 1 : data.kth(l, r, (r - l) / 2);\n    answer.push_back(t\
    \ > q ? -1 : t);\n  }\n  return answer;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/WaveletMatrix.hpp
  isVerificationFile: false
  path: daily/algorithm/IntervalMajorityActivationTimes.hpp
  requiredBy:
  - tests/sequence_transforms/range2_31.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalMajorityActivationTimes.hpp
layout: document
title: "\u5404\u533A\u9593\u3067\u904E\u534A\u6570\u306E\u4F4D\u7F6E\u304C\u521D\u3081\
  \u3066\u6709\u52B9\u306B\u306A\u308B\u6642\u70B9"
---

無効な点を順に有効にする操作が与えられる。各半開区間に対し、厳密な過半数が初めて有効になる操作番号を求める。

## API

`eez::daily::interval_majority_activation_times(n,events,ranges)`

1 始まりの操作番号。到達しない区間・空区間は -1。 点番号は 0 始まり。同じ点の再活性化は何も変えない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log N+T)$ 時間、$O(N\log N+Q)$ 空間。$T$ は操作数、$Q$ は区間数。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalMajorityActivationTimes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((interval_majority_activation_times(4,{1,1,3,0},{ {0,4},{1,4},{2,3} })==std::vector<int>{4,3,-1}));
}
~~~

## 成立する理由

各点の初回時刻を並べると、区間の過半数がそろう時刻は、小さい方から過半数個目の値である。未活性を番兵にし Wavelet Matrix の区間順位照会で取り出す。

**関連問題：** [CF1843E](https://codeforces.com/contest/1843/problem/E)
