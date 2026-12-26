---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_19.cpp
    title: tests/sequence_transforms/range2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMaximumAgreementTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixMaximumAgreementTotal.hpp
  bundledCode: "#line 2 \"daily/algorithm/PrefixMaximumAgreementTotal.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixMaximumAgreementTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMaximumAgreementTotal.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct PrefixMaximumAgreement\
    \ {\n  std::int64_t total = 0;\n  std::vector<std::int64_t> contribution;\n};\n\
    inline PrefixMaximumAgreement prefix_maximum_agreement_total(const std::vector<int>\
    \ &a,\n                                                             const std::vector<int>\
    \ &b) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != b.size()) {\n    throw std::invalid_argument(\"length mismatch\");\n  }\n\
    \  const int n = static_cast<int>(a.size());\n  std::vector<int> st;\n  PrefixMaximumAgreement\
    \ result;\n  for (int i = 0; i < n; ++i) {\n    int starts = i + 1;\n    if (a[i]\
    \ != b[i]) {\n      int target = std::max(a[i], b[i]);\n      auto it = std::partition_point(st.begin(),\
    \ st.end(), [&](int j) { return a[j] >= target; });\n      starts = it == st.begin()\
    \ ? 0 : *(it - 1) + 1;\n    }\n    auto c = static_cast<std::int64_t>(starts)\
    \ * (n - i);\n    if (c > std::numeric_limits<std::int64_t>::max() - result.total)\
    \ {\n      throw std::overflow_error(\"agreement total\");\n    }\n    result.total\
    \ += c;\n    result.contribution.push_back(c);\n    while (!st.empty() && a[st.back()]\
    \ <= a[i]) {\n      st.pop_back();\n    }\n    st.push_back(i);\n  }\n  return\
    \ result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixMaximumAgreementTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMaximumAgreementTotal.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct PrefixMaximumAgreement\
    \ {\n  std::int64_t total = 0;\n  std::vector<std::int64_t> contribution;\n};\n\
    inline PrefixMaximumAgreement prefix_maximum_agreement_total(const std::vector<int>\
    \ &a,\n                                                             const std::vector<int>\
    \ &b) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != b.size()) {\n    throw std::invalid_argument(\"length mismatch\");\n  }\n\
    \  const int n = static_cast<int>(a.size());\n  std::vector<int> st;\n  PrefixMaximumAgreement\
    \ result;\n  for (int i = 0; i < n; ++i) {\n    int starts = i + 1;\n    if (a[i]\
    \ != b[i]) {\n      int target = std::max(a[i], b[i]);\n      auto it = std::partition_point(st.begin(),\
    \ st.end(), [&](int j) { return a[j] >= target; });\n      starts = it == st.begin()\
    \ ? 0 : *(it - 1) + 1;\n    }\n    auto c = static_cast<std::int64_t>(starts)\
    \ * (n - i);\n    if (c > std::numeric_limits<std::int64_t>::max() - result.total)\
    \ {\n      throw std::overflow_error(\"agreement total\");\n    }\n    result.total\
    \ += c;\n    result.contribution.push_back(c);\n    while (!st.empty() && a[st.back()]\
    \ <= a[i]) {\n      st.pop_back();\n    }\n    st.push_back(i);\n  }\n  return\
    \ result;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrefixMaximumAgreementTotal.hpp
  requiredBy:
  - tests/sequence_transforms/range2_19.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixMaximumAgreementTotal.hpp
layout: document
title: "\u533A\u9593\u3054\u3068\u306E\u63A5\u982D\u6700\u5927\u3092\u4FDD\u3063\u3066\
  \u5225\u5217\u3068\u306E\u4E00\u81F4\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
---

同長の列 $A,B$ がある。任意の区間について、その区間内の全ての接頭最大を $A$ と同じに保つ列のうち、$B$ との位置一致数を最大にする。全区間の最大一致数の和を求める。

## API

`eez::daily::prefix_maximum_agreement_total(a,b)`

合計と、各位置が一致に寄与できる区間数。合計が int64_t に入らないと overflow_error。 値は符号付き int。区間内では元の列にない値も選べる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixMaximumAgreementTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=prefix_maximum_agreement_total({3,1},{3,2}); assert(q.total==3);
}
~~~

## 成立する理由

$A_i=B_i$ なら位置 $i$ を含む全区間で一致可能。それ以外では、直前までに $\max(A_i,B_i)$ 以上が現れたときだけ $B_i$ を置ける。支配された過去位置を除いた単調スタックから、その値以上の最も近い左位置を二分して数える。

**関連問題：** [CF2137F](https://codeforces.com/contest/2137/problem/F)
