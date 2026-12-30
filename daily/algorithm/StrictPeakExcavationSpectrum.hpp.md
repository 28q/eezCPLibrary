---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_26.cpp
    title: tests/sequence_transforms/range2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrictPeakExcavationSpectrum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictPeakExcavationSpectrum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StrictPeakExcavationSpectrum.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictPeakExcavationSpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictPeakExcavationSpectrum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::int64_t> strict_peak_excavation_spectrum(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  const int n = (int)a.size();\n  const I inf = std::numeric_limits<I>::max();\n\
    \  std::vector<I> old(n, inf), next(n, inf), out{0};\n  auto left = [&](int i)\
    \ { return i ? std::max<I>(0, static_cast<I>(a[i - 1]) - a[i] + 1) : 0; };\n \
    \ auto right = [&](int i) {\n    return i + 1 < n ? std::max<I>(0, static_cast<I>(a[i\
    \ + 1]) - a[i] + 1) : 0;\n  };\n  for (int k = 1; k <= (n + 1) / 2; ++k) {\n \
    \   std::fill(next.begin(), next.end(), inf);\n    I bestfar = inf;\n    for (int\
    \ i = 0; i < n; ++i) {\n      if (k == 1) {\n        next[i] = left(i) + right(i);\n\
    \        continue;\n      }\n      if (i >= 3) {\n        bestfar = std::min(bestfar,\
    \ old[i - 3]);\n      }\n      if (bestfar != inf) {\n        next[i] = bestfar\
    \ + left(i) + right(i);\n      }\n      if (i >= 2 && old[i - 2] != inf) {\n \
    \       I shared = std::min<I>(a[i - 1], static_cast<I>(a[i - 2]) - 1);\n    \
    \    next[i] = std::min(next[i], old[i - 2] + std::max<I>(0, shared - a[i] + 1)\
    \ + right(i));\n      }\n    }\n    out.push_back(*std::min_element(next.begin(),\
    \ next.end()));\n    old.swap(next);\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrictPeakExcavationSpectrum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_26.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrictPeakExcavationSpectrum.hpp
layout: document
title: "\u5C40\u6240\u6700\u5927\u3092 k \u500B\u4EE5\u4E0A\u4F5C\u308B\u6700\u5C0F\
  \u5358\u4F4D\u6E1B\u7B97\u56DE\u6570\uFF08\u5168 k\uFF09"
---

整数列の任意の要素を1ずつ減らせる。存在する左右隣接要素のすべてより真に大きい位置を少なくとも k 個作る最少回数を、全ての可能な k に対して求める。

## API

`eez::daily::strict_peak_excavation_spectrum(a)`

$k=0$ から $\lceil N/2\rceil$ までの最少掘削量。両端は片隣だけを比較。 入力は任意の int。減算後の高さは負の値も許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/StrictPeakExcavationSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=strict_peak_excavation_spectrum({1,1,1}); assert((v==std::vector<std::int64_t>{0,1,1}));
}
~~~

## 成立する理由

指定した山自身を掘る必要はない。隣り合う山は選べず、二つの山の費用が重なるのは二位置だけ離れて間の谷を共有する場合に限る。直前の山が二つ左の場合と、それより左の最良値を分けて計算する。

**関連問題：** [CF1012C](https://codeforces.com/contest/1012/problem/C)
