---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_40.cpp
    title: tests/sequence_transforms/range2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NestedSubsetSumTotals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedSubsetSumTotals.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NestedSubsetSumTotals.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedSubsetSumTotals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NestedSubsetSumTotals.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ nested_subset_sum_totals(const std::vector<int> &a, int s,\n               \
    \                                  int mod = 998244353) {\n  using I = std::int64_t;\n\
    \  if (s < 0 || mod <= 0) {\n    throw std::invalid_argument(\"invalid sum or\
    \ modulus\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2) ||\n      s > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"\
    knapsack too large\");\n  }\n  std::vector<int> v(s + 1);\n  v[0] = 1 % mod;\n\
    \  I empty = v[0];\n  for (int x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"\
    negative weight\");\n    }\n    for (int j = s; j >= 0; --j) {\n      v[j] = int((2\
    \ * I(v[j]) + (j >= x ? v[j - x] : 0)) % mod);\n    }\n    empty = empty * 2 %\
    \ mod;\n  }\n  v[0] = int((v[0] - empty + mod) % mod);\n  return v;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NestedSubsetSumTotals.hpp
  requiredBy:
  - tests/sequence_transforms/range2_40.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NestedSubsetSumTotals.hpp
layout: document
title: "\u5185\u5074\u90E8\u5206\u96C6\u5408\u306E\u548C\u5225\u306B\u5305\u542B\u3059\
  \u308B\u90E8\u5206\u96C6\u5408\u5BFE\u3092\u6570\u3048\u308B"
---

非負整数列の添字から $\varnothing\ne U\subseteq V$ を選ぶ。内側 $U$ の和が $0,\ldots,S$ となる各場合の組数を求める。

## API

`eez::daily::nested_subset_sum_totals(values,s,mod=998244353)`

内側が空の組を除き、指定法で和別の個数を返す。 要素と $S$ は非負、法は正 int。0 の要素による非空の和 0 も含む。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(S+1))$ 時間、$O(S)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NestedSubsetSumTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=nested_subset_sum_totals({1,2},2); assert((q==std::vector<int>{0,2,2}));
}
~~~

## 成立する理由

各添字は内側に入れる、外側だけに入れる、どちらにも入れないの三択。後二者は和を変えず、内側に入れる場合だけ重みを加える。最後に内側が空の $2^N$ 通りを和 0 から引く。

**関連問題：** [ABC169F](https://atcoder.jp/contests/abc169/tasks/abc169_f)
