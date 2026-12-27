---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_44.cpp
    title: tests/sequence_transforms/range2_44.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedWidthWindowPicks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedWidthWindowPicks.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedWidthWindowPicks.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedWidthWindowPicks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedWidthWindowPicks.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct OrderedWidthPickPlan {\n  std::int64_t sum;\n  std::vector<int>\
    \ starts;\n};\ninline std::optional<OrderedWidthPickPlan>\nordered_width_window_picks(const\
    \ std::vector<int> &a, const std::vector<int> &width) {\n  using I = std::int64_t;\n\
    \  if (std::max(a.size(), width.size()) > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many positions\");\n  }\n  int n\
    \ = int(a.size()), k = int(width.size());\n  I need = 0;\n  for (int w : width)\
    \ {\n    if (w <= 0) {\n      throw std::invalid_argument(\"nonpositive width\"\
    );\n    }\n    need += w;\n  }\n  if (need > n) {\n    return std::nullopt;\n\
    \  }\n  if (!k) {\n    return OrderedWidthPickPlan{0, {}};\n  }\n  const I neg\
    \ = std::numeric_limits<I>::min();\n  std::vector<I> p(n + 1), v(n + 1);\n  for\
    \ (int i = 0; i < n; ++i) {\n    p[i + 1] = p[i] + a[i];\n  }\n  std::vector<std::vector<bool>>\
    \ take(k, std::vector<bool>(n));\n  for (int j = k - 1; j >= 0; --j) {\n    int\
    \ w = width[j];\n    std::vector<I> f(n + 1, neg);\n    for (int i = n - 1; i\
    \ >= 0; --i) {\n      f[i] = f[i + 1];\n      if (w <= n - i && v[i + w] != neg)\
    \ {\n        I z = p[i + w] - p[i] + v[i + w];\n        if (z >= f[i]) {\n   \
    \       f[i] = z;\n          take[j][i] = true;\n        }\n      }\n    }\n \
    \   v.swap(f);\n  }\n  OrderedWidthPickPlan q{v[0], {}};\n  int i = 0;\n  for\
    \ (int j = 0; j < k; ++j) {\n    while (!take[j][i]) {\n      ++i;\n    }\n  \
    \  q.starts.push_back(i);\n    i += width[j];\n  }\n  return q;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedWidthWindowPicks.hpp
  requiredBy:
  - tests/sequence_transforms/range2_44.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedWidthWindowPicks.hpp
layout: document
title: "\u9806\u5E8F\u4ED8\u304D\u306E\u6307\u5B9A\u5E45\u3092\u6301\u3064\u4E92\u3044\
  \u306B\u7D20\u306A\u7A93\u3092\u6700\u5927\u548C\u3067\u9078\u3076"
---

整数列と幅の列が与えられる。左から指定された幅を持つ連続区間を重ならないように一つずつ選び、全選択要素の和を最大化する。

## API

`eez::daily::ordered_width_window_picks(values,widths)`

最大和と各窓の開始位置を返す。同じ和なら開始位置列が辞書順最小。不可能なら nullopt。 各幅は正。窓同士が隣接してもよい。幅列が空なら得点 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 窓数 $K>0$ として $O(NK)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedWidthWindowPicks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=ordered_width_window_picks({1,2,1,2,6,7,5,1},{2,2,2}); assert((q && q->starts==std::vector<int>{0,3,5}));
}
~~~

## 成立する理由

現在位置で次の窓を置く場合と開始を一つ遅らせる場合を比較する。後ろから DP し、同点では今置く方を選ぶと辞書順最小の開始位置を復元できる。

**関連問題：** [LC689](https://leetcode.com/problems/maximum-sum-of-3-non-overlapping-subarrays/)
