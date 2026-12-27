---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayDistinctSquareProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayDistinctSquareProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubarrayDistinctSquareProfile.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayDistinctSquareProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayDistinctSquareProfile.hpp.html\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct DistinctSquareProfile\
    \ {\n  std::vector<int> ending;\n  int total;\n};\ninline DistinctSquareProfile\
    \ subarray_distinct_square_profile(const std::vector<int> &a,\n              \
    \                                                int mod = 1000000007) {\n  using\
    \ I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"invalid modulus\");\n  }\n  std::map<int,\
    \ int> last;\n  RangeFenwickTree<I> f(a.size());\n  DistinctSquareProfile out{{},\
    \ 0};\n  I squares = 0;\n  for (int i = 0; i < int(a.size()); ++i) {\n    int\
    \ &pos = last[a[i]];\n    int l = pos, r = i + 1;\n    squares = (squares + 2\
    \ * (f.sum(l, r) % mod) + r - l) % mod;\n    f.add(l, r, 1);\n    pos = r;\n \
    \   out.ending.push_back(int(squares));\n    out.total = int((out.total + squares)\
    \ % mod);\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SubarrayDistinctSquareProfile.hpp
  requiredBy:
  - tests/sequence_transforms/range2_43.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarrayDistinctSquareProfile.hpp
layout: document
title: "\u5404\u53F3\u7AEF\u3067\u533A\u9593\u306E\u76F8\u7570\u5024\u6570\u306E\u4E8C\
  \u4E57\u3092\u5408\u8A08\u3059\u308B"
---

整数列の各非空区間について、そこに含まれる値の種類数の二乗を考える。右端ごとの和と全体の和を指定法で求める。

## API

`eez::daily::subarray_distinct_square_profile(values,mod=1000000007)`

区間の個数ごとでなく、種類数の二次モーメントを集計する。 法は正 int。空列では合計 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayDistinctSquareProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=subarray_distinct_square_profile({1,2,1}); assert(q.total==15);
}
~~~

## 成立する理由

右端の新しい値の直前出現より後の左端でだけ、種類数 $c$ が 1 増える。その区間で二乗和は $2\sum c+$ 区間長だけ増える。左端ごとの種類数を区間加算・区間和で管理する。

**関連問題：** [LC2916](https://leetcode.com/problems/subarrays-distinct-element-sum-of-squares-ii/)
