---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_60.cpp
    title: tests/sequence_transforms/range2_60.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FatigueLimitedParallelWork.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FatigueLimitedParallelWork.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FatigueLimitedParallelWork.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FatigueLimitedParallelWork.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FatigueLimitedParallelWork.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct FatigueWorkPlan {\n  std::int64_t time = 0;\n  std::vector<int> units;\n\
    };\ninline FatigueWorkPlan fatigue_limited_parallel_work(const std::vector<int>\
    \ &a, int h) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (h <\
    \ 0 || (h > 0 && a.empty())) {\n    throw std::invalid_argument(\"invalid workload\"\
    );\n  }\n  for (int v : a) {\n    if (v <= 0) {\n      throw std::invalid_argument(\"\
    nonpositive work rate\");\n    }\n  }\n  using I = std::int64_t;\n  auto cap =\
    \ [](I budget, int max) {\n    I lo = 0, hi = max;\n    while (lo < hi) {\n  \
    \    I m = (lo + hi + 1) / 2;\n      I tri = m * (m + 1) / 2;\n      if (tri <=\
    \ budget) {\n        lo = m;\n      } else {\n        hi = m - 1;\n      }\n \
    \   }\n    return int(lo);\n  };\n  FatigueWorkPlan out;\n  out.units.resize(a.size());\n\
    \  auto ok = [&](I t, bool write) {\n    int remain = h;\n    for (std::size_t\
    \ i = 0; i < a.size() && remain; ++i) {\n      int v = cap(t / a[i], remain);\n\
    \      if (write) {\n        out.units[i] = v;\n      }\n      remain -= v;\n\
    \    }\n    return !remain;\n  };\n  I lo = 0, hi = 1;\n  while (!ok(hi, false))\
    \ {\n    if (hi == std::numeric_limits<I>::max()) {\n      throw std::overflow_error(\"\
    finish time too large\");\n    }\n    hi = hi > std::numeric_limits<I>::max()\
    \ / 2 ? std::numeric_limits<I>::max() : 2 * hi;\n  }\n  while (lo < hi) {\n  \
    \  I m = lo + (hi - lo) / 2;\n    if (ok(m, false)) {\n      hi = m;\n    } else\
    \ {\n      lo = m + 1;\n    }\n  }\n  ok(lo, true);\n  out.time = lo;\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FatigueLimitedParallelWork.hpp
  requiredBy:
  - tests/sequence_transforms/range2_60.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FatigueLimitedParallelWork.hpp
layout: document
title: "\u4ED5\u4E8B\u6642\u9593\u304C\u4E00\u5358\u4F4D\u3054\u3068\u5897\u3048\u308B\
  \u4E26\u5217\u62C5\u5F53\u8005\u3078\u6574\u6570\u4ED5\u4E8B\u3092\u914D\u308B"
---

担当者 i が第 j 単位を処理するのに $jt_i$ 時間かかる。全員が同時に開始するとき、$H$ 単位の仕事を完了する最短時間と分担を求める。

## API

`eez::daily::fatigue_limited_parallel_work(times,h)`

time と総和が H の非負整数列 units を返す。 各単価は正。H は0以上。正の仕事量で担当者0人は不正。最適時間が int64_t に入らない場合は overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $T$ を答えとして $O(N\log(H+2)\log(T+2))$ 時間、出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FatigueLimitedParallelWork.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=fatigue_limited_parallel_work({2,1,1},4); assert(p.time==3);
}
~~~

## 成立する理由

締切を固定し、三角数を払える最大単位数を各担当者で二分探索する。全員の容量総和が仕事量以上なら達成でき、最小の締切から分担も復元できる。

**関連問題：** [LC3296](https://leetcode.com/problems/minimum-number-of-seconds-to-make-mountain-height-zero/)
