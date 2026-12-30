---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_63.cpp
    title: tests/sequence_transforms/range2_63.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumInteriorPeaksByRaises.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumInteriorPeaksByRaises.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MaximumInteriorPeaksByRaises.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumInteriorPeaksByRaises.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumInteriorPeaksByRaises.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <utility>\nnamespace\
    \ eez::daily {\nstruct InteriorPeakRaises {\n  std::int64_t cost = 0;\n  std::vector<int>\
    \ peaks;\n  std::vector<std::int64_t> raises;\n};\ninline InteriorPeakRaises maximum_interior_peaks_by_raises(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  using I = std::int64_t;\n  using P = std::pair<int, I>;\n\
    \  std::vector<P> dp(n + 2);\n  std::vector<bool> take(n);\n  auto cost = [&](int\
    \ i) { return std::max<I>(0, 1 + I(std::max(a[i - 1], a[i + 1])) - a[i]); };\n\
    \  for (int i = n - 2; i >= 1; --i) {\n    P t = dp[i + 2];\n    ++t.first;\n\
    \    t.second -= cost(i);\n    if (t > dp[i + 1]) {\n      dp[i] = t;\n      take[i]\
    \ = true;\n    } else {\n      dp[i] = dp[i + 1];\n    }\n  }\n  InteriorPeakRaises\
    \ res;\n  for (int i = 1; i + 1 < n; ++i) {\n    if (take[i]) {\n      res.peaks.push_back(i);\n\
    \      res.raises.push_back(cost(i));\n      res.cost += cost(i);\n      ++i;\n\
    \    }\n  }\n  return res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaximumInteriorPeaksByRaises.hpp
  requiredBy:
  - tests/sequence_transforms/range2_63.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumInteriorPeaksByRaises.hpp
layout: document
title: "\u5358\u4F4D\u52A0\u7B97\u3067\u5C40\u6240\u6700\u5927\u6570\u3092\u6700\u5927\
  \u5316\u3059\u308B\u6700\u5C0F\u7DCF\u52A0\u7B97\u91CF"
---

整数列の任意の位置に1ずつ足せる。両隣より高い内点の個数を最大化し、その中で総加算量が最少となる山と追加量を求める。

## API

`eez::daily::maximum_interior_peaks_by_raises(a)`

cost、山の添字 peaks、対応する加算量 raises。両端は数えない。負値も許す。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumInteriorPeaksByRaises.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(maximum_interior_peaks_by_raises({5,2,1,4,3}).cost==4);
}
~~~

## 成立する理由

隣り合う二点はともに山にできず、選んだ山に必要な加算量は元の両隣だけで決まる。個数最大、次に費用最小の二基準でパス上の非隣接選択を解けばよい。

**関連問題：** [LC3891](https://leetcode.com/problems/minimum-increase-to-maximize-special-indices/)
