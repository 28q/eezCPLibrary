---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_47.cpp
    title: tests/sequence_transforms/range2_47.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ClosestCappedSumIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClosestCappedSumIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ClosestCappedSumIndex.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClosestCappedSumIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ClosestCappedSumIndex.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nclass ClosestCappedSumIndex {\n  using I\
    \ = std::int64_t;\n  std::vector<int> v;\n  std::vector<I> p;\n\npublic:\n  struct\
    \ Choice {\n    int cap;\n    I sum;\n  };\n  explicit ClosestCappedSumIndex(std::vector<int>\
    \ a) : v(std::move(a)) {\n    if (v.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    std::sort(v.begin(),\
    \ v.end());\n    if (!v.empty() && v.front() < 0) {\n      throw std::invalid_argument(\"\
    negative element\");\n    }\n    p.resize(v.size() + 1);\n    for (std::size_t\
    \ i = 0; i < v.size(); ++i) {\n      p[i + 1] = p[i] + v[i];\n    }\n  }\n  I\
    \ sum(int cap) const {\n    if (cap < 0) {\n      throw std::invalid_argument(\"\
    negative cap\");\n    }\n    auto j = std::lower_bound(v.begin(), v.end(), cap)\
    \ - v.begin();\n    return p[j] + I(cap) * (I(v.size()) - j);\n  }\n  Choice closest(I\
    \ target) const {\n    if (v.empty() || target <= 0) {\n      return {0, 0};\n\
    \    }\n    if (target >= p.back()) {\n      return {v.back(), p.back()};\n  \
    \  }\n    auto at = [&](std::size_t j) { return p[j] + I(v[j]) * (I(v.size())\
    \ - I(j)); };\n    std::size_t l = 0, r = v.size() - 1;\n    while (l < r) {\n\
    \      auto m = l + (r - l) / 2;\n      if (at(m) >= target) {\n        r = m;\n\
    \      } else {\n        l = m + 1;\n      }\n    }\n    I count = I(v.size()\
    \ - l), floor = (target - p[l]) / count, value = p[l] + floor * count;\n    bool\
    \ up = target - value > count - (target - value);\n    return {int(floor + up),\
    \ value + up * count};\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ClosestCappedSumIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_47.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ClosestCappedSumIndex.hpp
layout: document
title: "\u5168\u8981\u7D20\u3092\u540C\u3058\u4E0A\u9650\u3067\u5207\u308A\u8A70\u3081\
  \u3066\u76EE\u6A19\u548C\u306B\u8FD1\u3065\u3051\u308B"
---

非負整数列に対し、各要素を $\min(a_i,c)$ に置き換える。複数の目標和それぞれについて、変更後の和が最も近い非負整数上限 $c$ を求める。

## API

`eez::daily::ClosestCappedSumIndex(a)`

closest(target) は上限と実際の和、sum(cap) は指定上限での和。 同じ絶対誤差なら小さい上限を選ぶ。空列の答えは常に (0,0)。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、各問 $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/ClosestCappedSumIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ClosestCappedSumIndex q({4,9,3}); assert(q.closest(10).cap==3 && q.sum(4)==11);
}
~~~

## 成立する理由

上限が隣り合うソート値の間にある間、和は残りの個数を傾きとする一次式。累積和を用いて目標を初めて超える区間を二分探索し、その一次式を満たす実数上限の前後の整数を比較する。

**関連問題：** [LC1300](https://leetcode.com/problems/sum-of-mutated-array-closest-to-target/)
