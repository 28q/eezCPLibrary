---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_24.cpp
    title: tests/sequence_transforms/range2_24.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PartitionSumAndMaximum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PartitionSumAndMaximum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PartitionSumAndMaximum.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PartitionSumAndMaximum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PartitionSumAndMaximum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct PartitionAndResult {\n  std::uint64_t value = 0;\n  std::vector<int>\
    \ ends;\n};\ninline PartitionAndResult partition_sum_and_maximum(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using U\
    \ = std::uint64_t;\n  int n = (int)a.size();\n  if (k < 0 || k > n || (!k && n))\
    \ {\n    throw std::invalid_argument(\"invalid number of blocks\");\n  }\n  std::vector<U>\
    \ s(n + 1);\n  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0) {\n      throw\
    \ std::invalid_argument(\"negative entry\");\n    }\n    s[i + 1] = s[i] + a[i];\n\
    \  }\n  if (!n) {\n    return {};\n  }\n  std::vector<std::vector<int>> from(k\
    \ + 1, std::vector<int>(n + 1, -1));\n  auto can = [&](U mask) {\n    for (auto\
    \ &row : from) {\n      std::fill(row.begin(), row.end(), -1);\n    }\n    from[0][0]\
    \ = 0;\n    for (int j = 1; j <= k; ++j) {\n      for (int r = j; r <= n; ++r)\
    \ {\n        for (int l = j - 1; l < r; ++l) {\n          if (from[j - 1][l] >=\
    \ 0 && ((s[r] - s[l]) & mask) == mask) {\n            from[j][r] = l;\n      \
    \      break;\n          }\n        }\n      }\n    }\n    return from[k][n] >=\
    \ 0;\n  };\n  PartitionAndResult out;\n  for (int b = static_cast<int>(std::bit_width(s[n]))\
    \ - 1; b >= 0; --b) {\n    U t = out.value | (U(1) << b);\n    if (can(t)) {\n\
    \      out.value = t;\n    }\n  }\n  can(out.value);\n  int r = n;\n  for (int\
    \ j = k; j > 0; --j) {\n    out.ends.push_back(r);\n    r = from[j][r];\n  }\n\
    \  std::reverse(out.ends.begin(), out.ends.end());\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PartitionSumAndMaximum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_24.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PartitionSumAndMaximum.hpp
layout: document
title: "\u5404\u533A\u9593\u548C\u306E\u30D3\u30C3\u30C8AND\u304C\u6700\u5927\u306B\
  \u306A\u308B\u5207\u308C\u76EE\u3092\u5FA9\u5143\u3059\u308B"
---

非負整数列をちょうど $K$ 本の非空区間に分割する。各区間和のビット積を最大にし、その切れ目を求める。

## API

`eez::daily::partition_sum_and_maximum(a,k)`

最大のビットANDと各区間の右端（半開）。 空列は $K=0$ のみ（値は零とする）。$B$ は総和のビット長、零なら一。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(BKN^2)$ 時間、$O(KN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PartitionSumAndMaximum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=partition_sum_and_maximum({1,2,3,4},2); assert(p.value==4);
}
~~~

## 成立する理由

上位ビットから順に、候補マスクを全区間和が同時に含めるか試す。マスクが決まれば使える区間は固定され、切れ目ごとの段数 DP で判定できる。最後のマスクで親をたどる。

**関連問題：** [CF981D](https://codeforces.com/contest/981/problem/D)
