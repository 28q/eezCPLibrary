---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_30.cpp
    title: tests/sequence_transforms/range2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/JointPrefixMaximumAverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/JointPrefixMaximumAverage.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/JointPrefixMaximumAverage.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/JointPrefixMaximumAverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/JointPrefixMaximumAverage.hpp.html\n\
    #pragma once\n#include \"../math/RationalCompare.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct JointPrefixAverage\
    \ {\n  int first, second;\n  std::int64_t sum;\n};\ninline std::optional<JointPrefixAverage>\
    \ joint_prefix_maximum_average(const std::vector<int> &a,\n                  \
    \                                                    const std::vector<int> &b)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (b.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (a.empty() || b.empty())\
    \ {\n    return std::nullopt;\n  }\n  using I = std::int64_t;\n  struct P {\n\
    \    int j;\n    I s;\n  };\n  std::vector<P> hull;\n  I sum = 0;\n  for (int\
    \ j = 1; j <= (int)b.size(); ++j) {\n    sum += b[j - 1];\n    P q{j, sum};\n\
    \    while (hull.size() >= 2) {\n      auto u = hull[hull.size() - 2], v = hull.back();\n\
    \      if (rational_compare(v.s - u.s, v.j - u.j, q.s - v.s, q.j - v.j) < 1) {\n\
    \        hull.pop_back();\n      } else {\n        break;\n      }\n    }\n  \
    \  hull.push_back(q);\n  }\n  std::optional<JointPrefixAverage> best;\n  sum =\
    \ 0;\n  for (int i = 1; i <= (int)a.size(); ++i) {\n    sum += a[i - 1];\n   \
    \ int lo = 0, hi = int(hull.size()) - 1;\n    while (lo < hi) {\n      int m =\
    \ lo + (hi - lo) / 2;\n      auto u = hull[m], v = hull[m + 1];\n      if (rational_compare(sum\
    \ + u.s, i + u.j, sum + v.s, i + v.j) < 0) {\n        lo = m + 1;\n      } else\
    \ {\n        hi = m;\n      }\n    }\n    auto q = hull[lo];\n    I cur = sum\
    \ + q.s;\n    if (!best || rational_compare(cur, i + q.j, best->sum, best->first\
    \ + best->second) > 0) {\n      best = JointPrefixAverage{i, q.j, cur};\n    }\n\
    \  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/RationalCompare.hpp
  isVerificationFile: false
  path: daily/algorithm/JointPrefixMaximumAverage.hpp
  requiredBy:
  - tests/sequence_transforms/range2_30.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/JointPrefixMaximumAverage.hpp
layout: document
title: "\u4E8C\u5217\u304B\u3089\u7A7A\u3067\u306A\u3044\u63A5\u982D\u8F9E\u3092\u4E00\
  \u3064\u305A\u3064\u9078\u3073\u5E73\u5747\u3092\u6700\u5927\u5316\u3059\u308B"
---

二つの整数列から非空接頭辞を一つずつ取り出す。結合した列の要素平均が最大になる二つの長さを求める。

## API

`eez::daily::joint_prefix_maximum_average(first,second)`

最適な接頭辞長、合計値を返すので分母は二つの長さの和。どちらかが空なら nullopt。 列長は異なってよい。浮動小数に丸めず有理比較し、同率なら長さの組が辞書順最小のものを選ぶ。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(M+N\log M)$ 回の有理比較、空間 $O(M)$（第一列長 $N$、第二列長 $M$）。

## 使用例

~~~cpp
#include "daily/algorithm/JointPrefixMaximumAverage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=joint_prefix_maximum_average({1,100},{5,6}); assert(p && p->first==2 && p->second==1 && p->sum==106);
}
~~~

## 成立する理由

累積和の点を置くと求めたい平均は、第一列を反転配置した始点から第二列の点に向かう傾きである。第二列の点の上側凸包だけを残すと各始点からの傾きは単峰となり、最初の最大点を二分探索できる。

**関連問題：** [CSES3361](https://cses.fi/problemset/task/3361)
