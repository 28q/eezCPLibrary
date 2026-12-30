---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_57.cpp
    title: tests/sequence_transforms/range2_57.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EscalatingPrefixPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EscalatingPrefixPartition.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EscalatingPrefixPartition.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EscalatingPrefixPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EscalatingPrefixPartition.hpp.html\n\
    #pragma once\n#include \"../math/RationalCompare.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <deque>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct EscalatingPrefixCut {\n  std::int64_t cost;\n  std::vector<int> ends;\n\
    };\ninline EscalatingPrefixCut escalating_prefix_partition(const std::vector<int>\
    \ &values,\n                                                       const std::vector<int>\
    \ &weights, int fee) {\n  using I = std::int64_t;\n  if (values.size() != weights.size()\
    \ || fee < 0) {\n    throw std::invalid_argument(\"bad input\");\n  }\n  if (values.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    sequence too long\");\n  }\n  I sp = 0, sw = 0;\n  for (int x : values) {\n  \
    \  if (x < 0) {\n      throw std::invalid_argument(\"negative value\");\n    }\n\
    \    sp += x;\n  }\n  for (int w : weights) {\n    if (w < 0) {\n      throw std::invalid_argument(\"\
    negative weight\");\n    }\n    sw += w;\n  }\n  if (sw && (sp > 1000000000000000000LL\
    \ / sw || fee > 1000000000000000000LL / sw)) {\n    throw std::overflow_error(\"\
    input products too large\");\n  }\n  int n = int(values.size());\n  struct Line\
    \ {\n    I m, b;\n    int parent;\n    I at(I x) const { return m * x + b; }\n\
    \  };\n  std::deque<Line> dq;\n  auto insert = [&](Line l) {\n    while (!dq.empty()\
    \ && dq.back().m == l.m) {\n      if (dq.back().b <= l.b) {\n        return;\n\
    \      }\n      dq.pop_back();\n    }\n    while (dq.size() >= 2) {\n      auto\
    \ a = dq[dq.size() - 2], b = dq.back();\n      if (rational_compare(b.b - a.b,\
    \ a.m - b.m, l.b - b.b, b.m - l.m) < 0) {\n        break;\n      }\n      dq.pop_back();\n\
    \    }\n    dq.push_back(l);\n  };\n  I x = 0, y = 0, dp = 0;\n  std::vector<int>\
    \ parent(n + 1);\n  for (int i = 0; i < n; ++i) {\n    insert({-y, dp + I(fee)\
    \ * (sw - y), i});\n    x += values[i];\n    y += weights[i];\n    while (dq.size()\
    \ > 1 && dq[1].at(x) < dq[0].at(x)) {\n      dq.pop_front();\n    }\n    dp =\
    \ x * y + dq.front().at(x);\n    parent[i + 1] = dq.front().parent;\n  }\n  EscalatingPrefixCut\
    \ res{dp, {}};\n  for (int i = n; i; i = parent[i]) {\n    res.ends.push_back(i);\n\
    \  }\n  std::reverse(res.ends.begin(), res.ends.end());\n  return res;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/math/RationalCompare.hpp
  isVerificationFile: false
  path: daily/algorithm/EscalatingPrefixPartition.hpp
  requiredBy:
  - tests/sequence_transforms/range2_57.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EscalatingPrefixPartition.hpp
layout: document
title: "\u533A\u9593\u756A\u53F7\u3068\u7D2F\u7A4D\u7DCF\u548C\u306B\u6BD4\u4F8B\u3059\
  \u308B\u91CD\u307F\u4ED8\u304D\u5206\u5272\u8CBB\u7528\u306E\u6700\u5C0F\u5316"
---

二つの非負列と係数 $k$ を与える。第 j 区間が半開区間 [l,r) のとき、費用は（r までの値の累計＋kj）×区間内の重み和。全体を非空区間に分ける最少費用を求める。

## API

`eez::daily::escalating_prefix_partition(values,weights,fee)`

cost と、選んだ全区間の半開終端 ends。区間番号は1始まり。 各値・重み・fee は非負。重み総和に値総和または fee を掛けた値が $10^{18}$ 以下。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 回の直線操作・64ビット有理比較、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EscalatingPrefixPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=escalating_prefix_partition({3,1,4},{4,6,6},1); assert(q.cost==110);
}
~~~

## 成立する理由

区間番号による料金は切れ目ごとに、その後の全重みへ fee を足すと数え直せる。同じ右端の候補は左端の累積重みを傾きとする直線になり、傾きも照会座標も単調なため両端キューで最小を取れる。

**関連問題：** [LC3500](https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/)
