---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_45.cpp
    title: tests/sequence_transforms/range2_45.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneSquaredTermMaxSubarray.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSquaredTermMaxSubarray.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OneSquaredTermMaxSubarray.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSquaredTermMaxSubarray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneSquaredTermMaxSubarray.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct SquaredTermWindow {\n  std::int64_t\
    \ sum;\n  int l, r, squared;\n};\ninline std::optional<SquaredTermWindow> one_squared_term_max_subarray(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  if (!n) {\n    return std::nullopt;\n  }\n  std::vector<I>\
    \ p(n + 1);\n  std::vector<int> high(n + 1, n);\n  for (int i = 0; i < n; ++i)\
    \ {\n    p[i + 1] = p[i] + a[i];\n  }\n  for (int i = n - 1; i >= 0; --i) {\n\
    \    high[i] = p[i] >= p[high[i + 1]] ? i : high[i + 1];\n  }\n  int min_l = 0;\n\
    \  std::optional<SquaredTermWindow> best;\n  for (int i = 0; i < n; ++i) {\n \
    \   if (p[i] < p[min_l]) {\n      min_l = i;\n    }\n    int r = high[i + 1];\n\
    \    I x = a[i], sum = p[r] - p[min_l] + x * x - x;\n    std::array<int, 3> t{min_l,\
    \ r, i};\n    if (!best || sum > best->sum ||\n        (sum == best->sum && t\
    \ < std::array<int, 3>{best->l, best->r, best->squared})) {\n      best = SquaredTermWindow{sum,\
    \ min_l, r, i};\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneSquaredTermMaxSubarray.hpp
  requiredBy:
  - tests/sequence_transforms/range2_45.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneSquaredTermMaxSubarray.hpp
layout: document
title: "\u4E00\u70B9\u3060\u3051\u4E8C\u4E57\u3057\u3066\u9023\u7D9A\u533A\u9593\u306E\
  \u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数列で一点を選びその値を二乗する。その点を含む非空の連続区間のうち、区間和が最大のものを求める。

## API

`eez::daily::one_squared_term_max_subarray(a)`

最大和、半開区間 [l,r)、二乗した添字を返す。 空列は nullopt。同点は (l,r,二乗位置) の辞書順で小さい方。整数では二乗して値は減らないので、全体の非空最大部分和を使う原題の最適値とも一致する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneSquaredTermMaxSubarray.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=one_squared_term_max_subarray({-4,2,-1}); assert(q && q->sum==18 && q->squared==0);
}
~~~

## 成立する理由

二乗位置を $i$ に固定する。右側の最大累積和と左側の最小累積和の差に $a_i^2-a_i$ を足せば最適値。右側を後ろから、左側を前から走査して全位置を比較する。

**関連問題：** [LC1746](https://leetcode.com/problems/maximum-subarray-sum-after-one-operation/)
