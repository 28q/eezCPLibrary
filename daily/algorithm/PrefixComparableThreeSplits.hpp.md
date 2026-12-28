---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_57.cpp
    title: tests/sequence_transforms/range2_57.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixComparableThreeSplits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixComparableThreeSplits.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PrefixComparableThreeSplits.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixComparableThreeSplits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixComparableThreeSplits.hpp.html\n\
    #pragma once\n#include \"../string/ZAlgorithm.hpp\"\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::uint64_t prefix_comparable_three_splits(const\
    \ std::vector<int> &a) {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  auto first = z_algorithm(a);\n  std::span<const int> all(a);\n\
    \  std::uint64_t out = 0;\n  for (int i = 1; i + 1 < n; ++i) {\n    auto second\
    \ = z_algorithm(all.subspan(std::size_t(i)));\n    for (int j = i + 1; j < n;\
    \ ++j) {\n      int w = j - i;\n      out += ((w >= i && first[i] >= std::size_t(i))\
    \ || second[w] >= std::size_t(w));\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: daily/algorithm/PrefixComparableThreeSplits.hpp
  requiredBy:
  - tests/sequence_transforms/range2_57.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixComparableThreeSplits.hpp
layout: document
title: "\u96A3\u308A\u5408\u3046\u4E8C\u533A\u9593\u304C\u63A5\u982D\u8F9E\u95A2\u4FC2\
  \u306B\u306A\u308B\u4E09\u5206\u5272\u3092\u6570\u3048\u308B"
---

整数列を非空の3区間 A,B,C に区切る。A が B の接頭辞、または B が C の接頭辞である分割の個数を求める。

## API

`eez::daily::prefix_comparable_three_splits(a)`

両方を満たしても1回だけ数える。各分割は切れ目の位置で区別。 負の整数も扱い、ハッシュ衝突はない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixComparableThreeSplits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(prefix_comparable_three_splits({1,1,2,1})==2);
}
~~~

## 成立する理由

最初の切れ目 i を固定する。列全体と i からの接尾列それぞれの Z 配列を使えば、残りの切れ目ごとに接頭辞2条件を定数時間で検査できる。

**関連問題：** [LC3388](https://leetcode.com/problems/count-beautiful-splits-in-an-array/)
