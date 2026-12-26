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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroSumGapSeparators.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroSumGapSeparators.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ZeroSumGapSeparators.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroSumGapSeparators.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroSumGapSeparators.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <set>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ZeroSumSeparatorPlan {\n  std::int64_t\
    \ value = 1;\n  std::vector<int> before;\n};\ninline std::optional<ZeroSumSeparatorPlan>\
    \ zero_sum_gap_separators(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  ZeroSumSeparatorPlan out;\n  std::set<I> seen{0};\n  I p\
    \ = 0;\n  for (int i = 0; i < (int)a.size(); ++i) {\n    I x = a[i];\n    if (!x)\
    \ {\n      return std::nullopt;\n    }\n    out.value += x < 0 ? -x : x;\n   \
    \ p += x;\n    if (seen.count(p)) {\n      out.before.push_back(i);\n      seen.clear();\n\
    \      seen.insert(0);\n      p = x;\n    }\n    seen.insert(p);\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ZeroSumGapSeparators.hpp
  requiredBy:
  - tests/sequence_transforms/range2_24.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ZeroSumGapSeparators.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D\u5217\u306B\u6700\u5C11\u306E\u533A\u5207\u308A\u5024\
  \u3092\u633F\u5165\u3057\u96F6\u548C\u533A\u9593\u3092\u306A\u304F\u3059"
---

隣接する要素の間に整数を挿入できる。和が零となる非空区間が一つも残らないようにする最少の挿入位置と値を求める。

## API

`eez::daily::zero_sum_gap_separators(a)`

挿入する各元添字の直前と全てに共用できる値。元列に零があると nullopt。 入力は任意の int、挿入値は int64_t。空列も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ZeroSumGapSeparators.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=zero_sum_gap_separators({1,-1,1}); assert(p && p->before.size()==2);
}
~~~

## 成立する理由

区切られた各ブロックの内部に零和区間がなければよい。累積和が初めて重複した位置の直前で区切ると、必要な区切りを最も右に置ける。元列の絶対値総和より大きい正の値を挿せば、区切りをまたぐ区間の和は正になる。

**関連問題：** [CF1426D](https://codeforces.com/contest/1426/problem/D)
