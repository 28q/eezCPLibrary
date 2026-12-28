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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ValueWindowPresenceCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueWindowPresenceCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ValueWindowPresenceCounts.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueWindowPresenceCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ValueWindowPresenceCounts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::map<int, int> value_window_presence_counts(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  if (k < 1 || k > n) {\n    throw std::invalid_argument(\"\
    invalid window\");\n  }\n  std::map<int, int> past, out;\n  for (int i = 0; i\
    \ < n; ++i) {\n    int l = std::max(0, i - k + 1), r = std::min(n - k, i) + 1;\n\
    \    auto &p = past[a[i]];\n    out[a[i]] += std::max(0, r - std::max(l, p));\n\
    \    p = r;\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ValueWindowPresenceCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_60.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ValueWindowPresenceCounts.hpp
layout: document
title: "\u5404\u5024\u304C\u4F55\u500B\u306E\u56FA\u5B9A\u5E45\u7A93\u306B\u73FE\u308C\
  \u308B\u304B\u3092\u6C42\u3081\u308B"
---

整数列と窓幅 $K$ に対し、各値を一度以上含む長さ $K$ の連続区間の個数を求める。

## API

`eez::daily::value_window_presence_counts(a,k)`

値を昇順キーとする map を返す。同じ窓の同じ値は1回だけ数える。 $1\le K\le N$。値は任意の int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(D)$ 空間（$D$ は相異なる値数）。

## 使用例

~~~cpp
#include "daily/algorithm/ValueWindowPresenceCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(value_window_presence_counts({3,9,2,1,7},3).at(7)==1);
}
~~~

## 成立する理由

位置 i を含む窓の左端は一つの区間をなす。同じ値の出現を順に見ると左右端が非減少なので、その値で最後に数えた右端より後ろの左端だけ加える。

**関連問題：** [LC3471](https://leetcode.com/problems/find-the-largest-almost-missing-integer/)
