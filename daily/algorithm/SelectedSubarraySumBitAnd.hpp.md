---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_49.cpp
    title: tests/sequence_transforms/range2_49.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SelectedSubarraySumBitAnd.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelectedSubarraySumBitAnd.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SelectedSubarraySumBitAnd.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelectedSubarraySumBitAnd.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SelectedSubarraySumBitAnd.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct SelectedSumBitAnd {\n  std::uint64_t\
    \ mask;\n  std::vector<std::pair<int, int>> intervals;\n};\ninline SelectedSumBitAnd\
    \ selected_subarray_sum_bit_and(const std::vector<int> &a, std::size_t k) {\n\
    \  using U = std::uint64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  if (k == 0 || k > U(n) * (n + 1) / 2) {\n    throw std::invalid_argument(\"\
    invalid selection size\");\n  }\n  std::vector<U> pre(n + 1);\n  for (int i =\
    \ 0; i < n; ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    negative input\");\n    }\n    pre[i + 1] = pre[i] + U(a[i]);\n  }\n  std::vector<U>\
    \ sums;\n  for (int r = 1; r <= n; ++r) {\n    for (int l = 0; l < r; ++l) {\n\
    \      sums.push_back(pre[r] - pre[l]);\n    }\n  }\n  U mask = 0;\n  for (int\
    \ b = int(std::bit_width(pre[n])) - 1; b >= 0; --b) {\n    U z = mask | (U(1)\
    \ << b);\n    if (std::size_t(std::count_if(sums.begin(), sums.end(), [&](U s)\
    \ { return (s & z) == z; })) >=\n        k) {\n      mask = z;\n    }\n  }\n \
    \ SelectedSumBitAnd q{mask, {}};\n  for (int r = 1; r <= n && q.intervals.size()\
    \ < k; ++r) {\n    for (int l = 0; l < r && q.intervals.size() < k; ++l) {\n \
    \     if (((pre[r] - pre[l]) & mask) == mask) {\n        q.intervals.emplace_back(l,\
    \ r);\n      }\n    }\n  }\n  return q;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SelectedSubarraySumBitAnd.hpp
  requiredBy:
  - tests/sequence_transforms/range2_49.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SelectedSubarraySumBitAnd.hpp
layout: document
title: "\u5168\u533A\u9593\u548C\u304B\u3089\u7570\u306A\u308BK\u533A\u9593\u3092\u9078\
  \u3093\u3060AND\u3092\u6700\u5927\u306B\u3059\u308B"
---

非負整数列の非空連続区間から相異なる $K$ 個を選ぶ。各区間の和のビット AND を最大化する。

## API

`eez::daily::selected_subarray_sum_bit_and(a,k)`

最大 AND とそれを実現する $K$ 個の半開区間。区間の重なりは許す。 $1\le K\le N(N+1)/2$。区間和を列挙するため短めの配列向け。CF981D の全体分割とは異なり、未選択・重なりを許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((B+1)N^2)$ 時間、$O(N^2)$ 空間。$B$ は総和のビット数。

## 使用例

~~~cpp
#include "daily/algorithm/SelectedSubarraySumBitAnd.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=selected_subarray_sum_bit_and({1,2,3},2); assert(q.mask==4 && q.intervals.size()==2);
}
~~~

## 成立する理由

指定ビットがすべて立つ区間和が $K$ 個以上あれば、そのビットを残せる。この判定で上位ビットから順に確定する。最後に残った区間から $K$ 個を取れば最大 AND の証人となる。

**関連問題：** [DWACON5th予選B](https://atcoder.jp/contests/dwacon5th-prelims/tasks/dwacon5th_prelims_b)
