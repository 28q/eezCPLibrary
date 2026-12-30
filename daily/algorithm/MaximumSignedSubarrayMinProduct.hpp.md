---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SubarrayExtremaProfile.hpp
    title: "\u5168\u533A\u9593\u9577\u5225\u306E\u533A\u9593\u6700\u5C0F\u5024\u30FB\
      \u6700\u5927\u5024\u306E\u7DCF\u548C\u3068\u6975\u5024"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_44.cpp
    title: tests/sequence_transforms/range2_44.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumSignedSubarrayMinProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumSignedSubarrayMinProduct.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MaximumSignedSubarrayMinProduct.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumSignedSubarrayMinProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumSignedSubarrayMinProduct.hpp.html\n\
    #pragma once\n#include \"../data-structure/SegmentTree.hpp\"\n#include \"SubarrayExtremaProfile.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SignedSubarrayMinProduct {\n  std::uint64_t product;\n\
    \  int l, r;\n};\ninline std::optional<SignedSubarrayMinProduct>\nmaximum_signed_subarray_min_product(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  using U = std::uint64_t;\n\
    \  using P = std::pair<I, int>;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    return std::nullopt;\n  }\n  int n = int(a.size());\n  SubarrayExtremaProfile<int>\
    \ owner(a);\n  std::vector<P> p(n + 1);\n  for (int j = 0; j < n; ++j) {\n   \
    \ p[j + 1] = {p[j].first + a[j], j + 1};\n  }\n  auto lo = [](P a, P b) { return\
    \ std::min(a, b); };\n  auto hi = [](P a, P b) { return a.first == b.first ? std::min(a,\
    \ b) : std::max(a, b); };\n  SegmentTree<P, decltype(lo)> mn(p, {std::numeric_limits<I>::max(),\
    \ n + 1}, lo);\n  SegmentTree<P, decltype(hi)> mx(p, {std::numeric_limits<I>::min(),\
    \ n + 1}, hi);\n  std::optional<SignedSubarrayMinProduct> best;\n  for (int i\
    \ = 0; i < n; ++i) {\n    auto s = owner.span(i);\n    P l, r;\n    if (a[i] ==\
    \ 0) {\n      l = p[s.left];\n      r = p[i + 1];\n    } else if (a[i] > 0) {\n\
    \      l = mn.fold(s.left, i + 1);\n      r = mx.fold(i + 1, s.right + 1);\n \
    \   } else {\n      l = mx.fold(s.left, i + 1);\n      r = mn.fold(i + 1, s.right\
    \ + 1);\n    }\n    I v = a[i], sum = r.first - l.first;\n    U x = U(v < 0 ?\
    \ -v : v), y = U(sum < 0 ? -sum : sum);\n    if (x && y > std::numeric_limits<U>::max()\
    \ / x) {\n      throw std::overflow_error(\"product exceeds uint64\");\n    }\n\
    \    U prod = x * y;\n    if (!best || prod > best->product ||\n        (prod\
    \ == best->product && std::pair{l.second, r.second} < std::pair{best->l, best->r}))\
    \ {\n      best = SignedSubarrayMinProduct{prod, l.second, r.second};\n    }\n\
    \  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/SubarrayExtremaProfile.hpp
  isVerificationFile: false
  path: daily/algorithm/MaximumSignedSubarrayMinProduct.hpp
  requiredBy:
  - tests/sequence_transforms/range2_44.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumSignedSubarrayMinProduct.hpp
layout: document
title: "\u533A\u9593\u6700\u5C0F\u5024\u3068\u533A\u9593\u548C\u306E\u7A4D\u304C\u6700\
  \u5927\u306B\u306A\u308B\u533A\u9593\u3092\u6C42\u3081\u308B"
---

符号付き整数列の非空連続区間について、区間最小値と区間和の積を最大化する。

## API

`eez::daily::maximum_signed_subarray_min_product(values)`

最大積と達成区間を返す。同じ積なら左端・右端の辞書順。空なら nullopt。 最大積は単項区間により非負。uint64_t に収まらなければ overflow_error。区間は半開。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumSignedSubarrayMinProduct.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=maximum_signed_subarray_min_product({-5,1,-3}); assert(q && q->product==35);
}
~~~

## 成立する理由

最小値を担う位置を一つ固定すると、選び得る左右端は独立した範囲になる。最小値が正なら区間和を最大化し、負なら最小化する。二つの範囲の累積和の極値を照会すれば、負値を含む場合も正しく扱える。

**関連問題：** [LC1856](https://leetcode.com/problems/maximum-subarray-min-product/)
