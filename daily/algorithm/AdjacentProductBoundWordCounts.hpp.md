---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_41.cpp
    title: tests/sequence_transforms/range2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentProductBoundWordCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentProductBoundWordCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AdjacentProductBoundWordCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentProductBoundWordCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentProductBoundWordCounts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline int adjacent_product_bound_word_counts(std::int64_t\
    \ n, int k, int mod = 1000000007) {\n  using I = std::int64_t;\n  if (n < 1 ||\
    \ n > 10000000000LL || k < 0 || mod <= 0) {\n    throw std::invalid_argument(\"\
    invalid adjacent-product parameters\");\n  }\n  if (k == 0) {\n    return 1 %\
    \ mod;\n  }\n  std::vector<I> right, width;\n  for (I l = 1; l <= n;) {\n    I\
    \ r = n / (n / l);\n    right.push_back(r);\n    width.push_back((r - l + 1) %\
    \ mod);\n    l = r + 1;\n  }\n  int d = int(right.size());\n  std::vector<int>\
    \ end(d), v(d, 1 % mod), pre(d + 1);\n  for (int i = 0; i < d; ++i) {\n    end[i]\
    \ = int(std::lower_bound(right.begin(), right.end(), n / right[i]) - right.begin())\
    \ + 1;\n  }\n  for (int step = 1; step < k; ++step) {\n    for (int i = 0; i <\
    \ d; ++i) {\n      pre[i + 1] = int((pre[i] + v[i] * width[i]) % mod);\n    }\n\
    \    for (int i = 0; i < d; ++i) {\n      v[i] = pre[end[i]];\n    }\n  }\n  I\
    \ total = 0;\n  for (int i = 0; i < d; ++i) {\n    total = (total + v[i] * width[i])\
    \ % mod;\n  }\n  return int(total);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdjacentProductBoundWordCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_41.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentProductBoundWordCounts.hpp
layout: document
title: "\u96A3\u63A5\u7A4D\u306B\u4E0A\u9650\u306E\u3042\u308B\u6B63\u6574\u6570\u5217\
  \u3092\u6570\u3048\u308B"
---

各項を $1$ から $N$ の間で取る。隣り合う二項の積がすべて $N$ 以下となる長さ $K$ の列の個数を求める。

## API

`eez::daily::adjacent_product_bound_word_counts(n,k,mod=1000000007)`

指定法で列数を返す。長さ 0 は空列一つ。 $1\le N\le10^{10}$、$K\ge0$、法は正 int。

**計算量：** $D=O(\sqrt N)$ 個の商区間を用い、$O(D\log D+KD)$ 時間、$O(D)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentProductBoundWordCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(adjacent_product_bound_word_counts(3,2)==5);
}
~~~

## 成立する理由

末尾が $v$ のとき直前は $\lfloor N/v\rfloor$ 以下でよい。商が同じ $v$ は以降の個数が等しいのでまとめ、区間長を掛けた累積和で遷移する。

**関連問題：** [ABC132F](https://atcoder.jp/contests/abc132/tasks/abc132_f)
