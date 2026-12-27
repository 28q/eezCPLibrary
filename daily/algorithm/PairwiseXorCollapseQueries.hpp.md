---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_43.cpp
    title: tests/sequence_transforms/range2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairwiseXorCollapseQueries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairwiseXorCollapseQueries.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PairwiseXorCollapseQueries.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairwiseXorCollapseQueries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairwiseXorCollapseQueries.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct XorCollapseWindow {\n  std::uint32_t\
    \ value;\n  int l, r;\n};\ninline std::vector<XorCollapseWindow>\npairwise_xor_collapse_queries(const\
    \ std::vector<std::uint32_t> &a,\n                              const std::vector<std::pair<int,\
    \ int>> &qs) {\n  if (std::max(a.size(), qs.size()) > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"table too large\");\n  }\n  int n = int(a.size());\n\
    \  std::vector<std::vector<std::pair<int, int>>> bucket(n);\n  for (int t = 0;\
    \ t < int(qs.size()); ++t) {\n    auto [l, r] = qs[t];\n    if (l < 0 || r <=\
    \ l || r > n) {\n      throw std::out_of_range(\"nonempty range required\");\n\
    \    }\n    bucket[l].emplace_back(r - 1, t);\n  }\n  std::vector<XorCollapseWindow>\
    \ ans(qs.size()), best(n);\n  if (qs.empty()) {\n    return ans;\n  }\n  std::vector<std::uint32_t>\
    \ v(n);\n  auto better = [](XorCollapseWindow x, XorCollapseWindow y) {\n    if\
    \ (x.value != y.value) {\n      return x.value > y.value ? x : y;\n    }\n   \
    \ return std::pair{x.l, x.r} < std::pair{y.l, y.r} ? x : y;\n  };\n  for (int\
    \ l = n - 1; l >= 0; --l) {\n    v[l] = a[l];\n    best[l] = {v[l], l, l + 1};\n\
    \    for (int r = l + 1; r < n; ++r) {\n      v[r] ^= v[r - 1];\n      best[r]\
    \ = better(better(best[r], best[r - 1]), {v[r], l, r + 1});\n    }\n    for (auto\
    \ [r, i] : bucket[l]) {\n      ans[i] = best[r];\n    }\n  }\n  return ans;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairwiseXorCollapseQueries.hpp
  requiredBy:
  - tests/sequence_transforms/range2_43.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairwiseXorCollapseQueries.hpp
layout: document
title: "\u533A\u9593\u5185\u306E\u90E8\u5206\u5217\u3092\u96A3\u63A5 XOR \u3067\u7573\
  \u307F\u8FBC\u3093\u3060\u6700\u5927\u5024\u3092\u6C42\u3081\u308B"
---

非負整数列に対し、指定区間の中で非空の連続部分区間を一つ選ぶ。隣接二項を一斉に XOR して列を一項短くする操作を繰り返した終値の最大を求める。

## API

`eez::daily::pairwise_xor_collapse_queries(values,ranges)`

各半開照会区間について、最大値と達成区間を返す。同点は左端・右端の辞書順。 値は uint32_t。各範囲は $0\le l<r\le N$。単なる全要素 XOR や好きな二点の XOR 最大値ではない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2+Q)$ 時間、$O(N+Q)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/PairwiseXorCollapseQueries.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=pairwise_xor_collapse_queries({2,8,4,32,16,1},{ {0,3},{1,5},{0,6} }); assert(q[0].value==12 && q[1].value==60 && q[2].value==60);
}
~~~

## 成立する理由

区間の終値は、右端を除く区間と左端を除く区間の終値の XOR である。区間内最大はその二つの区間内最大と両端を含む終値の三者で決まる。照会を左端別にまとめ、二次表を一行だけで更新する。

**関連問題：** [LC3277](https://leetcode.com/problems/maximum-xor-score-subarray-queries/)
