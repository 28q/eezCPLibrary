---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_33.cpp
    title: tests/sequence_transforms/range2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SmallerSideSplitRewards.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmallerSideSplitRewards.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SmallerSideSplitRewards.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmallerSideSplitRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SmallerSideSplitRewards.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::int64_t smaller_side_split_rewards(const std::vector<int> &a) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I = std::int64_t;\n\
    \  int n = (int)a.size();\n  std::vector<I> pre(n + 1);\n  for (int i = 0; i <\
    \ n; ++i) {\n    if (a[i] <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ pile\");\n    }\n    pre[i + 1] = pre[i] + a[i];\n  }\n  if (n < 2) {\n    return\
    \ 0;\n  }\n  std::vector<std::vector<I>> right(n + 1, std::vector<I>(n + 1));\n\
    \  I ans = 0;\n  for (int l = n - 1; l >= 0; --l) {\n    std::vector<I> left(n\
    \ + 1);\n    int p = l;\n    for (int r = l + 1; r <= n; ++r) {\n      I total\
    \ = pre[r] - pre[l], best = 0;\n      while (p + 1 < r && 2 * (pre[p + 1] - pre[l])\
    \ <= total) {\n        ++p;\n      }\n      if (p > l) {\n        best = left[p];\n\
    \      }\n      int q = (p > l && 2 * (pre[p] - pre[l]) == total) ? p : p + 1;\n\
    \      if (q < r) {\n        best = std::max(best, right[q][r]);\n      }\n  \
    \    I v = total + best;\n      left[r] = std::max(left[r - 1], v);\n      right[l][r]\
    \ = std::max(right[l + 1][r], v);\n      if (!l && r == n) {\n        ans = best;\n\
    \      }\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SmallerSideSplitRewards.hpp
  requiredBy:
  - tests/sequence_transforms/range2_33.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SmallerSideSplitRewards.hpp
layout: document
title: "\u5206\u5272\u3057\u3066\u548C\u306E\u5C0F\u3055\u3044\u5074\u3092\u6B8B\u3059\
  \u53CD\u5FA9\u64CD\u4F5C\u306E\u7D2F\u7A4D\u548C\u6700\u5927\u5316"
---

正整数列を二つの非空区間に切り、和の小さい側を残してその和を得点に加える。同点時は好きな側を残す。これを繰り返す最大総得点を求める。

## API

`eez::daily::smaller_side_split_rewards(a)`

最終得点の最大値を int64_t で返す。要素数が 1 以下なら 0。 各要素は正の int。切断位置を三重ループで全ては試さない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/SmallerSideSplitRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(smaller_side_split_rewards({6,2,3,4,5,5})==18);
}
~~~

## 成立する理由

固定左端に対し、左の和が右の和以下になる最後の切断位置は、右端を伸ばすと右にしか動かない。左側採用の区間得点＋和を切断の接頭最大、右側採用の値を接尾最大にし、同点なら両方を比較する。

**関連問題：** [LC1563](https://leetcode.com/problems/stone-game-v/)
