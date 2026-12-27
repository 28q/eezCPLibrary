---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_35.cpp
    title: tests/sequence_transforms/range2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctAdjacentSumOutcomes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctAdjacentSumOutcomes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistinctAdjacentSumOutcomes.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctAdjacentSumOutcomes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctAdjacentSumOutcomes.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline int distinct_adjacent_sum_outcomes(const std::vector<int>\
    \ &a, int mod = 998244353) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\");\n  }\n  using\
    \ I = std::int64_t;\n  I s = 0;\n  int count = 1 % mod;\n  std::map<I, int> last;\n\
    \  for (int i = 0; i + 1 < (int)a.size(); ++i) {\n    s += a[i];\n    int &old\
    \ = last[s];\n    int next = int((I(2) * count - old + mod) % mod);\n    old =\
    \ count;\n    count = next;\n  }\n  return count;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctAdjacentSumOutcomes.hpp
  requiredBy:
  - tests/sequence_transforms/range2_35.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctAdjacentSumOutcomes.hpp
layout: document
title: "\u96A3\u63A5\u548C\u3078\u306E\u4F75\u5408\u3067\u5F97\u3089\u308C\u308B\u7570\
  \u306A\u308B\u7D50\u679C\u5217\u3092\u6570\u3048\u308B"
---

整数列の隣接する二要素をその和に置き換える操作を任意回行う。操作順ではなく、結果に残る整数列の種類数を求める。

## API

`eez::daily::distinct_adjacent_sum_outcomes(a,mod)`

指定した正の法で結果列の個数を返す。空列の結果は空列の一通り。 値 0 や負値を許す。異なる区切りでも区間和が同じ列になれば一つに数える。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctAdjacentSumOutcomes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(distinct_adjacent_sum_outcomes({1,0,-1},100)==3);
}
~~~

## 成立する理由

結果列は連続ブロックの和である。最終総和を除く結果の累積和は、元の内部境界の累積和から選んだ部分列に一致する。元の累積和が重複するときの二重計上は、その値の前回追加分を引いて除く。

**関連問題：** [ABC230F](https://atcoder.jp/contests/abc230/tasks/abc230_f)
