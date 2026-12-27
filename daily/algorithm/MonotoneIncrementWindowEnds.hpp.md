---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_51.cpp
    title: tests/sequence_transforms/range2_51.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneIncrementWindowEnds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneIncrementWindowEnds.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MonotoneIncrementWindowEnds.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneIncrementWindowEnds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneIncrementWindowEnds.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <deque>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<int> monotone_increment_window_ends(const\
    \ std::vector<int> &a,\n                                                     \
    \  std::int64_t budget) {\n  using I = std::int64_t;\n  if (budget < 0) {\n  \
    \  throw std::invalid_argument(\"negative budget\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size()), r = n - 1;\n  std::vector<int> out(n);\n  std::deque<std::pair<int,\
    \ int>> blocks;\n  I cost = 0;\n  for (int l = n - 1; l >= 0; --l) {\n    int\
    \ len = 1;\n    while (!blocks.empty() && blocks.front().first <= a[l]) {\n  \
    \    auto [h, c] = blocks.front();\n      blocks.pop_front();\n      cost += (I(a[l])\
    \ - h) * c;\n      len += c;\n    }\n    blocks.emplace_front(a[l], len);\n  \
    \  while (cost > budget) {\n      auto &[h, c] = blocks.back();\n      cost -=\
    \ I(h) - a[r--];\n      if (--c == 0) {\n        blocks.pop_back();\n      }\n\
    \    }\n    out[l] = r + 1;\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonotoneIncrementWindowEnds.hpp
  requiredBy:
  - tests/sequence_transforms/range2_51.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneIncrementWindowEnds.hpp
layout: document
title: "\u52A0\u7B97\u4E88\u7B97\u5185\u3067\u975E\u6E1B\u5C11\u306B\u3067\u304D\u308B\
  \u9023\u7D9A\u533A\u9593\u306E\u7D42\u7AEF\u3092\u6C42\u3081\u308B"
---

整数列の区間内で、一点を 1 増やす操作を高々 $K$ 回行える。各開始位置から、非減少列に直せる最長区間を求める。

## API

`eez::daily::monotone_increment_window_ends(a,k)`

出力 [l] は最長の半開区間 [l,r) の r。$\sum_l(r-l)$ は全区間数。 $K\ge0$。各区間の操作は他区間と独立。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MonotoneIncrementWindowEnds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto r=monotone_increment_window_ends({3,1,2},2); assert(r[0]==2 && r[1]==3);
}
~~~

## 成立する理由

修正後は各位置の接頭最大にそろえるのが最安。左端を右から追加すると、低い先頭ブロックだけが持ち上がる。各ブロックの高さ・長さで加算量を更新し、予算超過中は右端を縮める。各点は両端で高々定数回処理する。

**関連問題：** [LC3420](https://leetcode.com/problems/count-non-decreasing-subarrays-after-k-operations/)
