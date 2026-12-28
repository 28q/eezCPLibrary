---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_62.cpp
    title: tests/sequence_transforms/range2_62.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/QuotaCompleteDistinctWindows.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotaCompleteDistinctWindows.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/QuotaCompleteDistinctWindows.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotaCompleteDistinctWindows.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/QuotaCompleteDistinctWindows.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <map>\n#include\
    \ <utility>\n#include \"../data-structure/LazySegmentTree.hpp\"\nnamespace eez::daily\
    \ {\ninline std::vector<int> quota_complete_distinct_windows(const std::vector<int>\
    \ &a, int k, int m) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <=\
    \ 0 || m <= 0) {\n    throw std::invalid_argument(\"invalid quotas\");\n  }\n\
    \  int n = int(a.size());\n  using P = std::pair<int, int>;\n  auto op = [](P\
    \ a, P b) {\n    if (a.first != b.first) {\n      return a.first < b.first ? a\
    \ : b;\n    }\n    return P{a.first, a.second + b.second};\n  };\n  auto apply\
    \ = [](int v, P p) {\n    if (p.second) {\n      p.first += v;\n    }\n    return\
    \ p;\n  };\n  auto seg =\n      make_lazy_segment_tree<int>(std::vector<P>(n,\
    \ {0, 1}), P{std::numeric_limits<int>::max(), 0},\n                          \
    \        op, apply, [](int u, int v) { return u + v; });\n  std::map<int, std::vector<int>>\
    \ pos;\n  std::map<int, int> f[2];\n  int l[2] = {}, d[2] = {};\n  std::vector<int>\
    \ out(n);\n  for (int r = 0; r < n; ++r) {\n    auto &idx = pos[a[r]];\n    auto\
    \ edit = [&](int delta) {\n      int t = int(idx.size());\n      if (t) {\n  \
    \      seg.apply(t < m ? 0 : idx[t - m] + 1, idx.back() + 1, delta);\n      }\n\
    \    };\n    edit(-1);\n    idx.push_back(r);\n    edit(1);\n    for (int q =\
    \ 0; q < 2; ++q) {\n      if (!f[q][a[r]]++) {\n        ++d[q];\n      }\n   \
    \   while (d[q] > k - q) {\n        if (!--f[q][a[l[q]++]]) {\n          --d[q];\n\
    \        }\n      }\n    }\n    P par = seg.fold(l[0], l[1]);\n    if (!par.first)\
    \ {\n      out[r] = par.second;\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/QuotaCompleteDistinctWindows.hpp
  requiredBy:
  - tests/sequence_transforms/range2_62.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/QuotaCompleteDistinctWindows.hpp
layout: document
title: "\u3061\u3087\u3046\u3069 K \u7A2E\u985E\u304C\u5404 M \u56DE\u4EE5\u4E0A\u3042\
  \u308B\u533A\u9593\u3092\u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
---

整数列から、ちょうど $K$ 種の値が現れ、そのそれぞれが $M$ 回以上ある区間を数える。

## API

`eez::daily::quota_complete_distinct_windows(a,k,m)`

各右端で終わる該当区間数を返す。K,M は正。負の要素・重複を許す。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/QuotaCompleteDistinctWindows.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=quota_complete_distinct_windows({1,2,1,2,2},2,2); assert(p[3]+p[4]==2);
}
~~~

## 成立する理由

各値が1回以上 M 回未満現れる左端帯を、右端の追加に伴って更新する。種類数がちょうど K の左端帯は二つの窓の差で得られ、その帯で違反数0の位置数を区間加算木から取り出す。

**関連問題：** [LC3859](https://leetcode.com/problems/count-subarrays-with-k-distinct-integers/)
