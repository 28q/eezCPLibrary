---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedFixedSpanCoverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedFixedSpanCoverage.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WeightedFixedSpanCoverage.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedFixedSpanCoverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedFixedSpanCoverage.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct FixedSpanCoverage {\n  std::int64_t weight;\n  std::vector<int>\
    \ starts;\n};\ninline FixedSpanCoverage weighted_fixed_span_coverage(std::vector<std::pair<int,\
    \ int>> points,\n                                                      std::int64_t\
    \ width, int budget) {\n  using I = std::int64_t;\n  if (width < 0 || budget <\
    \ 0) {\n    throw std::invalid_argument(\"negative span or segment budget\");\n\
    \  }\n  if (points.size() > std::size_t(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"too many locations\");\n  }\n  std::sort(points.begin(),\
    \ points.end());\n  std::vector<int> x;\n  std::vector<I> w;\n  for (auto [p,\
    \ g] : points) {\n    if (g < 0) {\n      throw std::invalid_argument(\"negative\
    \ reward\");\n    }\n    if (x.empty() || x.back() != p) {\n      x.push_back(p);\n\
    \      w.push_back(0);\n    }\n    w.back() += g;\n  }\n  int n = int(x.size()),\
    \ k = std::min(n, budget);\n  std::vector<I> pref(n + 1), dp(n + 1);\n  std::vector<int>\
    \ next(n);\n  for (int i = 0, j = 0; i < n; ++i) {\n    pref[i + 1] = pref[i]\
    \ + w[i];\n    while (j < n && I(x[j]) - x[i] <= width) {\n      ++j;\n    }\n\
    \    next[i] = j;\n  }\n  std::vector<std::vector<bool>> pick(k, std::vector<bool>(n));\n\
    \  for (int t = 0; t < k; ++t) {\n    std::vector<I> z(n + 1);\n    for (int i\
    \ = n - 1; i >= 0; --i) {\n      I take = pref[next[i]] - pref[i] + dp[next[i]];\n\
    \      if (take > z[i + 1]) {\n        pick[t][i] = true;\n        z[i] = take;\n\
    \      } else {\n        z[i] = z[i + 1];\n      }\n    }\n    dp.swap(z);\n \
    \ }\n  FixedSpanCoverage q{dp[0], {}};\n  for (int t = k - 1, i = 0; t >= 0 &&\
    \ i < n;) {\n    if (!pick[t][i]) {\n      ++i;\n    } else {\n      q.starts.push_back(x[i]);\n\
    \      i = next[i];\n      --t;\n    }\n  }\n  return q;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeightedFixedSpanCoverage.hpp
  requiredBy:
  - tests/sequence_transforms/range2_52.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedFixedSpanCoverage.hpp
layout: document
title: "\u56FA\u5B9A\u5E45\u533A\u9593\u3067\u8986\u3046\u70B9\u306E\u91CD\u307F\u3092\
  \u6700\u5927\u5316\u3059\u308B"
---

整数座標上の点と非負の重みが与えられる。幅 $W$ の閉区間を高々 $K$ 本置いて覆える重みの最大値と配置を求める。

## API

`eez::daily::weighted_fixed_span_coverage(points,width,budget)`

weight は最大値、starts は閉区間の左端。重なっても点は一度だけ数える。 同じ座標にある複数の点はまとめる。$W,K\ge0$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 異なる座標数 $D$、$k=\min(K,D)$ として $O(N\log N+kD)$ 時間、$O(N+kD)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WeightedFixedSpanCoverage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=weighted_fixed_span_coverage({ {1,2},{3,3},{7,4} },2,1); assert(q.weight==5 && q.starts.front()==1);
}
~~~

## 成立する理由

未処理で最左の点は不採用にするか、そこから右に延びる区間で覆えばよい。非負のため左へ戻す必要はない。次に覆われない点へ飛ぶDPを本数別に行い、採用フラグを復元する。

**関連問題：** [LC2555](https://leetcode.com/problems/maximize-win-from-two-segments/)
