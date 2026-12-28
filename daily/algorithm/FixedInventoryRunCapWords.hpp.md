---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_58.cpp
    title: tests/sequence_transforms/range2_58.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedInventoryRunCapWords.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedInventoryRunCapWords.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FixedInventoryRunCapWords.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedInventoryRunCapWords.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedInventoryRunCapWords.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int fixed_inventory_run_cap_words(int zeros, int ones, int cap_zero, int\
    \ cap_one,\n                                         int mod = 1000000007) {\n\
    \  if (zeros < 0 || ones < 0 || cap_zero < 0 || cap_one < 0 || mod < 1) {\n  \
    \  throw std::invalid_argument(\"invalid count, limit or modulus\");\n  }\n  if\
    \ (zeros >= std::numeric_limits<int>::max() / 2 || ones >= std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"inventory too large\");\n  }\n  if (!zeros\
    \ && !ones) {\n    return 1 % mod;\n  }\n  using V = std::vector<int>;\n  std::vector<V>\
    \ a(zeros + 1, V(ones + 1)), b = a;\n  for (int i = 1; i <= std::min(zeros, cap_zero);\
    \ ++i) {\n    a[i][0] = 1 % mod;\n  }\n  for (int j = 1; j <= std::min(ones, cap_one);\
    \ ++j) {\n    b[0][j] = 1 % mod;\n  }\n  for (int i = 1; i <= zeros; ++i) {\n\
    \    for (int j = 1; j <= ones; ++j) {\n      if (cap_zero) {\n        std::int64_t\
    \ v = std::int64_t(a[i - 1][j]) + b[i - 1][j];\n        if (i > cap_zero) {\n\
    \          v -= b[i - cap_zero - 1][j];\n        }\n        a[i][j] = int((v +\
    \ mod) % mod);\n      }\n      if (cap_one) {\n        std::int64_t v = std::int64_t(a[i][j\
    \ - 1]) + b[i][j - 1];\n        if (j > cap_one) {\n          v -= a[i][j - cap_one\
    \ - 1];\n        }\n        b[i][j] = int((v + mod) % mod);\n      }\n    }\n\
    \  }\n  return int((std::int64_t(a[zeros][ones]) + b[zeros][ones]) % mod);\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedInventoryRunCapWords.hpp
  requiredBy:
  - tests/sequence_transforms/range2_58.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedInventoryRunCapWords.hpp
layout: document
title: "\u4E8C\u5024\u306E\u500B\u6570\u3068\u5404\u5024\u306E\u9023\u9577\u4E0A\u9650\
  \u3092\u56FA\u5B9A\u3057\u3066\u5217\u3092\u6570\u3048\u308B"
---

0と1の総数と、それぞれが連続してよい最大長を与える。両方の連長制約を満たす並べ方を数える。

## API

`eez::daily::fixed_inventory_run_cap_words(zeros,ones,cap_zero,cap_one,mod=1000000007)`

指定法での個数。両方0個なら空列の1通り。 各個数・各上限は非負。法は正で合成数でもよい。

**計算量：** $O((Z+1)(O+1))$ 時間・空間（0の数 $Z$、1の数 $O$）。

## 使用例

~~~cpp
#include "daily/algorithm/FixedInventoryRunCapWords.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(fixed_inventory_run_cap_words(3,3,2,2)==14);
}
~~~

## 成立する理由

末尾0と末尾1の数を別に持つ。末尾0を1個増やすとき、全候補から新しい0連が上限を超える場合を引く。この違反は、それだけの0連を外した末尾1の状態に一致する。

**関連問題：** [LC3130](https://leetcode.com/problems/find-all-possible-stable-binary-arrays-ii/)
