---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_61.cpp
    title: tests/sequence_transforms/range2_61.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LargestWindowSpreadIntervals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestWindowSpreadIntervals.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LargestWindowSpreadIntervals.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestWindowSpreadIntervals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LargestWindowSpreadIntervals.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <tuple>\n#include\
    \ <queue>\n#include <utility>\nnamespace eez::daily {\nstruct WindowSpread {\n\
    \  std::int64_t spread;\n  int left, end;\n};\ninline std::vector<WindowSpread>\
    \ largest_window_spread_intervals(const std::vector<int> &a,\n               \
    \                                                  std::uint64_t k) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  int n = int(a.size());\n \
    \ if (!k || !n) {\n    return {};\n  }\n  using P = std::pair<int, int>;\n  P\
    \ empty{std::numeric_limits<int>::max(), std::numeric_limits<int>::min()};\n \
    \ auto op = [](P u, P v) { return P{std::min(u.first, v.first), std::max(u.second,\
    \ v.second)}; };\n  std::vector<P> t(2 * n);\n  for (int i = 0; i < n; ++i) {\n\
    \    t[n + i] = {a[i], a[i]};\n  }\n  for (int i = n - 1; i > 0; --i) {\n    t[i]\
    \ = op(t[2 * i], t[2 * i + 1]);\n  }\n  auto width = [&](int l, int r) {\n   \
    \ P p = empty;\n    for (l += n, r += n; l < r; l /= 2, r /= 2) {\n      if (l\
    \ & 1) {\n        p = op(p, t[l++]);\n      }\n      if (r & 1) {\n        p =\
    \ op(p, t[--r]);\n      }\n    }\n    return std::int64_t(p.second) - p.first;\n\
    \  };\n  std::priority_queue<std::tuple<std::int64_t, int, int>> heap;\n  for\
    \ (int l = 0; l < n; ++l) {\n    heap.emplace(width(l, n), l, n);\n  }\n  std::vector<WindowSpread>\
    \ out;\n  while (k && !heap.empty()) {\n    --k;\n    auto [s, l, r] = heap.top();\n\
    \    heap.pop();\n    out.push_back({s, l, r});\n    if (l + 1 < r) {\n      heap.emplace(width(l,\
    \ r - 1), l, r - 1);\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LargestWindowSpreadIntervals.hpp
  requiredBy:
  - tests/sequence_transforms/range2_61.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LargestWindowSpreadIntervals.hpp
layout: document
title: "\u533A\u9593\u306E\u6700\u5927\u5024\u3068\u6700\u5C0F\u5024\u306E\u5DEE\u304C\
  \u5927\u304D\u3044\u9806\u306B\u4E0A\u4F4D\u3092\u5217\u6319\u3059\u308B"
---

整数列の非空区間を最大値と最小値の差で順位づけし、同じ区間を二度選ばず上位 $K$ 個を返す。

## API

`eez::daily::largest_window_spread_intervals(a,k)`

幅 spread、左端 left、半開右端 end の列。重なり可。同点順は任意、全区間数を超える要求は全て返す。

**計算量：** $O((N+K)\log N)$ 時間、結果を除き $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LargestWindowSpreadIntervals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(largest_window_spread_intervals({1,3,2},2)[1].spread==2);
}
~~~

## 成立する理由

左端固定で右端を末尾から縮めれば、区間幅は非増加。各左端の先頭をヒープに入れ、取り出した列の次候補を区間最小・最大木から補う。

**関連問題：** [LC3691](https://leetcode.com/problems/maximum-total-subarray-value-ii/)
