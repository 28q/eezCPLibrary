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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetMinimumSpacingSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsetMinimumSpacingSum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubsetMinimumSpacingSum.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsetMinimumSpacingSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetMinimumSpacingSum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int subset_minimum_spacing_sum(std::vector<int> a, int k) {\n  using I\
    \ = std::int64_t;\n  constexpr I mod = 1000000007;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  if (k < 2 || k > n) {\n    throw std::invalid_argument(\"\
    choose between 2 and n\");\n  }\n  std::sort(a.begin(), a.end());\n  std::vector<I>\
    \ gaps;\n  for (int i = 0; i < n; ++i) {\n    for (int j = 0; j < i; ++j) {\n\
    \      if (a[j] < a[i]) {\n        gaps.push_back(I(a[i]) - a[j]);\n      }\n\
    \    }\n  }\n  std::sort(gaps.begin(), gaps.end());\n  gaps.erase(std::unique(gaps.begin(),\
    \ gaps.end()), gaps.end());\n  I prev = 0, ans = 0;\n  for (I g : gaps) {\n  \
    \  std::vector<int> len(n);\n    for (int i = 0, j = 0; i < n; ++i) {\n      while\
    \ (j < i && I(a[i]) - a[j] >= g) {\n        ++j;\n      }\n      len[i] = j;\n\
    \    }\n    std::vector<I> ways(n, 1), s(n + 1);\n    for (int z = 2; z <= k;\
    \ ++z) {\n      for (int i = 0; i < n; ++i) {\n        s[i + 1] = (s[i] + ways[i])\
    \ % mod;\n      }\n      for (int i = 0; i < n; ++i) {\n        ways[i] = s[len[i]];\n\
    \      }\n    }\n    I cnt = 0;\n    for (I w : ways) {\n      cnt = (cnt + w)\
    \ % mod;\n    }\n    ans = (ans + (g - prev) % mod * cnt) % mod;\n    prev = g;\n\
    \  }\n  return int(ans);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubsetMinimumSpacingSum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_45.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubsetMinimumSpacingSum.hpp
layout: document
title: "\u6307\u5B9A\u500B\u6570\u306E\u5168\u9078\u3073\u65B9\u306B\u3064\u3044\u3066\
  \u6700\u5C0F\u306E\u5024\u9593\u9694\u3092\u5408\u8A08\u3059\u308B"
---

整数列から相異なる $K$ 添字を選ぶ。選んだ値の全ペアの差の絶対値の最小を、その選び方全体で合計する。

## API

`eez::daily::subset_minimum_spacing_sum(a,k)`

答えを $10^9+7$ で割った値。 $2\le K\le N$。等値のペアを含む選び方は 0。$N$ が数十程度に適する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2\log N+DNK)$ 時間、$O(N^2)$ 空間。$D$ は異なる正のペア差の個数。

## 使用例

~~~cpp
#include "daily/algorithm/SubsetMinimumSpacingSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subset_minimum_spacing_sum({1,2,3,4},3)==4);
}
~~~

## 成立する理由

整列すると最小差は隣接ペアに現れる。各正の差 $g$ に対し、間隔をすべて $g$ 以上に保つ組合せを、選択数・最終要素別の DP と累積和で数える。直前のしきい値からの増分を掛けて足すと各組合せは自身の最小差だけ寄与する。

**関連問題：** [LC3098](https://leetcode.com/problems/find-the-sum-of-subsequence-powers/)
