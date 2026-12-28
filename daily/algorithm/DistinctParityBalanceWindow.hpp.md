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
    path: tests/sequence_transforms/range2_63.cpp
    title: tests/sequence_transforms/range2_63.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctParityBalanceWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctParityBalanceWindow.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistinctParityBalanceWindow.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctParityBalanceWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctParityBalanceWindow.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <map>\n#include\
    \ <optional>\n#include <utility>\n#include \"../data-structure/LazySegmentTree.hpp\"\
    \nnamespace eez::daily {\ninline std::optional<std::pair<int, int>>\ndistinct_parity_balance_window(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using P\
    \ = std::pair<int, int>;\n  P empty{std::numeric_limits<int>::max(), std::numeric_limits<int>::min()};\n\
    \  auto op = [](P x, P y) { return P{std::min(x.first, y.first), std::max(x.second,\
    \ y.second)}; };\n  auto map = [](int v, P x) {\n    if (x.first <= x.second)\
    \ {\n      x.first += v;\n      x.second += v;\n    }\n    return x;\n  };\n \
    \ int n = int(a.size());\n  auto seg = make_lazy_segment_tree<int>(std::vector<P>(n,\
    \ {0, 0}), empty, op, map,\n                                         [](int v,\
    \ int w) { return v + w; });\n  std::map<int, int> last;\n  std::optional<P> best;\n\
    \  for (int r = 0; r < n; ++r) {\n    int &prev = last[a[r]];\n    seg.apply(prev,\
    \ r + 1, a[r] % 2 ? -1 : 1);\n    prev = r + 1;\n    int l = int(seg.max_right(0,\
    \ [](P p) { return p.first > 0 || p.second < 0; }));\n    if (l <= r && (!best\
    \ || r + 1 - l > best->second - best->first)) {\n      best = {l, r + 1};\n  \
    \  }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DistinctParityBalanceWindow.hpp
  requiredBy:
  - tests/sequence_transforms/range2_63.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctParityBalanceWindow.hpp
layout: document
title: "\u5076\u6570\u3068\u5947\u6570\u306E\u7A2E\u985E\u6570\u304C\u7B49\u3057\u3044\
  \u6700\u9577\u306E\u9023\u7D9A\u533A\u9593\u3092\u6C42\u3081\u308B"
---

整数列から、異なる偶数の個数と異なる奇数の個数が等しい最長の非空連続区間を求める。

## API

`eez::daily::distinct_parity_balance_window(a)`

半開区間。なければ nullopt。同じ値が何度現れても1種類に数える。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctParityBalanceWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=distinct_parity_balance_window({2,5,4,3}); assert(p && p->second-p->first==4);
}
~~~

## 成立する理由

各左端について偶数の種類数と奇数の種類数の差を保持する。右端の値の直前出現より後の始点だけに±1を加算する。隣接左端では差が高々1変わるので、最小・最大から0に達する最初の位置を求められる。

**関連問題：** [LC3721](https://leetcode.com/problems/longest-balanced-subarray-ii/)
