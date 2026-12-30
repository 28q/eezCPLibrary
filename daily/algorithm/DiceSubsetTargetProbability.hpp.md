---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_36.cpp
    title: tests/sequence_transforms/range2_36.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiceSubsetTargetProbability.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiceSubsetTargetProbability.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DiceSubsetTargetProbability.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiceSubsetTargetProbability.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DiceSubsetTargetProbability.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int dice_subset_target_probability(const std::vector<int> &a, int target)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  constexpr\
    \ int M = 998244353;\n  using I = std::int64_t;\n  if (target < 0 || target >\
    \ 18) {\n    throw std::invalid_argument(\"target outside exact mask domain\"\
    );\n  }\n  for (int f : a) {\n    if (f <= 0 || f % M == 0) {\n      throw std::invalid_argument(\"\
    invalid die\");\n    }\n  }\n  if (!target) {\n    return 1;\n  }\n  int states\
    \ = 1 << target, mask = states - 1;\n  std::vector<int> dp(states);\n  dp[0] =\
    \ 1;\n  auto power = [](I x, int e) {\n    I r = 1;\n    for (; e; e /= 2, x =\
    \ x * x % M) {\n      if (e % 2) {\n        r = r * x % M;\n      }\n    }\n \
    \   return r;\n  };\n  for (int f : a) {\n    int top = std::min(f, target);\n\
    \    std::vector<int> next(states);\n    for (int s = 0; s < states; ++s) {\n\
    \      if (dp[s]) {\n        auto add = [&](int z, I n) { next[z] = int((next[z]\
    \ + n * dp[s]) % M); };\n        add(s, f - top);\n        for (int v = 1; v <=\
    \ top; ++v) {\n          unsigned bits = (static_cast<unsigned>(s) << v) | (1U\
    \ << (v - 1));\n          add(int((unsigned(s) | bits) & unsigned(mask)), 1);\n\
    \        }\n      }\n    }\n    I inv = power(f, M - 2);\n    for (int &x : next)\
    \ {\n      x = int(x * inv % M);\n    }\n    dp.swap(next);\n  }\n  I ans = 0;\n\
    \  for (int s = states / 2; s < states; ++s) {\n    ans += dp[s];\n  }\n  return\
    \ int(ans % M);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiceSubsetTargetProbability.hpp
  requiredBy:
  - tests/sequence_transforms/range2_36.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiceSubsetTargetProbability.hpp
layout: document
title: "\u72EC\u7ACB\u306A\u96E2\u6563\u4E00\u69D8\u5206\u5E03\u306E\u90E8\u5206\u96C6\
  \u5408\u548C\u304C\u6307\u5B9A\u5024\u306B\u306A\u308B\u78BA\u7387"
---

面数の異なる公平なサイコロを独立に振る。出目の部分集合で指定した総和を作れる確率を求める。作り方が複数でもその出目列は一度だけ数える。

## API

`eez::daily::dice_subset_target_probability(faces,target)`

確率を 998244353 上で返す。空部分集合を許すので目標 0 の確率は 1。 面数は正の int で法の倍数でない。目標は 0 以上 18 以下。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(T+1)2^T)$ 時間、$O(2^T)$ 空間（$T$ は目標）。

## 使用例

~~~cpp
#include "daily/algorithm/DiceSubsetTargetProbability.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(dice_subset_target_probability({2,2},2)==1);
}
~~~

## 成立する理由

目標以下で実現できる正の総和を一つのビット集合にまとめる。次の出目ごとに集合を更新して確率を合流させるので、同じ出目列で複数の作り方があっても重複計上しない。目標を超える面は同じ遷移にまとめる。

**関連問題：** [ABC310F](https://atcoder.jp/contests/abc310/tasks/abc310_f)
