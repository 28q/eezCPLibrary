---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_34.cpp
    title: tests/sequence_transforms/range2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingStockResetDeadline.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingStockResetDeadline.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/GrowingStockResetDeadline.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingStockResetDeadline.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingStockResetDeadline.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<int> growing_stock_reset_deadline(std::vector<std::pair<int,\
    \ int>> a,\n                                                       std::int64_t\
    \ limit) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  int n = int(a.size());\n  I A = 0, B = 0;\n  for (auto [x,\
    \ b] : a) {\n    if (x < 0 || b < 0) {\n      throw std::invalid_argument(\"negative\
    \ stock or growth\");\n    }\n    A += x;\n    B += b;\n  }\n  if (A <= limit)\
    \ {\n    return 0;\n  }\n  if (limit < 0) {\n    return std::nullopt;\n  }\n \
    \ if (n && B > (std::numeric_limits<I>::max() - A) / n) {\n    throw std::overflow_error(\"\
    stock accumulation domain\");\n  }\n  std::sort(a.begin(), a.end(), [](auto x,\
    \ auto y) { return x.second < y.second; });\n  std::vector<I> dp(n + 1, -1);\n\
    \  dp[0] = 0;\n  int used = 0;\n  for (auto [x, b] : a) {\n    ++used;\n    for\
    \ (int k = used; k > 0; --k) {\n      if (dp[k - 1] >= 0) {\n        dp[k] = std::max(dp[k],\
    \ dp[k - 1] + x + I(k) * b);\n      }\n    }\n  }\n  for (int t = 1; t <= n; ++t)\
    \ {\n    if (A + I(t) * B - dp[t] <= limit) {\n      return t;\n    }\n  }\n \
    \ return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GrowingStockResetDeadline.hpp
  requiredBy:
  - tests/sequence_transforms/range2_34.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GrowingStockResetDeadline.hpp
layout: document
title: "\u5897\u52A0\u5F8C\u306B\u4E00\u70B9\u3092\u30EA\u30BB\u30C3\u30C8\u3057\u3066\
  \u7DCF\u91CF\u3092\u3057\u304D\u3044\u5024\u4EE5\u4E0B\u306B\u3059\u308B\u6700\u521D\
  \u306E\u6642\u523B"
---

非負の初期量と毎秒の増分が各位置に与えられる。各秒に全量が増えた後、一位置を 0 にできる。総量がしきい値以下になる最少秒数を求める。

## API

`eez::daily::growing_stock_reset_deadline(items,limit)`

時刻 0 を含む最少秒数。不可能なら nullopt。 各項は {初期量,増分}。更新なしで $N$ 秒後の合計が int64_t に収まる範囲とする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/GrowingStockResetDeadline.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(growing_stock_reset_deadline({ {1,1},{2,2},{3,3} },4)==3);
}
~~~

## 成立する理由

同じ位置を複数回消すなら最後の消去だけが効く。選んだ位置を成長率の昇順に消すと削減量が最大になる。ちょうど $t$ 件を選ぶ DP を全件数について作り、増加後の総量から引いて最初の成立時刻を取る。

**関連問題：** [LC2809](https://leetcode.com/problems/minimum-time-to-make-array-sum-at-most-x/)
