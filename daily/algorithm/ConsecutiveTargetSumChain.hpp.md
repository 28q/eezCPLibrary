---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_41.cpp
    title: tests/sequence_transforms/range2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveTargetSumChain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveTargetSumChain.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ConsecutiveTargetSumChain.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveTargetSumChain.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveTargetSumChain.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::optional<std::vector<int>>\nconsecutive_target_sum_chain(const\
    \ std::vector<int> &a, const std::vector<std::int64_t> &targets) {\n  using I\
    \ = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2) ||\n      targets.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"chain too long\");\n  }\n  int n = int(a.size()),\
    \ K = int(targets.size());\n  if (!K) {\n    return std::vector<int>{0};\n  }\n\
    \  if (K > n) {\n    return std::nullopt;\n  }\n  std::vector<I> p(n + 1);\n \
    \ for (int i = 0; i < n; ++i) {\n    p[i + 1] = p[i] + a[i];\n  }\n  std::vector<std::vector<int>>\
    \ take(K, std::vector<int>(n + 1, -1));\n  std::vector<unsigned char> ok(n + 1,\
    \ 1);\n  for (int j = K - 1; j >= 0; --j) {\n    std::map<I, int> next;\n    std::vector<unsigned\
    \ char> can(n + 1);\n    I d = targets[j];\n    for (int i = n - 1; i >= 0; --i)\
    \ {\n      if (ok[i + 1]) {\n        next[p[i + 1]] = i + 1;\n      }\n      if\
    \ ((d > 0 && p[i] > std::numeric_limits<I>::max() - d) ||\n          (d < 0 &&\
    \ p[i] < std::numeric_limits<I>::min() - d)) {\n        continue;\n      }\n \
    \     auto pos = next.find(p[i] + d);\n      if (pos != next.end()) {\n      \
    \  can[i] = 1;\n        take[j][i] = pos->second;\n      }\n    }\n    ok.swap(can);\n\
    \  }\n  int st = 0;\n  while (st <= n && !ok[st]) {\n    ++st;\n  }\n  if (st\
    \ > n) {\n    return std::nullopt;\n  }\n  std::vector<int> v{st};\n  for (int\
    \ j = 0; j < K; ++j) {\n    v.push_back(take[j][v.back()]);\n  }\n  return v;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ConsecutiveTargetSumChain.hpp
  requiredBy:
  - tests/sequence_transforms/range2_41.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConsecutiveTargetSumChain.hpp
layout: document
title: "\u6307\u5B9A\u3057\u305F\u548C\u3092\u9806\u306B\u6301\u3064\u96A3\u63A5\u533A\
  \u9593\u5217\u3092\u5FA9\u5143\u3059\u308B"
---

整数列と目標和の列が与えられる。空でない区間を隙間なく順に取り、それぞれの和が指定順になる境界列を一つ求める。

## API

`eez::daily::consecutive_target_sum_chain(values,targets)`

0 始まりの境界列を辞書順最小で返す。実現不能なら nullopt。 負値・0・負の目標和を許す。目標列が空なら境界 {0}。入力列の値は int、目標は int64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $K>0$ で $O(NK\log N)$ 時間、復元用に $O(NK)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ConsecutiveTargetSumChain.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=consecutive_target_sum_chain({1,-1,2,3},{0,2,3}); assert((q && *q==std::vector<int>{0,2,3,4}));
}
~~~

## 成立する理由

右端から順に実現可能な次の境界を記録する。累積和が現在値＋今回の目標と一致する厳密に後方の境界のうち、残りも達成可能な最小位置を使えば辞書順最小が得られる。

**関連問題：** [ABC265D](https://atcoder.jp/contests/abc265/tasks/abc265_d)
