---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_51.cpp
    title: tests/sequence_transforms/range2_51.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NestedRootChoiceCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedRootChoiceCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NestedRootChoiceCounts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedRootChoiceCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NestedRootChoiceCounts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nclass NestedRootChoiceCounts {\n  using U = std::uint64_t;\n \
    \ U limit;\n  std::vector<U> pref;\n  static U root(U x) {\n    if (!x) {\n  \
    \    return 0;\n    }\n    U r = static_cast<U>(std::sqrt(static_cast<long double>(x)));\n\
    \    while (r > x / r) {\n      --r;\n    }\n    while (r + 1 <= x / (r + 1))\
    \ {\n      ++r;\n    }\n    return r;\n  }\n\npublic:\n  explicit NestedRootChoiceCounts(U\
    \ bound) : limit(bound) {\n    U n = root(root(bound));\n    pref.resize(n + 1);\n\
    \    if (n) {\n      pref[1] = 1;\n    }\n    for (U i = 2; i <= n; ++i) {\n \
    \     pref[i] = pref[i - 1] + pref[root(i)];\n    }\n  }\n  U count(U x) const\
    \ {\n    if (!x || x > limit) {\n      throw std::out_of_range(\"outside positive\
    \ precomputed domain\");\n    }\n    U m = root(x), e = root(m), ans = 0;\n  \
    \  for (U t = 1; t <= e; ++t) {\n      U hi = std::min(m, (t + 1) * (t + 1) -\
    \ 1), length = hi - t * t + 1;\n      if (pref[t] > (std::numeric_limits<U>::max()\
    \ - ans) / length) {\n        throw std::overflow_error(\"count too large\");\n\
    \      }\n      ans += pref[t] * length;\n    }\n    return ans;\n  }\n};\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NestedRootChoiceCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_51.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NestedRootChoiceCounts.hpp
layout: document
title: "\u76F4\u524D\u5024\u306E\u5E73\u65B9\u6839\u4EE5\u4E0B\u3092\u9078\u3073\u7D9A\
  \u3051\u308B\u5217\u306E\u500B\u6570\u3092\u6C42\u3081\u308B"
---

正整数 $X$ から始め、現在値 $y$ に対して $1\le z\le\lfloor\sqrt y\rfloor$ を選んで次項にする。以後ずっと 1 になるまでの異なる選択列数を、複数の開始値で求める。

## API

`eez::daily::NestedRootChoiceCounts(max_x)`

count(x) は厳密な uint64_t 個数。1 の後の強制遷移は選び方を増やさない。 $1\le x\le max\_x$。答えが uint64_t を超えると overflow_error。整数平方根は浮動小数点近似後に整数除算で補正する。

**計算量：** 構築 $O(M^{1/4})$ 時間・空間、各問 $O(X^{1/4})$ 時間（$M=max\_x$、64 ビット整数）。

## 使用例

~~~cpp
#include "daily/algorithm/NestedRootChoiceCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    NestedRootChoiceCounts q(100); assert(q.count(16)==5 && q.count(1)==1);
}
~~~

## 成立する理由

$f(1)=1$、$f(x)=\sum_{z\le\sqrt x}f(z)$。各 $f(z)$ は $\lfloor\sqrt z\rfloor$ が等しい区間で一定なので、その区間長と事前計算した累積和の積を足す。

**関連問題：** [ABC243G](https://atcoder.jp/contests/abc243/tasks/abc243_g)
