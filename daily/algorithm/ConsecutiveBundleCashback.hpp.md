---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_24.cpp
    title: tests/sequence_transforms/range2_24.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveBundleCashback.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveBundleCashback.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ConsecutiveBundleCashback.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveBundleCashback.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveBundleCashback.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <deque>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ConsecutiveCashbackPlan {\n  std::int64_t cost = 0;\n \
    \ std::vector<int> starts;\n};\ninline ConsecutiveCashbackPlan consecutive_bundle_cashback(const\
    \ std::vector<int> &a, int c) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (c <=\
    \ 0) {\n    throw std::invalid_argument(\"invalid bundle size\");\n  }\n  int\
    \ n = (int)a.size();\n  std::vector<std::int64_t> back(n + 1);\n  std::vector<bool>\
    \ choose(n + 1);\n  std::deque<int> q;\n  ConsecutiveCashbackPlan out;\n  for\
    \ (int i = 0; i < n; ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    negative price\");\n    }\n    out.cost += a[i];\n    while (!q.empty() && q.front()\
    \ <= i - c) {\n      q.pop_front();\n    }\n    while (!q.empty() && a[q.back()]\
    \ >= a[i]) {\n      q.pop_back();\n    }\n    q.push_back(i);\n    back[i + 1]\
    \ = back[i];\n    if (i + 1 >= c && back[i + 1 - c] + a[q.front()] > back[i +\
    \ 1]) {\n      back[i + 1] = back[i + 1 - c] + a[q.front()];\n      choose[i +\
    \ 1] = true;\n    }\n  }\n  out.cost -= back[n];\n  for (int r = n; r > 0;) {\n\
    \    if (choose[r]) {\n      r -= c;\n      out.starts.push_back(r);\n    } else\
    \ {\n      --r;\n    }\n  }\n  std::reverse(out.starts.begin(), out.starts.end());\n\
    \  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ConsecutiveBundleCashback.hpp
  requiredBy:
  - tests/sequence_transforms/range2_24.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConsecutiveBundleCashback.hpp
layout: document
title: "\u4E26\u3073\u9806\u56FA\u5B9A\u306E\u8CB7\u7269\u3092\u5206\u3051\u3066\u6700\
  \u5B89\u54C1\u306E\u9084\u5143\u3092\u6700\u5927\u5316\u3059\u308B"
---

順番を変えず連続する購入会計に分ける。一会計の $s$ 品のうち安い方から $\lfloor s/C\rfloor$ 品が無料になる。全品の最少支払額を求める。

## API

`eez::daily::consecutive_bundle_cashback(prices,c)`

最小支払額と、一品ずつ無料にできる長さ $C$ の会計開始位置。ほかの品は個別会計でよい。 各価格は非負、$C$ は正。自由に品を組み替えるまとめ買いとは異なる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ConsecutiveBundleCashback.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=consecutive_bundle_cashback({3,1,6,5,2},2); assert(p.cost==11);
}
~~~

## 成立する理由

長い会計は、長さ $C$ の区間と端数に分けられる。各区間の最安品の和は元会計全体の同数の最安品の和以上なので、損はしない。固定窓の最小値を両端キューで算出し、重ならない窓の還元額を DP で最大化する。

**関連問題：** [CF940E](https://codeforces.com/contest/940/problem/E)
