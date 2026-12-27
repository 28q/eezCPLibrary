---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_48.cpp
    title: tests/sequence_transforms/range2_48.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularMaximinCutParticipation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularMaximinCutParticipation.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CircularMaximinCutParticipation.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularMaximinCutParticipation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularMaximinCutParticipation.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct CircularMaximinCuts {\n  std::int64_t minimum;\n  std::vector<bool>\
    \ can_start;\n};\ninline CircularMaximinCuts circular_maximin_cut_participation(const\
    \ std::vector<int> &a, int k) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 4)) {\n    throw std::length_error(\"ring too long\");\n  }\n  int n = int(a.size());\n\
    \  if (k < 2 || k > n) {\n    throw std::invalid_argument(\"require 2..n parts\"\
    );\n  }\n  I total = 0;\n  for (int x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"\
    negative mass\");\n    }\n    total += x;\n  }\n  int size = 2 * n, inf = size\
    \ + 1;\n  auto starts = [&](I minimum) {\n    std::vector<int> next(inf + 1, inf),\
    \ jump(inf + 1), at(n);\n    std::iota(at.begin(), at.end(), 0);\n    I sum =\
    \ 0;\n    for (int l = 0, r = 0; l < size; ++l) {\n      while (r < size && (l\
    \ == r || sum < minimum)) {\n        sum += a[(r++) % n];\n      }\n      if (sum\
    \ >= minimum && r > l) {\n        next[l] = r;\n      }\n      sum -= a[l % n];\n\
    \    }\n    for (int p = k; p; p >>= 1) {\n      if (p & 1) {\n        for (int\
    \ &x : at) {\n          x = next[x];\n        }\n      }\n      if (p > 1) {\n\
    \        for (int i = 0; i <= inf; ++i) {\n          jump[i] = next[next[i]];\n\
    \        }\n        next.swap(jump);\n      }\n    }\n    std::vector<bool> ok(n);\n\
    \    for (int i = 0; i < n; ++i) {\n      ok[i] = at[i] <= i + n;\n    }\n   \
    \ return ok;\n  };\n  I lo = 0, hi = total / k;\n  while (lo < hi) {\n    I m\
    \ = lo + (hi - lo + 1) / 2;\n    auto v = starts(m);\n    if (std::find(v.begin(),\
    \ v.end(), true) != v.end()) {\n      lo = m;\n    } else {\n      hi = m - 1;\n\
    \    }\n  }\n  return {lo, starts(lo)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CircularMaximinCutParticipation.hpp
  requiredBy:
  - tests/sequence_transforms/range2_48.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularMaximinCutParticipation.hpp
layout: document
title: "\u5186\u74B0\u306E\u5206\u5272\u7247\u306E\u6700\u5C0F\u91CD\u307F\u3092\u6700\
  \u5927\u306B\u3057\u3001\u4F7F\u3048\u308B\u5207\u308C\u76EE\u3092\u6C42\u3081\u308B"
---

非負重みの円環を $K$ 個の非空な連続片に分ける。各片の重みの最小を最大化し、最適な分け方のどれかで使える切れ目をすべて求める。

## API

`eez::daily::circular_maximin_cut_participation(a,k)`

minimum は最適値、can_start[i] は要素 i の直前を最適解の境界にできるか。 $2\le K\le N$。一周を必ず全配分。長さは $\mathrm{INT\_MAX}/4$ 以下。

**計算量：** $O(N\log K\,(1+\log(1+W/K)))$ 時間、$O(N)$ 空間。$W$ は重み総和。

## 使用例

~~~cpp
#include "daily/algorithm/CircularMaximinCutParticipation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=circular_maximin_cut_participation({2,2,2,2},2); assert(q.minimum==4 && q.can_start[3]);
}
~~~

## 成立する理由

下限を固定して各始点から最短の合法片を取る。二周列上でその遷移をちょうど $K$ 回適用し一周内なら、余りは最後の片へ含められる。遷移の二乗と二分探索を使い、最適値でもう一度全始点を判定する。

**関連問題：** [ABC370F](https://atcoder.jp/contests/abc370/tasks/abc370_f)
