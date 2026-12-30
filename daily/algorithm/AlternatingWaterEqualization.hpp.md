---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_22.cpp
    title: tests/sequence_transforms/range2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingWaterEqualization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingWaterEqualization.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingWaterEqualization.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingWaterEqualization.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingWaterEqualization.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct AlternatingWaterPlan {\n  std::int64_t days, height;\n};\ninline AlternatingWaterPlan\
    \ alternating_water_equalization(const std::vector<int> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using I = std::int64_t;\n\
    \  if (a.empty()) {\n    return {0, 0};\n  }\n  I h = *std::max_element(a.begin(),\
    \ a.end());\n  AlternatingWaterPlan best{std::numeric_limits<I>::max(), h};\n\
    \  for (I target : {h, h + 1}) {\n    I ones = 0, pairs = 0;\n    for (I v : a)\
    \ {\n      I d = target - v;\n      ones += d % 2;\n      pairs += d / 2;\n  \
    \  }\n    I lo = -1, hi = 2 * (ones + 2 * pairs);\n    while (hi - lo > 1) {\n\
    \      I t = lo + (hi - lo) / 2, odd = (t + 1) / 2, even = t / 2;\n      if (odd\
    \ >= ones && std::max<I>(0, pairs - even) <= (odd - ones) / 2) {\n        hi =\
    \ t;\n      } else {\n        lo = t;\n      }\n    }\n    if (hi < best.days)\
    \ {\n      best = {hi, target};\n    }\n  }\n  return best;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingWaterEqualization.hpp
  requiredBy:
  - tests/sequence_transforms/range2_22.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingWaterEqualization.hpp
layout: document
title: "\u5947\u6570\u56DE\u306F +1\u30FB\u5076\u6570\u56DE\u306F +2 \u306E\u4E00\u70B9\
  \u52A0\u7B97\u306B\u3088\u308B\u7B49\u5024\u5316\u306E\u6700\u5C0F\u56DE\u6570"
---

奇数日は選んだ一項を一、偶数日は二だけ増やせる。どの日も休んでよい。全ての高さを同じにする最少の日数を求める。

## API

`eez::daily::alternating_water_equalization(a)`

最少日数と達成可能な目標高さ。空入力は (0,0)。 高さは任意の int。最初の日を奇数日とする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+\log S)$ 時間、$O(1)$ 空間。$S$ は必要増分総和（零の場合は定数回の比較）。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingWaterEqualization.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=alternating_water_equalization({1,2,1}); assert(p.days==3);
}
~~~

## 成立する理由

目標が最大値より二以上高い計画は、各点から二回分の一増加または一回の二増加を外せば二低い目標に使える。二つの目標について必須の奇数日と二増加の組数を数え、余分な二増加を一増加二日へ置き換えて期間の可否を判定する。

**関連問題：** [CF1661C](https://codeforces.com/contest/1661/problem/C)
