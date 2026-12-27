---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/DualSegmentTree.hpp
    title: "\u53CC\u5BFE\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u9806\u5E8F\u4ED8\
      \u304D\u533A\u9593\u4F5C\u7528\u3068\u4E00\u70B9\u53D6\u5F97\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_30.cpp
    title: tests/sequence_transforms/range2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSingleOverwriteExpectation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformSingleOverwriteExpectation.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UniformSingleOverwriteExpectation.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformSingleOverwriteExpectation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSingleOverwriteExpectation.hpp.html\n\
    #pragma once\n#include \"../data-structure/DualSegmentTree.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\n\
    uniform_single_overwrite_expectation(const std::vector<int> &a,\n            \
    \                         const std::vector<std::array<int, 3>> &operations) {\n\
    \  constexpr int M = 998244353;\n  using I = std::int64_t;\n  using F = std::array<int,\
    \ 2>;\n  if (a.size() >= M) {\n    throw std::length_error(\"field denominator\
    \ domain\");\n  }\n  int n = int(a.size());\n  std::vector<int> v = a, inv(n +\
    \ 1);\n  auto norm = [](int x) {\n    int r = x % M;\n    return r < 0 ? r + M\
    \ : r;\n  };\n  for (int &x : v) {\n    x = norm(x);\n  }\n  auto map = [](F f,\
    \ int x) { return int((I(f[0]) * x + f[1]) % M); };\n  auto compose = [](F f,\
    \ F g) {\n    return F{int(I(f[0]) * g[0] % M), int((I(f[0]) * g[1] + f[1]) %\
    \ M)};\n  };\n  auto tree = make_dual_segment_tree<F>(std::move(v), map, compose);\n\
    \  if (n) {\n    inv[1] = 1;\n  }\n  for (int i = 2; i <= n; ++i) {\n    inv[i]\
    \ = int(M - I(M / i) * inv[M % i] % M);\n  }\n  for (auto [l, r, x] : operations)\
    \ {\n    if (l < 0 || l >= r || r > n) {\n      throw std::out_of_range(\"invalid\
    \ nonempty interval\");\n    }\n    int z = inv[r - l];\n    tree.apply(l, r,\
    \ F{(M + 1 - z) % M, int(I(norm(x)) * z % M)});\n  }\n  std::vector<int> out(n);\n\
    \  for (int i = 0; i < n; ++i) {\n    out[i] = tree.get(i);\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/DualSegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/UniformSingleOverwriteExpectation.hpp
  requiredBy:
  - tests/sequence_transforms/range2_30.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformSingleOverwriteExpectation.hpp
layout: document
title: "\u533A\u9593\u306E\u4E00\u8981\u7D20\u3092\u4E00\u69D8\u306B\u9078\u3076\u4E0A\
  \u66F8\u304D\u5F8C\u306E\u671F\u5F85\u5024"
---

各操作で半開区間内から一つの添字を独立に一様に選び、指定値で上書きする。全操作後の各要素の期待値を求める。

## API

`eez::daily::uniform_single_overwrite_expectation(a,operations)`

項目ごとの期待値を素数 998244353 上で返す。乱択シミュレーションは不要。 操作の形式は {l,r,x}、0 始まりで l<r。値は任意の int。$N<998244353$ とする。

**計算量：** $O((N+Q)\log N)$ 時間、$O(N)$ 作業空間。

## 使用例

~~~cpp
#include "daily/algorithm/UniformSingleOverwriteExpectation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=uniform_single_overwrite_expectation({3,5},{ {0,2,7},{1,2,-1} }); assert((p==std::vector<int>{5,998244352}));
}
~~~

## 成立する理由

長さ $d$ の区間への更新では期待値 $e$ が $((d-1)e+x)/d$ に変わる。区間ごとにこのアフィン変換を時系列順に合成し、各点に作用させる。

**関連問題：** [ABC332F](https://atcoder.jp/contests/abc332/tasks/abc332_f)
