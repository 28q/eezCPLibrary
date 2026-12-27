---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_29.cpp
    title: tests/sequence_transforms/range2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualExtremeThreeBlockCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualExtremeThreeBlockCuts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualExtremeThreeBlockCuts.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualExtremeThreeBlockCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualExtremeThreeBlockCuts.hpp.html\n\
    #pragma once\n#include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct EqualExtremeThreeCuts {\n  std::int64_t count = 0;\n  std::vector<std::array<int,\
    \ 3>> ranges;\n};\ninline EqualExtremeThreeCuts equal_extreme_three_block_cuts(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  int n = int(a.size());\n  if (n < 3) {\n    return {};\n\
    \  }\n  auto mn = [](I x, I y) { return std::min(x, y); };\n  SegmentTree<I, decltype(mn)>\
    \ tree(std::vector<I>(a.begin(), a.end()),\n                                 \
    \   std::numeric_limits<I>::max(), mn);\n  auto suf = a;\n  for (int i = n - 2;\
    \ i >= 0; --i) {\n    suf[i] = std::max(suf[i], suf[i + 1]);\n  }\n  EqualExtremeThreeCuts\
    \ out;\n  int p = a[0];\n  for (int l = 1; l + 1 < n; ++l) {\n    p = std::max(p,\
    \ a[l - 1]);\n    auto [f, g] = std::equal_range(suf.begin(), suf.end(), p, std::greater<int>());\n\
    \    int lo = std::max(int(f - suf.begin()), int(tree.max_right(l, [&](I z) {\
    \ return z > p; })) + 1);\n    int hi =\n        std::min(int(g - suf.begin()),\
    \ int(tree.max_right(l, [&](I z) { return z >= p; })) + 1);\n    if (lo < hi)\
    \ {\n      out.count += hi - lo;\n      out.ranges.push_back({l, lo, hi});\n \
    \   }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EqualExtremeThreeBlockCuts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_29.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualExtremeThreeBlockCuts.hpp
layout: document
title: "\u5DE6\u53F3\u306E\u6700\u5927\u5024\u3068\u4E2D\u592E\u306E\u6700\u5C0F\u5024\
  \u304C\u63C3\u3046\u4E09\u5206\u5272\u3092\u5217\u6319\u3059\u308B"
---

整数列を空でない三つの連続区間に切る。左と右の最大値が中央の最小値と等しくなる全ての切り方を、圧縮して求める。

## API

`eez::daily::equal_extreme_three_block_cuts(a)`

各候補は一つ目の切断端 $l$ と、二つ目の切断端の半開範囲 $[r_0,r_1)$。切り方の総数も返す。 切断位置は 0 始まりの半開区間の境界。空の範囲は返さない。値は任意の int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualExtremeThreeBlockCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=equal_extreme_three_block_cuts({2,2,2,2}); assert(p.count==3 && p.ranges.size()==2);
}
~~~

## 成立する理由

左の切断を固定し、その最大値を $p$ とする。中央が初めて $p$ 以下を含む点と、初めて $p$ 未満を含む点を区間最小木で求めれば、中央最小が $p$ の切断範囲が定まる。右区間最大が $p$ になる連続範囲と交差させる。

**関連問題：** [CF1454F](https://codeforces.com/problemset/problem/1454/F)
