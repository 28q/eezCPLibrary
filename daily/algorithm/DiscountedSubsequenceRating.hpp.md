---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_39.cpp
    title: tests/sequence_transforms/range2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiscountedSubsequenceRating.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiscountedSubsequenceRating.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DiscountedSubsequenceRating.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiscountedSubsequenceRating.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DiscountedSubsequenceRating.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct DiscountedSubsequenceRating {\n  long double rating;\n  int count;\n};\n\
    inline DiscountedSubsequenceRating discounted_subsequence_rating(const std::vector<int>\
    \ &a,\n                                                                 long double\
    \ decay = 0.9L,\n                                                            \
    \     long double penalty = 1200.L) {\n  if (a.empty() || !(decay >= 0 && decay\
    \ <= 1 && penalty >= 0 && penalty <= 1e12L)) {\n    throw std::invalid_argument(\"\
    invalid rating rule\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many ratings\");\n  }\n  int n =\
    \ int(a.size()), seen = 0;\n  std::vector<long double> v(n + 1, -std::numeric_limits<long\
    \ double>::infinity());\n  v[0] = 0;\n  for (int x : a) {\n    ++seen;\n    for\
    \ (int k = seen; k > 0; --k) {\n      v[k] = std::max(v[k], decay * v[k - 1] +\
    \ x);\n    }\n  }\n  DiscountedSubsequenceRating q{-std::numeric_limits<long double>::infinity(),\
    \ 0};\n  long double denom = 0;\n  for (int k = 1; k <= n; ++k) {\n    denom =\
    \ decay * denom + 1;\n    long double s = v[k] / denom - penalty / std::sqrt((long\
    \ double)k);\n    if (s > q.rating) {\n      q = {s, k};\n    }\n  }\n  return\
    \ q;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiscountedSubsequenceRating.hpp
  requiredBy:
  - tests/sequence_transforms/range2_39.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiscountedSubsequenceRating.hpp
layout: document
title: "\u6642\u9593\u6E1B\u8870\u3068\u53C2\u52A0\u6570\u88DC\u6B63\u3092\u6301\u3064\
  \u90E8\u5206\u5217\u30B9\u30B3\u30A2\u3092\u6700\u5927\u5316\u3059\u308B"
---

時系列の成績から順序を保って一つ以上を選ぶ。新しい成績ほど重い幾何減衰の加重平均から、選択数 $k$ による $P/\sqrt{k}$ を引いた最大スコアを求める。

## API

`eez::daily::discounted_subsequence_rating(values,decay=0.9L,penalty=1200.L)`

最適スコアと選択数を返す。全項が負でも空列は選べない。 非空 int 列、有限 $0\le d\le1$ および $0\le P\le10^{12}$。浮動小数点同値では先に走査する小さい $k$ を残す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DiscountedSubsequenceRating.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=discounted_subsequence_rating({100}); assert(q.count==1 && q.rating==-1100);
}
~~~

## 成立する理由

選択数 $k$ を固定すると分母と補正は一定。次の値 $v$ を加える操作は分子を $dS+v$ にする単調写像なので、各個数では最大分子だけ保持すればよい。

**関連問題：** [ABC327E](https://atcoder.jp/contests/abc327/tasks/abc327_e)
