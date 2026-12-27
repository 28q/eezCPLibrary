---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_29.cpp
    title: tests/sequence_transforms/range2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixCappedIncreasingQueries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixCappedIncreasingQueries.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PrefixCappedIncreasingQueries.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixCappedIncreasingQueries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixCappedIncreasingQueries.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int>\nprefix_capped_increasing_queries(const\
    \ std::vector<int> &a,\n                                 const std::vector<std::pair<int,\
    \ int>> &queries) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (queries.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many queries\");\n  }\n  int n = (int)a.size();\n  std::vector<std::vector<int>>\
    \ bucket(n + 1);\n  for (int i = 0; i < (int)queries.size(); ++i) {\n    int r\
    \ = queries[i].first;\n    if (r < 0 || r > n) {\n      throw std::out_of_range(\"\
    prefix length\");\n    }\n    bucket[r].push_back(i);\n  }\n  std::vector<int>\
    \ tail, out(queries.size());\n  for (int i = 0; i <= n; ++i) {\n    if (i) {\n\
    \      int x = a[i - 1];\n      auto it = std::lower_bound(tail.begin(), tail.end(),\
    \ x);\n      if (it == tail.end()) {\n        tail.push_back(x);\n      } else\
    \ {\n        *it = x;\n      }\n    }\n    for (int j : bucket[i]) {\n      out[j]\
    \ = int(std::upper_bound(tail.begin(), tail.end(), queries[j].second) - tail.begin());\n\
    \    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrefixCappedIncreasingQueries.hpp
  requiredBy:
  - tests/sequence_transforms/range2_29.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixCappedIncreasingQueries.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u3068\u5024\u4E0A\u9650\u3054\u3068\u306E\u6700\u9577\u5897\
  \u52A0\u90E8\u5206\u5217"
---

整数列と複数の問い合わせ $(r,x)$ が与えられる。長さ $r$ の接頭辞から、値が $x$ 以下の項だけを選ぶ狭義増加部分列の最大長を求める。

## API

`eez::daily::prefix_capped_increasing_queries(a,queries)`

問い合わせ順の長さを返す。許される項がなければ 0。 $r$ は 0 以上 $N$ 以下。値と上限は任意の int。厳密増加なので同値は続けない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log N)$ 時間、$O(N+Q)$ 空間（空の列の照会は $O(Q)$）。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixCappedIncreasingQueries.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((prefix_capped_increasing_queries({3,1,4,2},{ {2,2},{4,2} })==std::vector<int>{1,2}));
}
~~~

## 成立する理由

各長さで実現できる最小末尾値を patience sorting で保つ。末尾値は長さとともに単調増加であり、増加列では末尾が上限以下なら他の全項も上限以下。問い合わせを接頭辞長でバケット分けすれば、その場の上限探索で答えられる。

**関連問題：** [ABC393F](https://atcoder.jp/contests/abc393/tasks/abc393_f)
