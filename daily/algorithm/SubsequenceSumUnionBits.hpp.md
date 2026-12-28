---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_59.cpp
    title: tests/sequence_transforms/range2_59.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubsequenceSumUnionBits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsequenceSumUnionBits.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubsequenceSumUnionBits.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsequenceSumUnionBits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubsequenceSumUnionBits.hpp.html\n\
    #pragma once\n#include <array>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::uint64_t subsequence_sum_union_bits(const std::vector<std::uint32_t>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::array<std::uint64_t,\
    \ 64> cnt{};\n  for (auto x : a) {\n    for (int b = 0; b < 32; ++b) {\n     \
    \ cnt[b] += (x >> b) & 1u;\n    }\n  }\n  std::uint64_t ans = 0;\n  for (int b\
    \ = 0; b < 63; ++b) {\n    if (cnt[b]) {\n      ans |= std::uint64_t(1) << b;\n\
    \    }\n    cnt[b + 1] += cnt[b] / 2;\n  }\n  if (cnt[63]) {\n    ans |= std::uint64_t(1)\
    \ << 63;\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubsequenceSumUnionBits.hpp
  requiredBy:
  - tests/sequence_transforms/range2_59.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubsequenceSumUnionBits.hpp
layout: document
title: "\u5168\u90E8\u5206\u5217\u548C\u306E\u3069\u308C\u304B\u3067\u7ACB\u3064\u30D3\
  \u30C3\u30C8\u306E\u96C6\u5408\u3092\u6C42\u3081\u308B"
---

非負32ビット列に対し、各位置を高々一度選んで得られる全ての和のビット OR を求める。

## API

`eez::daily::subsequence_sum_union_bits(a)`

空列は0。結果の型は uint64_t。 各要素は非負整数。選択順は問わない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 32ビット固定で $O(N)$ 時間、$O(1)$ 補助空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubsequenceSumUnionBits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subsequence_sum_union_bits({1,2,4})==7);
}
~~~

## 成立する理由

ビット b を含む項があれば単項で成立する。そうでなければ各項の下位 b ビット分の合計が2の b 乗以上のときだけ到達できる。初めてこの値を越えるまで足すと和の下位部分がちょうど1回だけ繰り上がる。桁ごとの桁上がり集計でこれを全ビットに判定する。

**関連問題：** [LC2505](https://leetcode.com/problems/bitwise-or-of-all-subsequence-sums/)
