---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_60.cpp
    title: tests/sequence_transforms/range2_60.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BatchedQuarterReductionRounds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BatchedQuarterReductionRounds.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BatchedQuarterReductionRounds.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BatchedQuarterReductionRounds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BatchedQuarterReductionRounds.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<std::uint64_t>\nbatched_quarter_reduction_rounds(const\
    \ std::vector<std::pair<std::uint32_t, std::uint32_t>> &a) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  auto prefix = [](std::uint64_t\
    \ x) {\n    std::uint64_t s = 0;\n    for (std::uint64_t z = 1; z <= x; z *= 4)\
    \ {\n      s += x - z + 1;\n    }\n    return s;\n  };\n  std::vector<std::uint64_t>\
    \ out;\n  for (auto [l, r] : a) {\n    if (l == 0 || l >= r) {\n      throw std::invalid_argument(\"\
    expected 1 <= l < r\");\n    }\n    auto total = prefix(r) - prefix(l - 1);\n\
    \    std::uint64_t depth = 0;\n    for (auto x = r; x; x /= 4) {\n      ++depth;\n\
    \    }\n    out.push_back(std::max(depth, (total + 1) / 2));\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BatchedQuarterReductionRounds.hpp
  requiredBy:
  - tests/sequence_transforms/range2_60.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BatchedQuarterReductionRounds.hpp
layout: document
title: "\u6574\u6570\u533A\u9593\u3092\u540C\u6642\u4E8C\u9805\u306E\u56DB\u5206\u306E\
  \u4E00\u5207\u308A\u6368\u3066\u3067\u30BC\u30ED\u306B\u3059\u308B"
---

整数区間 $[L,R]$ の各値を1個ずつ並べる。一手で異なる二位置を選び、それぞれを4で割って切り捨てる。すべてを0にする最少回数を各区間について求める。

## API

`eez::daily::batched_quarter_reduction_rounds(queries)`

戻り値は区間ごとの最少回数。区間を展開しない。 各端点は uint32_t で $1\le L<R$。既に0の位置も相手にできる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 最大右端を $U$ として $O(Q\log U)$ 時間、結果を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BatchedQuarterReductionRounds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(batched_quarter_reduction_rounds({ {2,4} })[0]==2);
}
~~~

## 成立する理由

値 v の必要手数は4進桁数なので、区間和は4の冪の境目で分ける。各位置の必要手数が決まれば、最多回数と総数の半分の切り上げが下界。残数の大きい二位置を優先するとこの下界で終了する。

**関連問題：** [LC3495](https://leetcode.com/problems/minimum-operations-to-make-array-elements-zero/)
