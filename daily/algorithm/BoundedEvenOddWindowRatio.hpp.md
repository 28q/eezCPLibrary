---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_62.cpp
    title: tests/sequence_transforms/range2_62.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedEvenOddWindowRatio.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedEvenOddWindowRatio.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BoundedEvenOddWindowRatio.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedEvenOddWindowRatio.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedEvenOddWindowRatio.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\nnamespace eez::daily {\n\
    inline std::vector<int> bounded_even_odd_window_ratio(const std::vector<int> &a,\
    \ int numer,\n                                                      int denom)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (numer\
    \ < 0 || denom <= 0) {\n    throw std::invalid_argument(\"invalid ratio\");\n\
    \  }\n  int n = int(a.size());\n  std::vector<std::int64_t> p(n + 1);\n  for (int\
    \ i = 0; i < n; ++i) {\n    p[i + 1] = p[i] + (a[i] % 2 ? -std::int64_t(numer)\
    \ : denom);\n  }\n  auto x = p;\n  std::sort(x.begin(), x.end());\n  x.erase(std::unique(x.begin(),\
    \ x.end()), x.end());\n  std::vector<int> f(x.size() + 1), out(n);\n  for (int\
    \ i = 0; i <= n; ++i) {\n    int r = int(std::lower_bound(x.begin(), x.end(),\
    \ p[i]) - x.begin()) + 1;\n    int less = 0;\n    for (int j = r - 1; j; j -=\
    \ j & -j) {\n      less += f[j];\n    }\n    if (i) {\n      out[i - 1] = i -\
    \ less;\n    }\n    for (std::size_t j = r; j < f.size(); j += j & -j) {\n   \
    \   ++f[j];\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoundedEvenOddWindowRatio.hpp
  requiredBy:
  - tests/sequence_transforms/range2_62.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedEvenOddWindowRatio.hpp
layout: document
title: "\u5076\u6570\u3068\u5947\u6570\u306E\u500B\u6570\u6BD4\u304C\u6307\u5B9A\u5206\
  \u6570\u4EE5\u4E0B\u306E\u533A\u9593\u3092\u6570\u3048\u308B"
---

整数列のうち奇数を一つ以上含み、偶数個数と奇数個数の比が $A/B$ 以下となる非空区間を求める。

## API

`eez::daily::bounded_even_odd_window_ratio(a,numer,denom)`

各右端で終わる該当区間数。A は非負、B は正。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BoundedEvenOddWindowRatio.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(bounded_even_odd_window_ratio({2,2,2},1,1)==std::vector<int>(3));
}
~~~

## 成立する理由

偶数に B、奇数に −A を与えると区間和が0以下という条件になる。奇数なしの非空区間は正なので含まれない。累積値間の大小関係を座圧 Fenwick 木で数える。

**関連問題：** [LC4013](https://leetcode.com/problems/count-subarrays-with-even-odd-ratio-ii/)
