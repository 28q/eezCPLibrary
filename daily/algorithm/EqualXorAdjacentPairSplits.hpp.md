---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_46.cpp
    title: tests/sequence_transforms/range2_46.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorAdjacentPairSplits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualXorAdjacentPairSplits.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualXorAdjacentPairSplits.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualXorAdjacentPairSplits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorAdjacentPairSplits.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<std::uint64_t>\nequal_xor_adjacent_pair_splits(const\
    \ std::vector<std::uint32_t> &a) {\n  using U = std::uint64_t;\n  if (a.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    sequence too long\");\n  }\n  std::vector<U> out;\n  std::map<std::uint32_t, std::pair<U,\
    \ U>> pos;\n  pos[0] = {1, 0};\n  std::uint32_t x = 0;\n  for (std::size_t i =\
    \ 0; i < a.size(); ++i) {\n    x ^= a[i];\n    auto &[amount, sum] = pos[x];\n\
    \    out.push_back(U(i) * amount - sum);\n    ++amount;\n    sum += i + 1;\n \
    \ }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualXorAdjacentPairSplits.hpp
  requiredBy:
  - tests/sequence_transforms/range2_46.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualXorAdjacentPairSplits.hpp
layout: document
title: "\u9023\u7D9A\u4E8C\u533A\u9593\u306E XOR \u304C\u7B49\u3057\u3044\u5206\u3051\
  \u65B9\u3092\u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
---

非負整数列の連続区間を二つの非空区間に分け、それぞれの XOR が等しくなる左端・分割点の組数を、各右端について求める。

## API

`eez::daily::equal_xor_adjacent_pair_splits(a)`

出力 [i] は、右端に要素 i を含む分け方の数。 入力は uint32_t。各右端の件数は uint64_t。全件の和は入力規模によって 64 ビットを超え得る。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualXorAdjacentPairSplits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto t=equal_xor_adjacent_pair_splits({1,1,1}); assert(t[1]==1 && t[2]==1);
}
~~~

## 成立する理由

左右の XOR が一致する条件は区間全体の XOR が 0 と同値。このとき内部のどの境界でも分割できる。右端直後と同じ累積 XOR を持つ過去の境界の個数と添字和から、内部境界数を一括加算する。

**関連問題：** [LC1442](https://leetcode.com/problems/count-triplets-that-can-form-two-arrays-of-equal-xor/)
