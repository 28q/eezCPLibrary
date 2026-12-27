---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_48.cpp
    title: tests/sequence_transforms/range2_48.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairSumOddPartTotals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairSumOddPartTotals.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PairSumOddPartTotals.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairSumOddPartTotals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairSumOddPartTotals.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <map>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ pair_sum_odd_part_totals(const std::vector<std::uint32_t> &a) {\n  using U =\
    \ std::uint64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::uint32_t\
    \ mx = 0;\n  for (auto x : a) {\n    if (x == 0) {\n      throw std::invalid_argument(\"\
    positive input required\");\n    }\n    mx = std::max(mx, x);\n  }\n  U ans =\
    \ 0;\n  for (unsigned b = 0; b < unsigned(std::bit_width(U(mx) * 2)); ++b) {\n\
    \    U bit = U(1) << b, mask = bit * 2 - 1;\n    std::map<U, std::pair<U, U>>\
    \ seen;\n    for (U x : a) {\n      auto &[n, s] = seen[x & mask];\n      ++n;\n\
    \      s += x >> b;\n      auto it = seen.find((bit - (x & mask)) & mask);\n \
    \     if (it == seen.end()) {\n        continue;\n      }\n      auto [qty, weight]\
    \ = it->second;\n      U z = weight + qty * ((x >> b) + ((x & (bit - 1)) != 0));\n\
    \      if (z > std::numeric_limits<U>::max() - ans) {\n        throw std::overflow_error(\"\
    odd-part total too large\");\n      }\n      ans += z;\n    }\n  }\n  return ans;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairSumOddPartTotals.hpp
  requiredBy:
  - tests/sequence_transforms/range2_48.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairSumOddPartTotals.hpp
layout: document
title: "\u5168\u6DFB\u5B57\u5BFE\u306E\u548C\u304B\u30892\u306E\u56E0\u5B50\u3092\u9664\
  \u3044\u305F\u5947\u6570\u90E8\u5206\u3092\u5408\u8A08\u3059\u308B"
---

正の 32 ビット整数列に対し、すべての $i\le j$ で $a_i+a_j$ を奇数になるまで 2 で割った値を求め、合計する。

## API

`eez::daily::pair_sum_odd_part_totals(a)`

対角の i=j を一度ずつ含む uint64_t の厳密な総和。 0 は不可。最終和が 64 ビットに収まらなければ overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(BN\log N)$ 時間、$O(N)$ 空間。$B$ は最大ペア和のビット数。

## 使用例

~~~cpp
#include "daily/algorithm/PairSumOddPartTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(pair_sum_odd_part_totals({4,8})==5);
}
~~~

## 成立する理由

和が $2^b$ でちょうど割り切れることは、$2^{b+1}$ を法とした和の剰余が $2^b$ となることと同値。相手の剰余クラスに属する個数・商の和を使い、個々のペアを作らずに商と繰り上がりを集計する。

**関連問題：** [ABC384F](https://atcoder.jp/contests/abc384/tasks/abc384_f)
