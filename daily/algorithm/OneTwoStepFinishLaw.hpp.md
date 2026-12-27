---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_52.cpp
    title: tests/sequence_transforms/range2_52.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneTwoStepFinishLaw.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTwoStepFinishLaw.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OneTwoStepFinishLaw.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTwoStepFinishLaw.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneTwoStepFinishLaw.hpp.html\n\
    #pragma once\n#include \"../math/ModInt.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct OneTwoFinishLaw {\n  int expected;\n  std::vector<int>\
    \ probability;\n};\ninline OneTwoFinishLaw one_two_step_finish_law(int target,\
    \ int percent_two) {\n  constexpr int mod = 998244353;\n  using M = ModInt<mod>;\n\
    \  if (target < 0 || percent_two < 0 || percent_two > 100) {\n    throw std::invalid_argument(\"\
    invalid target or rate\");\n  }\n  if (target >= mod) {\n    throw std::length_error(\"\
    factorials must be invertible\");\n  }\n  if (!target) {\n    return {0, {1}};\n\
    \  }\n  M p = M(percent_two) / M(100), q = M(1) - p;\n  std::vector<M> fact(target\
    \ + 1, 1), inv(target + 1), pows(target + 1, 1), qows(target + 1, 1);\n  for (int\
    \ i = 1; i <= target; ++i) {\n    fact[i] = fact[i - 1] * M(i);\n    pows[i] =\
    \ pows[i - 1] * p;\n    qows[i] = qows[i - 1] * q;\n  }\n  inv[target] = fact[target].inv();\n\
    \  for (int i = target; i >= 1; --i) {\n    inv[i - 1] = inv[i] * M(i);\n  }\n\
    \  auto prob = [&](int steps, int end) {\n    int two = end - steps;\n    if (two\
    \ < 0 || two > steps) {\n      return M(0);\n    }\n    return fact[steps] * inv[two]\
    \ * inv[steps - two] * pows[two] * qows[steps - two];\n  };\n  OneTwoFinishLaw\
    \ law{0, std::vector<int>(target + 1)};\n  M mean = 0;\n  for (int t = 1; t <=\
    \ target; ++t) {\n    M hit = prob(t - 1, target - 1) + p * prob(t - 1, target\
    \ - 2);\n    law.probability[t] = int(hit.value());\n    mean += M(t) * hit;\n\
    \  }\n  law.expected = int(mean.value());\n  return law;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/algorithm/OneTwoStepFinishLaw.hpp
  requiredBy:
  - tests/sequence_transforms/range2_52.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneTwoStepFinishLaw.hpp
layout: document
title: "1\u6B69\u307E\u305F\u306F2\u6B69\u3067\u521D\u3081\u3066\u76EE\u6A19\u4EE5\
  \u4E0A\u306B\u9054\u3059\u308B\u6642\u523B\u306E\u5206\u5E03\u3092\u6C42\u3081\u308B"
---

各回、確率 $P/100$ で2、他の場合に1だけ位置が増える。目標以上に初到達する時刻の確率分布と期待値を求める。

## API

`eez::daily::one_two_step_finish_law(target,percent_two)`

probability[t] は t 回で初到達する確率、expected は期待回数。法 998244353 で返す。 $0\le H<998244353,\;0\le P\le100$。目標 0 は直ちに終了。

**計算量：** 法を $p$ として $O(H+\log p)$ 時間、$O(H)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneTwoStepFinishLaw.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=one_two_step_finish_law(3,100); assert(q.probability[2]==1 && q.expected==2);
}
~~~

## 成立する理由

t−1 回後の位置が H−1 なら必ず終了し、H−2 なら次が2のときだけ終了する。各到達確率はそれまでの2歩の回数の二項分布であり、増加のみなので以前の通過を除く必要はない。

**関連問題：** [ABC280E](https://atcoder.jp/contests/abc280/tasks/abc280_e)
