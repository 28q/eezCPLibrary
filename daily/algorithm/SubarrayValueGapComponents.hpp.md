---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_33.cpp
    title: tests/sequence_transforms/range2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayValueGapComponents.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayValueGapComponents.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubarrayValueGapComponents.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayValueGapComponents.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayValueGapComponents.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::int64_t subarray_value_gap_components(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  std::map<I, int> last;\n  auto pos = [&](I x) {\n    auto\
    \ it = last.find(x);\n    return it == last.end() ? -1 : it->second;\n  };\n \
    \ I comps = 0, ans = 0;\n  for (int r = 0; r < (int)a.size(); ++r) {\n    I x\
    \ = a[r];\n    int p = pos(x);\n    comps += r - p;\n    comps -= std::max(0,\
    \ pos(x - 1) - p);\n    comps -= std::max(0, pos(x + 1) - p);\n    I add = comps\
    \ - (r + 1);\n    if (ans > std::numeric_limits<I>::max() - add) {\n      throw\
    \ std::overflow_error(\"imbalance sum\");\n    }\n    ans += add;\n    last[x]\
    \ = r;\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubarrayValueGapComponents.hpp
  requiredBy:
  - tests/sequence_transforms/range2_33.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarrayValueGapComponents.hpp
layout: document
title: "\u533A\u9593\u5185\u306E\u76F8\u7570\u306A\u308B\u5024\u306E\u9023\u7D9A\u6574\
  \u6570\u533A\u9593\u6570\u304B\u30891\u5F15\u3044\u305F\u5024\u306E\u7DCF\u548C"
---

各非空連続区間の異なる値だけを整列し、隣り合う値の差が 1 より大きい箇所の数を得点とする。全区間についてこの得点を合計する。

## API

`eez::daily::subarray_value_gap_components(a)`

64 ビットの得点和。結果が表現不能なら overflow_error。 任意の int ラベル。値域に比例する配列や、区間ごとのソートは不要。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayValueGapComponents.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subarray_value_gap_components({2,3,1,4})==3);
}
~~~

## 成立する理由

得点は値の連続成分の数から 1 を引いたもの。右端に新しく現れる値 $x$ を足すと成分がまず一つ増え、$x-1$ または $x+1$ があれば各々一つ減る。三つの値の最終出現位置で影響を受ける左端数を一括で数える。

**関連問題：** [LC2763](https://leetcode.com/problems/sum-of-imbalance-numbers-of-all-subarrays/)
