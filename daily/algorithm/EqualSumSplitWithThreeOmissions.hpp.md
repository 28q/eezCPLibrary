---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_46.cpp
    title: tests/sequence_transforms/range2_46.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualSumSplitWithThreeOmissions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualSumSplitWithThreeOmissions.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualSumSplitWithThreeOmissions.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualSumSplitWithThreeOmissions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualSumSplitWithThreeOmissions.hpp.html\n\
    #pragma once\n#include <array>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<std::array<int, 3>>\n\
    equal_sum_split_with_three_omissions(const std::vector<int> &a) {\n  using I =\
    \ std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  std::vector<I> p(n + 1);\n  for (int i = 0; i < n; ++i) {\n\
    \    p[i + 1] = p[i] + a[i];\n  }\n  for (int j = 3; j + 3 < n; ++j) {\n    std::map<I,\
    \ int> left;\n    for (int i = 1; i + 1 < j; ++i) {\n      if (p[i] == p[j] -\
    \ p[i + 1]) {\n        left.emplace(p[i], i);\n      }\n    }\n    for (int k\
    \ = j + 2; k + 1 < n; ++k) {\n      I z = p[k] - p[j + 1];\n      if (z == p[n]\
    \ - p[k + 1]) {\n        auto it = left.find(z);\n        if (it != left.end())\
    \ {\n          return std::array<int, 3>{it->second, j, k};\n        }\n     \
    \ }\n    }\n  }\n  return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualSumSplitWithThreeOmissions.hpp
  requiredBy:
  - tests/sequence_transforms/range2_46.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualSumSplitWithThreeOmissions.hpp
layout: document
title: "\u4E09\u70B9\u3092\u533A\u5207\u308A\u3068\u3057\u3066\u9664\u304D\u3001\u56DB\
  \u3064\u306E\u533A\u9593\u306E\u548C\u3092\u305D\u308D\u3048\u308B"
---

整数列に対し、三つの添字 $i<j<k$ を取り除いてできる四つの連続区間をすべて非空にし、それぞれの和を等しくできるかを求める。

## API

`eez::daily::equal_sum_split_with_three_omissions(a)`

可能なら区切りの 0 始まり添字を一組返す。不可能なら nullopt。 区切りの三要素はどの区間にも含めない。負数や 0 を許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualSumSplitWithThreeOmissions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=equal_sum_split_with_three_omissions({2,9,2,8,2,7,2}); assert(p && (*p)[1]==3);
}
~~~

## 成立する理由

中央の区切りを固定すると、左二つの和が等しい候補と右二つの和が等しい候補は独立に列挙できる。共通の値を持つ候補があれば十分で、区間和は累積和で得る。

**関連問題：** [LC548](https://leetcode.com/problems/split-array-with-equal-sum/)
