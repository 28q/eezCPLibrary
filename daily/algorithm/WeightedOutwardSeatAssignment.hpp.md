---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_29.cpp
    title: tests/sequence_transforms/range2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedOutwardSeatAssignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedOutwardSeatAssignment.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WeightedOutwardSeatAssignment.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedOutwardSeatAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedOutwardSeatAssignment.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <cstdlib>\n#include <limits>\n#include <numeric>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::int64_t weighted_outward_seat_assignment(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  int n = (int)a.size();\n  for (int w : a) {\n    if (w <\
    \ 0) {\n      throw std::invalid_argument(\"negative weight\");\n    }\n  }\n\
    \  std::vector<int> v(n);\n  std::iota(v.begin(), v.end(), 0);\n  std::sort(v.begin(),\
    \ v.end(), [&](int i, int j) { return a[i] > a[j]; });\n  std::vector<I> dp(n\
    \ + 1);\n  auto extend = [](I z, I extra) {\n    if (z > std::numeric_limits<I>::max()\
    \ - extra) {\n      throw std::overflow_error(\"assignment score\");\n    }\n\
    \    return z + extra;\n  };\n  for (int k = 0; k < n; ++k) {\n    int i = v[k];\n\
    \    std::vector<I> nd(k + 2);\n    for (int l = 0; l <= k; ++l) {\n      int\
    \ r = n - 1 - (k - l);\n      nd[l] = std::max(nd[l], extend(dp[l], I(a[i]) *\
    \ std::abs(i - r)));\n      nd[l + 1] = std::max(nd[l + 1], extend(dp[l], I(a[i])\
    \ * std::abs(i - l)));\n    }\n    dp.swap(nd);\n  }\n  return *std::max_element(dp.begin(),\
    \ dp.end());\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeightedOutwardSeatAssignment.hpp
  requiredBy:
  - tests/sequence_transforms/range2_29.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedOutwardSeatAssignment.hpp
layout: document
title: "\u4E26\u3079\u66FF\u3048\u5F8C\u306E\u91CD\u307F\u4ED8\u304D\u79FB\u52D5\u8DDD\
  \u96E2\u3092\u6700\u5927\u5316\u3059\u308B"
---

各人が一列の元の席を持ち、各人に非負重みがある。全員を一席ずつに割り当て、元と新しい席の距離に重みを掛けた総和を最大化する。

## API

`eez::daily::weighted_outward_seat_assignment(weights)`

最大総和を int64_t で返す。結果が int64_t を超える場合は overflow_error。 重みは非負 int、距離は添字差の絶対値。並びが空なら 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WeightedOutwardSeatAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(weighted_outward_seat_assignment({1,2,3})==9);
}
~~~

## 成立する理由

未配置の最大重みを持つ人の割当先が元位置の右側なら、右端の人と入れ替えても三角不等式で総和は減らない。左側なら左端へ移せる。重い順に処理し、左から使った席数だけを状態にする。

**関連問題：** [ABC163E](https://atcoder.jp/contests/abc163/tasks/abc163_e)
