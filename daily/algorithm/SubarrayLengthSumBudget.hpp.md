---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_33.cpp
    title: tests/sequence_transforms/range2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayLengthSumBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayLengthSumBudget.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubarrayLengthSumBudget.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayLengthSumBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayLengthSumBudget.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::int64_t subarray_length_sum_budget(const std::vector<int> &a, std::int64_t\
    \ threshold) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  int l = 0;\n  I sum = 0, ways = 0;\n  for (int r = 0; r <\
    \ (int)a.size(); ++r) {\n    if (a[r] < 0) {\n      throw std::invalid_argument(\"\
    negative value\");\n    }\n    if (threshold <= 0) {\n      continue;\n    }\n\
    \    sum += a[r];\n    while (l <= r && sum > (threshold - 1) / (r - l + 1)) {\n\
    \      sum -= a[l++];\n    }\n    ways += r - l + 1;\n  }\n  return ways;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubarrayLengthSumBudget.hpp
  requiredBy:
  - tests/sequence_transforms/range2_33.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarrayLengthSumBudget.hpp
layout: document
title: "\u9577\u3055\u3068\u7DCF\u548C\u306E\u7A4D\u304C\u3057\u304D\u3044\u5024\u672A\
  \u6E80\u306E\u533A\u9593\u6570\u3092\u6C42\u3081\u308B"
---

非負整数列の非空連続区間に対し、区間長と区間和の積を得点とする。得点がしきい値未満になる区間の総数を求める。

## API

`eez::daily::subarray_length_sum_budget(a,threshold)`

条件を満たす区間数を int64_t で返す。等号では数えない。 値 0 や非正のしきい値も扱う。得点そのものの積が 64 ビットを超えても比較可能。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayLengthSumBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subarray_length_sum_budget({2,1,4,3,5},10)==6);
}
~~~

## 成立する理由

要素は非負なので左端を固定して伸ばすほど得点は下がらない。右端ごとに条件を満たす最左の左端を二ポインタで進める。積の大小を除算に移し、オーバーフローを避ける。

**関連問題：** [LC2302](https://leetcode.com/problems/count-subarrays-with-score-less-than-k/)
