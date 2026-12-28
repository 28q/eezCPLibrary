---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_59.cpp
    title: tests/sequence_transforms/range2_59.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctDivisibilityBudgetWindows.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctDivisibilityBudgetWindows.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistinctDivisibilityBudgetWindows.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctDivisibilityBudgetWindows.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctDivisibilityBudgetWindows.hpp.html\n\
    #pragma once\n#include \"../string/SuffixIndex.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ distinct_divisibility_budget_windows(const std::vector<int> &a, int k, int p)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0 || p <= 0) {\n    throw std::invalid_argument(\"invalid budget or divisor\"\
    );\n  }\n  const int n = int(a.size());\n  if (!n) {\n    return 0;\n  }\n  std::vector<int>\
    \ width(n);\n  int r = 0, used = 0;\n  for (int l = 0; l < n; ++l) {\n    while\
    \ (r < n && used + (a[r] % p == 0) <= k) {\n      used += a[r++] % p == 0;\n \
    \   }\n    width[l] = r - l;\n    if (r > l) {\n      used -= a[l] % p == 0;\n\
    \    } else {\n      ++r;\n    }\n  }\n  SuffixIndex idx{std::span<const int>(a)};\n\
    \  auto sa = idx.suffix_array();\n  auto lcp = idx.adjacent_lcp();\n  std::int64_t\
    \ ans = 0;\n  for (int j = 0; j < n; ++j) {\n    ans += std::max(0, width[sa[j]]\
    \ - (j ? lcp[j - 1] : 0));\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/algorithm/DistinctDivisibilityBudgetWindows.hpp
  requiredBy:
  - tests/sequence_transforms/range2_59.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctDivisibilityBudgetWindows.hpp
layout: document
title: "\u500D\u6570\u306E\u500B\u6570\u304C\u5236\u9650\u5185\u306B\u3042\u308B\u7570\
  \u306A\u308B\u9023\u7D9A\u5024\u5217\u3092\u6570\u3048\u308B"
---

整数列、正の除数 $P$ と個数上限 $K$ に対し、$P$ の倍数を高々 $K$ 個含む非空連続部分列を値列の重複を除いて数える。

## API

`eez::daily::distinct_divisibility_budget_windows(a,k,p)`

位置列ではなく、等しい整数の並びを1種類とした個数。 負の入力値・0を許す。$P>0, K\ge0$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N+B\log(B+1))$ 空間（$B=\lceil N/64\rceil$ は接尾辞索引のブロック数）。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctDivisibilityBudgetWindows.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(distinct_divisibility_budget_windows({2,3,3,2,2},2,2)==11);
}
~~~

## 成立する理由

各始点の許容最大幅を二点法で得る。接尾辞辞書順で、直前の接尾辞との LCP 以下の長さは既出である。倍数制限は値列のみに依存するため、既出語の許容性も一致する。

**関連問題：** [LC2261](https://leetcode.com/problems/k-divisible-elements-subarrays/)
