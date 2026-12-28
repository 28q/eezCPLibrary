---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_54.cpp
    title: tests/sequence_transforms/range2_54.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicPickWeightOptimum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicPickWeightOptimum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PeriodicPickWeightOptimum.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicPickWeightOptimum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicPickWeightOptimum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct PeriodicPickOptimum {\n  std::int64_t score;\n  std::vector<int>\
    \ indices;\n};\ninline PeriodicPickOptimum periodic_pick_weight_optimum(const\
    \ std::vector<int> &a,\n                                                     \
    \   const std::vector<int> &w) {\n  using I = std::int64_t;\n  if (w.empty())\
    \ {\n    throw std::invalid_argument(\"nonempty phase list required\");\n  }\n\
    \  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2) ||\n      w.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    table too large\");\n  }\n  I m = 0;\n  for (int x : w) {\n    m = std::max(m,\
    \ x >= 0 ? I(x) : -I(x));\n  }\n  if (m && a.size() > std::size_t(2147483648ULL\
    \ / std::uint64_t(m))) {\n    throw std::length_error(\"score not ensured to fit\
    \ int64\");\n  }\n  int n = int(a.size()), k = int(w.size());\n  std::vector<std::optional<I>>\
    \ dp(k);\n  dp[0] = 0;\n  std::vector<std::vector<bool>> use(n, std::vector<bool>(k));\n\
    \  for (int i = 0; i < n; ++i) {\n    auto t = dp;\n    for (int j = 0; j < k;\
    \ ++j) {\n      if (dp[j]) {\n        int s = j + 1 == k ? 0 : j + 1;\n      \
    \  I v = *dp[j] + I(a[i]) * w[j];\n        if (!t[s] || v > *t[s]) {\n       \
    \   t[s] = v;\n          use[i][s] = true;\n        }\n      }\n    }\n    dp.swap(t);\n\
    \  }\n  int j = 0;\n  for (int s = 1; s < k; ++s) {\n    if (dp[s] && *dp[s] >\
    \ *dp[j]) {\n      j = s;\n    }\n  }\n  PeriodicPickOptimum out{*dp[j], {}};\n\
    \  for (int i = n; i-- > 0;) {\n    if (use[i][j]) {\n      out.indices.push_back(i);\n\
    \      j = j ? j - 1 : k - 1;\n    }\n  }\n  std::reverse(out.indices.begin(),\
    \ out.indices.end());\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicPickWeightOptimum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_54.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicPickWeightOptimum.hpp
layout: document
title: "\u5468\u671F\u7684\u306A\u53D6\u5F97\u500D\u7387\u3067\u90E8\u5206\u5217\u30B9\
  \u30B3\u30A2\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数列から一部を順に選ぶ。選んだ回数に応じて指定の重み列を周期的に掛けた総和を最大にする。

## API

`eez::daily::periodic_pick_weight_optimum(a,w)`

最大 score と選んだ indices。未選択スコア0を許す。 重み列は非空。負値も可。64ビット保証のため $N\max|w_i|\le 2^{31}$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 周期 $K$ に対し $O(NK)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicPickWeightOptimum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=periodic_pick_weight_optimum({1,2,3},{1,2}); assert(q.score==8);
}
~~~

## 成立する理由

各時点で次に使う重みの位相だけを状態にし、次の項を捨てるか採って位相を進める。有限の最大値を残すので、その後は劣る経路を捨ててよい。遷移を逆にたどり添字を返す。

**関連問題：** [ABC369D](https://atcoder.jp/contests/abc369/tasks/abc369_d)
