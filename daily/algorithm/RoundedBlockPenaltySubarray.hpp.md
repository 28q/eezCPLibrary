---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_26.cpp
    title: tests/sequence_transforms/range2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedBlockPenaltySubarray.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedBlockPenaltySubarray.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RoundedBlockPenaltySubarray.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedBlockPenaltySubarray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedBlockPenaltySubarray.hpp.html\n\
    #pragma once\n#include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct RoundedPenaltySlice\
    \ {\n  std::int64_t score = 0;\n  int l = 0, r = 0;\n};\ninline RoundedPenaltySlice\
    \ rounded_block_penalty_subarray(const std::vector<int> &a, int m, int k) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I = std::int64_t;\n\
    \  using P = std::pair<I, int>;\n  if (m < 1 || k < 0) {\n    throw std::invalid_argument(\"\
    invalid charge\");\n  }\n  int n = (int)a.size(), d = std::min(n + 1, m);\n  const\
    \ P nil{std::numeric_limits<I>::max(), -1};\n  auto op = [](const P &x, const\
    \ P &y) { return std::min(x, y); };\n  SegmentTree<P, decltype(op)> tr(d, nil,\
    \ op);\n  tr.set(0, {0, 0});\n  I s = 0;\n  RoundedPenaltySlice out;\n  for (int\
    \ r = 1; r <= n; ++r) {\n    s += a[r - 1];\n    I v = s - static_cast<I>(r /\
    \ m) * k;\n    int b = r % m;\n    P l = tr.fold(0, b), h = tr.fold(b, d);\n \
    \   if (l.second >= 0) {\n      I score = v - l.first - k;\n      if (score >\
    \ out.score) {\n        out = {score, l.second, r};\n      }\n    }\n    if (h.second\
    \ >= 0) {\n      I score = v - h.first;\n      if (score > out.score) {\n    \
    \    out = {score, h.second, r};\n      }\n    }\n    tr.set(b, std::min(tr.get(b),\
    \ P{v, r}));\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RoundedBlockPenaltySubarray.hpp
  requiredBy:
  - tests/sequence_transforms/range2_26.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoundedBlockPenaltySubarray.hpp
layout: document
title: "\u4E00\u5B9A\u9577\u3054\u3068\u306E\u5207\u4E0A\u3052\u8AB2\u91D1\u3092\u5F15\
  \u3044\u305F\u6700\u9069\u9023\u7D9A\u533A\u9593\u3092\u6C42\u3081\u308B"
---

整数列の両端を削って連続区間を残す。長さ $s$ のとき課金は $K\lceil s/M\rceil$。元の区間和から課金を引いた値を最大化する。

## API

`eez::daily::rounded_block_penalty_subarray(a,m,k)`

最大得点と0始まり半開区間。空区間は得点零。 $M>0$、$K\ge0$ は int。$M$ が列長を超えても値域に比例しては確保しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $D=\min(M,N+1)$ として $O(N\log D)$ 時間、$O(D)$ 空間（$D=1$ は線形）。

## 使用例

~~~cpp
#include "daily/algorithm/RoundedBlockPenaltySubarray.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=rounded_block_penalty_subarray({2,-4,15,-3,4,8,3},3,10); assert(p.score==7);
}
~~~

## 成立する理由

切れ目 $i$ には補正累積和 $S_i-K\lfloor i/M\rfloor$ を使う。左端の余りが右端の余りより小さい場合だけ追加課金一回。左右の余り範囲それぞれから最小補正値とその添字を引く。

**関連問題：** [CF1197D](https://codeforces.com/contest/1197/problem/D)
