---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_11.cpp
    title: tests/sequence_transforms/range2_11.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrideMonotoneReplacements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrideMonotoneReplacements.hpp
  bundledCode: "#line 2 \"daily/algorithm/StrideMonotoneReplacements.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrideMonotoneReplacements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrideMonotoneReplacements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct StrideRepair {\n  int changed;\n\
    \  std::vector<int> values;\n};\ninline StrideRepair stride_monotone_replacements(const\
    \ std::vector<int> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <=\
    \ 0) {\n    throw std::invalid_argument(\"nonpositive stride\");\n  }\n  int n\
    \ = (int)a.size();\n  auto result = a;\n  int kept = 0;\n  for (int s = 0; s <\
    \ std::min(k, n); ++s) {\n    std::vector<int> ix, tops, ends, prev;\n    int\
    \ len = (n - 1 - s) / k + 1;\n    for (int j = 0; j < len; ++j) {\n      int i\
    \ = s + j * k;\n      ix.push_back(i);\n      int p = (int)(std::upper_bound(tops.begin(),\
    \ tops.end(), a[i]) - tops.begin());\n      prev.push_back(p ? ends[p - 1] : -1);\n\
    \      if (p == (int)tops.size()) {\n        tops.push_back(a[i]);\n        ends.push_back(j);\n\
    \      } else {\n        tops[p] = a[i];\n        ends[p] = j;\n      }\n    }\n\
    \    std::vector<int> keep;\n    for (int j = ends.back(); j >= 0; j = prev[j])\
    \ {\n      keep.push_back(j);\n    }\n    std::reverse(keep.begin(), keep.end());\n\
    \    kept += (int)keep.size();\n    int t = 0;\n    for (int j = 0; j < len; ++j)\
    \ {\n      while (t + 1 < (int)keep.size() && keep[t + 1] <= j) {\n        ++t;\n\
    \      }\n      result[ix[j]] = a[ix[keep[t]]];\n    }\n  }\n  return {n - kept,\
    \ result};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrideMonotoneReplacements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrideMonotoneReplacements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct StrideRepair {\n  int changed;\n\
    \  std::vector<int> values;\n};\ninline StrideRepair stride_monotone_replacements(const\
    \ std::vector<int> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <=\
    \ 0) {\n    throw std::invalid_argument(\"nonpositive stride\");\n  }\n  int n\
    \ = (int)a.size();\n  auto result = a;\n  int kept = 0;\n  for (int s = 0; s <\
    \ std::min(k, n); ++s) {\n    std::vector<int> ix, tops, ends, prev;\n    int\
    \ len = (n - 1 - s) / k + 1;\n    for (int j = 0; j < len; ++j) {\n      int i\
    \ = s + j * k;\n      ix.push_back(i);\n      int p = (int)(std::upper_bound(tops.begin(),\
    \ tops.end(), a[i]) - tops.begin());\n      prev.push_back(p ? ends[p - 1] : -1);\n\
    \      if (p == (int)tops.size()) {\n        tops.push_back(a[i]);\n        ends.push_back(j);\n\
    \      } else {\n        tops[p] = a[i];\n        ends[p] = j;\n      }\n    }\n\
    \    std::vector<int> keep;\n    for (int j = ends.back(); j >= 0; j = prev[j])\
    \ {\n      keep.push_back(j);\n    }\n    std::reverse(keep.begin(), keep.end());\n\
    \    kept += (int)keep.size();\n    int t = 0;\n    for (int j = 0; j < len; ++j)\
    \ {\n      while (t + 1 < (int)keep.size() && keep[t + 1] <= j) {\n        ++t;\n\
    \      }\n      result[ix[j]] = a[ix[keep[t]]];\n    }\n  }\n  return {n - kept,\
    \ result};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrideMonotoneReplacements.hpp
  requiredBy:
  - tests/sequence_transforms/range2_11.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrideMonotoneReplacements.hpp
layout: document
title: "\u6B69\u5E45\u3054\u3068\u306E\u975E\u6E1B\u5C11\u5217\u306B\u3059\u308B\u6700\
  \u5C11\u7F6E\u63DB\u3092\u5FA9\u5143\u3059\u308B"
---

整数列の任意の点を書き換え、すべての $i$ で $a_i\le a_{i+K}$ にする。変更点が最少の完成列を求める。

## API

`eez::daily::stride_monotone_replacements(a,k)`

最少変更数と、変更後の列そのもの。 歩幅は正。入力の負数と重複を許す。$K\ge N$ なら変更不要。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/StrideMonotoneReplacements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=stride_monotone_replacements({5,4,3,2,1},1); assert(p.changed==4 && p.values.size()==5);
}
~~~

## 成立する理由

位置を歩幅の剰余で分けると独立な列になる。各列で残せる位置は元値の非減少部分列そのもの。最長のものを復元し、それ以外は隣接する保持値で埋めれば下界に達する。

**関連問題：** [LC2111](https://leetcode.com/problems/minimum-operations-to-make-the-array-k-increasing/)
