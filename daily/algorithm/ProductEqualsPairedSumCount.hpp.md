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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ProductEqualsPairedSumCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProductEqualsPairedSumCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ProductEqualsPairedSumCount.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProductEqualsPairedSumCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProductEqualsPairedSumCount.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::int64_t product_equals_paired_sum_count(const std::vector<std::pair<int,\
    \ int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  int n = (int)a.size();\n  for (auto [x, y] : a) {\n    if\
    \ (x <= 0 || y <= 0 || y > n) {\n      throw std::invalid_argument(\"invalid pair\
    \ components\");\n    }\n  }\n  I pairs = 0;\n  std::vector<int> freq(n + 1);\n\
    \  for (int x = 1; x <= 2 * n / x; ++x) {\n    std::fill(freq.begin(), freq.end(),\
    \ 0);\n    bool present = false;\n    for (auto [p, b] : a) {\n      if (p ==\
    \ x) {\n        present = true;\n        int other = x * x - b;\n        if (other\
    \ > 0 && other <= n) {\n          pairs += freq[other];\n        }\n        ++freq[b];\n\
    \      }\n    }\n    if (!present) {\n      continue;\n    }\n    for (auto [p,\
    \ b] : a) {\n      if (p > x) {\n        I other = I(x) * p - b;\n        if (other\
    \ > 0 && other <= n) {\n          pairs += freq[static_cast<std::size_t>(other)];\n\
    \        }\n      }\n    }\n  }\n  return pairs;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ProductEqualsPairedSumCount.hpp
  requiredBy:
  - tests/sequence_transforms/range2_32.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ProductEqualsPairedSumCount.hpp
layout: document
title: "\u7D44\u306E\u7B2C\u4E00\u6210\u5206\u306E\u7A4D\u304C\u7B2C\u4E8C\u6210\u5206\
  \u306E\u548C\u306B\u306A\u308B\u30DA\u30A2\u6570"
---

正整数の組列 $(a_i,b_i)$ に対して、$i<j$ かつ $a_i a_j=b_i+b_j$ を満たす添字対の総数を求める。

## API

`eez::daily::product_equals_paired_sum_count(pairs)`

添字ペアの個数を int64_t で返す。$b_i=i+1$ とすれば Pleasant Pairs も扱える。 第二成分は 1 以上 $N$ 以下。第一成分は任意の正の int。等しい組の出現も別の添字として数える。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\sqrt N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ProductEqualsPairedSumCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(product_equals_paired_sum_count({ {1,1},{3,2},{2,1} })==2);
}
~~~

## 成立する理由

右辺が $2N$ 以下なので小さい方の第一成分 $x$ は $\sqrt{2N}$ 以下。$x$ を固定して第二成分の個数を記録し、もう一方の $a_j x-b_j$ を一回照会する。同じ $x$ の組は過去の添字だけを数える。

**関連問題：** [CF1830B](https://codeforces.com/contest/1830/problem/B)
