---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_28.cpp
    title: tests/sequence_transforms/range2_28.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoQuotaSensorCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoQuotaSensorCover.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoQuotaSensorCover.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoQuotaSensorCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoQuotaSensorCover.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct SensorCoverType {\n  int length,\
    \ price, stock;\n};\nstruct SensorCoverResult {\n  std::int64_t cost;\n  int first,\
    \ second;\n};\ninline std::optional<SensorCoverResult>\ntwo_quota_sensor_cover(const\
    \ std::vector<int> &a, SensorCoverType first, SensorCoverType second) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  for (auto s : {first,\
    \ second}) {\n    if (s.length <= 0 || s.price < 0 || s.stock < 0) {\n      throw\
    \ std::invalid_argument(\"invalid sensor\");\n    }\n  }\n  bool flip = first.stock\
    \ > second.stock;\n  if (flip) {\n    std::swap(first, second);\n  }\n  if (first.stock\
    \ > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"inventory\
    \ too large\");\n  }\n  using I = std::int64_t;\n  I inf = I(second.stock) + 1;\n\
    \  std::vector<I> dp(first.stock + 1, inf);\n  dp[0] = 0;\n  for (int L : a) {\n\
    \    if (L < 0) {\n      throw std::invalid_argument(\"negative length\");\n \
    \   }\n    std::vector<I> next(dp.size(), inf);\n    for (int used = 0; used <=\
    \ first.stock; ++used) {\n      if (dp[used] < inf) {\n        int cap = int(std::min<I>(first.stock\
    \ - used, (I(L) + first.length - 1) / first.length));\n        for (int k = 0;\
    \ k <= cap; ++k) {\n          I rem = std::max<I>(0, I(L) - I(k) * first.length);\n\
    \          I need = (rem + second.length - 1) / second.length;\n          next[used\
    \ + k] = std::min(next[used + k], dp[used] + need);\n        }\n      }\n    }\n\
    \    dp.swap(next);\n  }\n  std::optional<SensorCoverResult> best;\n  for (int\
    \ k = 0; k <= first.stock; ++k) {\n    if (dp[k] < inf) {\n      I c = I(k) *\
    \ first.price + dp[k] * second.price;\n      if (!best || c < best->cost) {\n\
    \        int j = int(dp[k]);\n        best = flip ? SensorCoverResult{c, j, k}\
    \ : SensorCoverResult{c, k, j};\n      }\n    }\n  }\n  return best;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoQuotaSensorCover.hpp
  requiredBy:
  - tests/sequence_transforms/range2_28.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoQuotaSensorCover.hpp
layout: document
title: "\u4E8C\u7A2E\u306E\u6709\u9650\u30BB\u30F3\u30B5\u30FC\u3067\u72EC\u7ACB\u306A\
  \u533A\u9593\u3092\u8986\u3046\u6700\u5C11\u8CBB\u7528"
---

覆うべき区間長の列と、長さ・単価・総在庫の決まった二種のセンサーが与えられる。区間をまたぐ流用を許さず、すべてを覆う最少費用を求める。

## API

`eez::daily::two_quota_sensor_cover(lengths,first,second)`

最少費用と各種の使用数を返す。不可能なら nullopt。区間内の超過被覆は許す。 各機種は {長さ,費用,在庫}。長さは正、費用・在庫・各区間長は非負 int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(K+1)^2)$ 時間、$O(K+1)$ 空間（$K$ は小さい方の在庫）。

## 使用例

~~~cpp
#include "daily/algorithm/TwoQuotaSensorCover.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_quota_sensor_cover({3,4},{2,3,2},{3,4,2}); assert(p && p->cost==10);
}
~~~

## 成立する理由

一方の機種の総使用数を固定し、もう一方の最少必要数のみを保存する。区間ごとの一方の配備数を列挙すれば、足りない長さを満たす他方の台数は切り上げで一意に決まる。

**関連問題：** [ABC325F](https://atcoder.jp/contests/abc325/tasks/abc325_f)
