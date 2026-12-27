---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_35.cpp
    title: tests/sequence_transforms/range2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayResidueEndingSums.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayResidueEndingSums.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubarrayResidueEndingSums.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayResidueEndingSums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayResidueEndingSums.hpp.html\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t>\
    \ subarray_residue_ending_sums(const std::vector<int> &a, int mod) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (mod <= 0) {\n    throw\
    \ std::invalid_argument(\"nonpositive modulus\");\n  }\n  using I = std::int64_t;\n\
    \  int n = int(a.size());\n  std::vector<int> p(n + 1);\n  for (int i = 0; i <\
    \ n; ++i) {\n    int z = int((I(p[i]) + a[i]) % mod);\n    p[i + 1] = z < 0 ?\
    \ z + mod : z;\n  }\n  auto vals = p;\n  std::sort(vals.begin(), vals.end());\n\
    \  vals.erase(std::unique(vals.begin(), vals.end()), vals.end());\n  FenwickTree<int>\
    \ tree(vals.size());\n  int q = 0;\n  I previous = 0;\n  std::vector<I> out;\n\
    \  out.reserve(n);\n  for (int z : p) {\n    auto id =\n        static_cast<std::size_t>(std::lower_bound(vals.begin(),\
    \ vals.end(), z) - vals.begin());\n    if (q) {\n      int larger = q - tree.prefix_sum(id\
    \ + 1);\n      out.push_back(I(q) * z - previous + I(mod) * larger);\n    }\n\
    \    tree.add(id, 1);\n    previous += z;\n    ++q;\n  }\n  return out;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SubarrayResidueEndingSums.hpp
  requiredBy:
  - tests/sequence_transforms/range2_35.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarrayResidueEndingSums.hpp
layout: document
title: "\u5168\u533A\u9593\u306E\u8981\u7D20\u548C\u306E\u5270\u4F59\u3092\u53F3\u7AEF\
  \u5225\u306B\u5408\u8A08\u3059\u308B"
---

整数列と正の法 $M$ が与えられる。各非空連続区間の要素和の非負剰余を、区間の右端ごとに合計する。

## API

`eez::daily::subarray_residue_ending_sums(a,mod)`

各右端ごとの正確な整数和を int64_t で返す。全区間の和はこの列の合計であり、再度 $M$ で割るわけではない。 元列の値は負でもよい。全区間合計の型は呼び出し側で選べる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayResidueEndingSums.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((subarray_residue_ending_sums({4,3,2},5)==std::vector<std::int64_t>{4,5,6}));
}
~~~

## 成立する理由

現在の累積剰余から過去の累積剰余を引く。負になる差にだけ $M$ を足せばよいので、過去の和と現在より大きい剰余の個数を順序統計用の Fenwick 木で更新する。

**関連問題：** [ABC378E](https://atcoder.jp/contests/abc378/tasks/abc378_e)
