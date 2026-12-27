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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NonincreasingGapSubsequenceLengths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonincreasingGapSubsequenceLengths.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NonincreasingGapSubsequenceLengths.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonincreasingGapSubsequenceLengths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NonincreasingGapSubsequenceLengths.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <cstdlib>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> nonincreasing_gap_subsequence_lengths(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  auto v\
    \ = a;\n  std::sort(v.begin(), v.end());\n  v.erase(std::unique(v.begin(), v.end()),\
    \ v.end());\n  int d = int(v.size());\n  std::vector<std::vector<I>> gaps(d);\n\
    \  std::vector<std::vector<int>> tree(d);\n  for (int i = 0; i < d; ++i) {\n \
    \   for (int x : v) {\n      gaps[i].push_back(std::abs(I(x) - v[i]));\n    }\n\
    \    auto &p = gaps[i];\n    std::sort(p.begin(), p.end());\n    p.erase(std::unique(p.begin(),\
    \ p.end()), p.end());\n    tree[i].assign(p.size() + 1, 0);\n  }\n  std::vector<bool>\
    \ seen(d);\n  std::vector<int> answer;\n  auto rank = [&](int p, I g) {\n    return\
    \ int(gaps[p].end() - std::lower_bound(gaps[p].begin(), gaps[p].end(), g));\n\
    \  };\n  for (int x : a) {\n    int i = int(std::lower_bound(v.begin(), v.end(),\
    \ x) - v.begin());\n    std::vector<int> add(gaps[i].size() + 1);\n    int best\
    \ = 1;\n    for (int j = 0; j < d; ++j) {\n      if (seen[j]) {\n        I g =\
    \ std::abs(I(x) - v[j]);\n        int prev = 1;\n        for (int t = rank(j,\
    \ g); t > 0; t -= t & -t) {\n          prev = std::max(prev, tree[j][t]);\n  \
    \      }\n        int p = rank(i, g);\n        add[p] = std::max(add[p], prev\
    \ + 1);\n        best = std::max(best, prev + 1);\n      }\n    }\n    for (int\
    \ p = 1; p < int(add.size()); ++p) {\n      if (add[p]) {\n        for (int t\
    \ = p; t < int(tree[i].size()); t += t & -t) {\n          tree[i][t] = std::max(tree[i][t],\
    \ add[p]);\n        }\n      }\n    }\n    seen[i] = true;\n    answer.push_back(best);\n\
    \  }\n  return answer;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NonincreasingGapSubsequenceLengths.hpp
  requiredBy:
  - tests/sequence_transforms/range2_49.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NonincreasingGapSubsequenceLengths.hpp
layout: document
title: "\u96A3\u63A5\u3059\u308B\u5DEE\u306E\u7D76\u5BFE\u5024\u304C\u975E\u5897\u52A0\
  \u3068\u306A\u308B\u6700\u9577\u90E8\u5206\u5217\u3092\u5404\u7D42\u70B9\u3067\u6C42\
  \u3081\u308B"
---

整数列から添字を順に選び、隣り合う採用値の差の絶対値を非増加にする。各位置を終点とする最長長を求める。

## API

`eez::daily::nonincreasing_gap_subsequence_lengths(a)`

出力 [i] は i を最後に採る最長長。全体の答えは要素の最大値。 同じ値や同じ差を続けてもよい。差は 64 ビットで計算し、ラベルの数値幅には依存しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((D^2+ND)\log(D+1))$ 時間、出力以外に $O(D^2)$ 空間（$D$ は相異数）。

## 使用例

~~~cpp
#include "daily/algorithm/NonincreasingGapSubsequenceLengths.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=nonincreasing_gap_subsequence_lengths({16,6,3}); assert(q.back()==3);
}
~~~

## 成立する理由

最後の値と最後の差で状態を分ける。次の差 $g$ 以上の既存差から最長長を得るため、終値ごとに可能な差を逆順圧縮した最大値用 Fenwick 木を使う。同じ入力位置を二度使わないよう反映を一括する。

**関連問題：** [LC3409](https://leetcode.com/problems/longest-subsequence-with-decreasing-adjacent-difference/)
