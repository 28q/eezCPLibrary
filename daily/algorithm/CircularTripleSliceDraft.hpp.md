---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_06.cpp
    title: tests/sequence_transforms/range2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularTripleSliceDraft.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularTripleSliceDraft.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularTripleSliceDraft.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularTripleSliceDraft.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularTripleSliceDraft.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ circular_triple_slice_draft(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  if (n % 3) {\n    throw std::invalid_argument(\"\
    length not divisible by 3\");\n  }\n  if (!n) {\n    return 0;\n  }\n  int k =\
    \ n / 3;\n  auto line = [&](int l, int r) {\n    constexpr auto neg = std::numeric_limits<std::int64_t>::min();\n\
    \    std::vector<std::int64_t> prev(k + 1, neg), old = prev, now = prev;\n   \
    \ prev[0] = old[0] = 0;\n    for (int i = l; i < r; ++i) {\n      now = prev;\n\
    \      for (int j = 1; j <= k; ++j) {\n        if (old[j - 1] != neg) {\n    \
    \      now[j] = std::max(now[j], old[j - 1] + a[i]);\n        }\n      }\n   \
    \   old.swap(prev);\n      prev.swap(now);\n    }\n    return prev[k];\n  };\n\
    \  return std::max(line(0, n - 1), line(1, n));\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularTripleSliceDraft.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularTripleSliceDraft.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ circular_triple_slice_draft(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  if (n % 3) {\n    throw std::invalid_argument(\"\
    length not divisible by 3\");\n  }\n  if (!n) {\n    return 0;\n  }\n  int k =\
    \ n / 3;\n  auto line = [&](int l, int r) {\n    constexpr auto neg = std::numeric_limits<std::int64_t>::min();\n\
    \    std::vector<std::int64_t> prev(k + 1, neg), old = prev, now = prev;\n   \
    \ prev[0] = old[0] = 0;\n    for (int i = l; i < r; ++i) {\n      now = prev;\n\
    \      for (int j = 1; j <= k; ++j) {\n        if (old[j - 1] != neg) {\n    \
    \      now[j] = std::max(now[j], old[j - 1] + a[i]);\n        }\n      }\n   \
    \   old.swap(prev);\n      prev.swap(now);\n    }\n    return prev[k];\n  };\n\
    \  return std::max(line(0, n - 1), line(1, n));\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CircularTripleSliceDraft.hpp
  requiredBy:
  - tests/sequence_transforms/range2_06.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularTripleSliceDraft.hpp
layout: document
title: "\u5186\u74B0\u3067\u9078\u3093\u3060\u8981\u7D20\u3068\u4E21\u96A3\u3092\u524A\
  \u9664\u3059\u308B\u9078\u629E\u5024\u7DCF\u548C\u306E\u6700\u5927\u5316"
---

3M 個の整数を円環上に並べる。一点を選んでその値を得点に加え、その時点で残存する両隣とともに3点を削除する。M 回で得られる得点和を最大化する。

## API

`eez::daily::circular_triple_slice_draft(a)`

最大得点。負値を含んでも全ラウンドを行う。 長さは 3 の倍数。不一致は `invalid_argument`。長さ 0 の得点は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2)$、補助領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/CircularTripleSliceDraft.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(circular_triple_slice_draft({1,2,3,4,5,6})==10);
}
~~~

## 成立する理由

採用点は元の円環で隣接できない。逆に $M$ 個の非隣接な採用点を固定すると、非採用点が $2M$ 個なので採用点間の隙間が 2 以上の箇所がある。そこに隣接する採用点を選べば、両側の空きを一個ずつ消しても、その両隣にいた別の採用点同士が隣接しない。帰納的に採用可能。よって円環の正確に $M$ 個の非隣接点の最大重みを、先頭または末尾を除いた二つの区間で解けばよい。

**関連問題：** [LC1388](https://leetcode.com/problems/pizza-with-3n-slices/)
