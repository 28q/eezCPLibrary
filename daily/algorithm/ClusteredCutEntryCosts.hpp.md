---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_58.cpp
    title: tests/sequence_transforms/range2_58.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ClusteredCutEntryCosts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClusteredCutEntryCosts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ClusteredCutEntryCosts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClusteredCutEntryCosts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ClusteredCutEntryCosts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <set>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct ClusteredCutPlan\
    \ {\n  std::int64_t cost;\n  std::vector<int> starts;\n};\ninline std::optional<ClusteredCutPlan>\
    \ clustered_cut_entry_costs(const std::vector<int> &a, int k,\n              \
    \                                                   int dist) {\n  using I = std::int64_t;\n\
    \  using P = std::pair<int, int>;\n  if (k < 1 || dist < 0) {\n    throw std::invalid_argument(\"\
    invalid block count or distance\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  if (k > n) {\n    return std::nullopt;\n  }\n  if (k == 1)\
    \ {\n    return ClusteredCutPlan{a[0], {0}};\n  }\n  int wanted = k - 1, width\
    \ = int(std::min<I>(n - 1, I(dist) + 1));\n  if (width < wanted) {\n    return\
    \ std::nullopt;\n  }\n  std::set<P> lo, hi;\n  I sum = 0;\n  auto balance = [&]()\
    \ {\n    while (int(lo.size()) > wanted) {\n      auto it = std::prev(lo.end());\n\
    \      sum -= it->first;\n      hi.insert(*it);\n      lo.erase(it);\n    }\n\
    \    while (int(lo.size()) < wanted && !hi.empty()) {\n      auto it = hi.begin();\n\
    \      sum += it->first;\n      lo.insert(*it);\n      hi.erase(it);\n    }\n\
    \  };\n  I best = std::numeric_limits<I>::max();\n  int end = 0;\n  for (int j\
    \ = 1; j < n; ++j) {\n    P p{a[j], j};\n    if (lo.empty() || p <= *lo.rbegin())\
    \ {\n      lo.insert(p);\n      sum += p.first;\n    } else {\n      hi.insert(p);\n\
    \    }\n    if (j > width) {\n      P q{a[j - width], j - width};\n      if (lo.erase(q))\
    \ {\n        sum -= q.first;\n      } else {\n        hi.erase(q);\n      }\n\
    \    }\n    balance();\n    if (j >= width && sum < best) {\n      best = sum;\n\
    \      end = j;\n    }\n  }\n  std::vector<P> order;\n  for (int i = end - width\
    \ + 1; i <= end; ++i) {\n    order.emplace_back(a[i], i);\n  }\n  std::sort(order.begin(),\
    \ order.end());\n  ClusteredCutPlan res{best + a[0], {0}};\n  for (int i = 0;\
    \ i < wanted; ++i) {\n    res.starts.push_back(order[i].second);\n  }\n  std::sort(res.starts.begin(),\
    \ res.starts.end());\n  return res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ClusteredCutEntryCosts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_58.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ClusteredCutEntryCosts.hpp
layout: document
title: "\u5148\u982D\u4EE5\u5916\u306E\u5207\u65AD\u4F4D\u7F6E\u306E\u5E45\u5236\u9650\
  \u4ED8\u304D K \u5206\u5272\u306E\u533A\u9593\u5148\u982D\u5024\u548C\u6700\u5C0F\
  \u5316"
---

整数列を $K$ 個の非空区間に分け、その先頭値を足す。最初の区間以外の開始位置の最大差が $D$ 以下となる最小値を求める。

## API

`eez::daily::clustered_cut_entry_costs(a,k,dist)`

最小 cost、全区間の開始位置 starts。不可能なら nullopt。 $K\ge1,D\ge0$。一つの区間なら追加の制約なし。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ClusteredCutEntryCosts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=clustered_cut_entry_costs({1,3,2,6,4,2},3,3); assert(q && q->cost==5);
}
~~~

## 成立する理由

開始位置0を除く K−1 個は必ず幅 D+1 の一つの窓に入る。各窓の安い K−1 個の和を二つの順序集合で維持し、最良窓の添字を最後に復元する。

**関連問題：** [LC3013](https://leetcode.com/problems/divide-an-array-into-subarrays-with-minimum-cost-ii/)
