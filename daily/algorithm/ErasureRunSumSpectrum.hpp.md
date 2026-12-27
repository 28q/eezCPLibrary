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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ErasureRunSumSpectrum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ErasureRunSumSpectrum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ErasureRunSumSpectrum.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ErasureRunSumSpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ErasureRunSumSpectrum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> erasure_run_sum_spectrum(const std::vector<int> &a, int\
    \ limit) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (limit\
    \ < 0) {\n    throw std::invalid_argument(\"negative limit\");\n  }\n  if (limit\
    \ > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"limit\
    \ too large\");\n  }\n  int inf = (int)a.size() + 1;\n  std::vector<int> keep(limit\
    \ + 1, inf), del(keep);\n  keep[0] = 0;\n  for (int x : a) {\n    if (x < 0) {\n\
    \      throw std::invalid_argument(\"negative value\");\n    }\n    std::vector<int>\
    \ nk(limit + 1, inf), nd(nk);\n    for (int j = 0; j <= limit; ++j) {\n      nd[j]\
    \ = std::min(del[j], keep[j] + 1);\n      if (x <= limit - j) {\n        nk[j\
    \ + x] = std::min(keep[j], del[j]);\n      }\n    }\n    keep.swap(nk);\n    del.swap(nd);\n\
    \  }\n  for (int j = 0; j <= limit; ++j) {\n    keep[j] = std::min(keep[j], del[j]);\n\
    \    if (keep[j] >= inf) {\n      keep[j] = -1;\n    }\n  }\n  return keep;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ErasureRunSumSpectrum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_28.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ErasureRunSumSpectrum.hpp
layout: document
title: "\u6B8B\u308B\u7DCF\u548C\u3054\u3068\u306E\u6700\u5C11\u9023\u7D9A\u533A\u9593\
  \u524A\u9664\u6570"
---

非負整数列から互いに素な連続区間をいくつか消す。指定上限以下の各総和について、残存要素の和をその値にする最少区間数を求める。

## API

`eez::daily::erasure_run_sum_spectrum(a,limit)`

目標和 $0$ から $S$ までの最少削除区間数。実現不能なら -1。 空列・ゼロ値・全削除に対応する。非負 int の値と上限を扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(S+1))$ 時間、$O(S+1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ErasureRunSumSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=erasure_run_sum_spectrum({1,2,1},4); assert((x==std::vector<int>{1,1,1,1,0}));
}
~~~

## 成立する理由

処理済み末尾が残ったか消えたかを別に持つ。残すと和が増え、消すときは直前まで残していた場合だけ新しい削除区間が一つ増える。

**関連問題：** [ABC275F](https://atcoder.jp/contests/abc275/tasks/abc275_f)
