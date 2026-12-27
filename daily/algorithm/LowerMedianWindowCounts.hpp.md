---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_52.cpp
    title: tests/sequence_transforms/range2_52.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LowerMedianWindowCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LowerMedianWindowCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LowerMedianWindowCounts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LowerMedianWindowCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LowerMedianWindowCounts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> lower_median_window_counts(const std::vector<int> &a,\
    \ int target) {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 4)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  std::vector<int> out(n);\n  auto pass = [&](bool strict) {\n\
    \    std::vector<int> freq(2 * n + 3);\n    int p = n + 1, smaller = 0;\n    freq[p]\
    \ = 1;\n    for (int i = 0; i < n; ++i) {\n      bool positive = strict ? a[i]\
    \ > target : a[i] >= target;\n      if (positive) {\n        smaller += freq[p];\n\
    \        ++p;\n      } else {\n        --p;\n        smaller -= freq[p];\n   \
    \   }\n      out[i] += strict ? -smaller : smaller;\n      ++freq[p];\n    }\n\
    \  };\n  pass(false);\n  pass(true);\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LowerMedianWindowCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_52.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LowerMedianWindowCounts.hpp
layout: document
title: "\u4E0B\u5074\u4E2D\u592E\u5024\u304C\u6307\u5B9A\u5024\u306E\u9023\u7D9A\u533A\
  \u9593\u3092\u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
---

整数列と値 $v$ に対して、各右端で終わる連続区間のうち、下側中央値が $v$ のものを数える。

## API

`eez::daily::lower_median_window_counts(a,v)`

出力 [r] は右端 r を含む区間数。偶数長では中央の小さい方を選ぶ。 値の重複と不在を許す。長さは $N\le\lfloor\mathrm{INT\_MAX}/4\rfloor$。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/LowerMedianWindowCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=lower_median_window_counts({1,2,2},2); assert((v==std::vector<int>{0,1,3}));
}
~~~

## 成立する理由

各項をしきい値以上なら +1、それ以外なら -1 とする。下側中央値がしきい値以上となるのは区間和が正の場合に限る。接頭和が一つ変動するたびに、それ未満の累積度数を定数時間で更新し、しきい値以上・超の差を取る。

**関連問題：** [LC2488](https://leetcode.com/problems/count-subarrays-with-median-k/)
