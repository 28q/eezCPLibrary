---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_39.cpp
    title: tests/sequence_transforms/range2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SparseBlockedStrideWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseBlockedStrideWalk.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SparseBlockedStrideWalk.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseBlockedStrideWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SparseBlockedStrideWalk.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline bool sparse_blocked_stride_walk(std::int64_t\
    \ n, int a, int b,\n                                       std::vector<std::pair<std::int64_t,\
    \ std::int64_t>> blocked) {\n  using I = std::int64_t;\n  using U = std::uint64_t;\n\
    \  if (n < 1 || a < 1 || b < a || b > 32) {\n    throw std::invalid_argument(\"\
    invalid board or jump range\");\n  }\n  if (blocked.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many gaps\");\n  }\n  for (auto [l,\
    \ r] : blocked) {\n    if (l < 0 || r < l || r > n) {\n      throw std::invalid_argument(\"\
    bad interval\");\n    }\n  }\n  std::sort(blocked.begin(), blocked.end());\n \
    \ U cap = (U(1) << b) - 1;\n  std::vector<std::vector<U>> powers;\n  std::vector<U>\
    \ row(b);\n  for (int i = 0; i < b; ++i) {\n    row[i] = ((U(1) << (i + 1)) &\
    \ cap) | (i >= a - 1 ? 1 : 0);\n  }\n  auto apply = [](const std::vector<U> &t,\
    \ U x) {\n    U v = 0;\n    while (x) {\n      int i = std::countr_zero(x);\n\
    \      v |= t[i];\n      x &= x - 1;\n    }\n    return v;\n  };\n  for (U t =\
    \ U(n); t; t >>= 1) {\n    powers.push_back(row);\n    std::vector<U> next(b);\n\
    \    for (int i = 0; i < b; ++i) {\n      next[i] = apply(row, row[i]);\n    }\n\
    \    row.swap(next);\n  }\n  U state = 1;\n  auto good = [&](I steps) {\n    for\
    \ (int p = 0; steps; steps /= 2, ++p) {\n      if (steps % 2) {\n        state\
    \ = apply(powers[p], state);\n      }\n    }\n  };\n  I current = 1;\n  for (auto\
    \ [l, r] : blocked) {\n    if (l == r) {\n      continue;\n    }\n    if (l ==\
    \ 0) {\n      return false;\n    }\n    if (r <= current) {\n      continue;\n\
    \    }\n    if (l > current) {\n      good(l - current);\n      current = l;\n\
    \    }\n    I count = r - current;\n    state = count >= b ? 0 : (state << count)\
    \ & cap;\n    current = r;\n    if (!state) {\n      return false;\n    }\n  }\n\
    \  good(n - current);\n  return (state & 1) != 0;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SparseBlockedStrideWalk.hpp
  requiredBy:
  - tests/sequence_transforms/range2_39.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SparseBlockedStrideWalk.hpp
layout: document
title: "\u9577\u5927\u306A\u5217\u306B\u6563\u5728\u3059\u308B\u7981\u6B62\u533A\u9593\
  \u3092\u907F\u3051\u3066\u6B69\u5E45\u7BC4\u56F2\u5185\u3067\u9032\u3080"
---

$N$ マスの直線に禁止区間がある。常に $A$ 以上 $B$ 以下の整数だけ右へ進むとき、禁止マスに降りずに 0 から $N-1$ に到達できるか判定する。

## API

`eez::daily::sparse_blocked_stride_walk(n,a,b,blocked)`

列全体を展開せず、禁止区間の端と長い空白を処理して可否を返す。 $N>0,1\le A\le B\le32$。禁止区間は 0 始まり半開で、重複・空・未整列も可。

**計算量：** $K$ 区間に対し $O(K\log K+(B^2+KB)\log N)$ 時間、$O(K+B\log N)$ 空間（$B$ ビットは機械語）。

## 使用例

~~~cpp
#include "daily/algorithm/SparseBlockedStrideWalk.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(sparse_blocked_stride_walk(6,2,3,{ {1,2},{4,5} }));
}
~~~

## 成立する理由

直近 $B$ マスの到達状態をビット集合で持つ。安全なマス一歩の遷移は各ビットの行先集合の和集合なので合成でき、連続安全区間を二進累乗で飛ばせる。禁止区間では新しい到達点が生じないため情報をシフトするだけでよい。

**関連問題：** [ABC388F](https://atcoder.jp/contests/abc388/tasks/abc388_f)
