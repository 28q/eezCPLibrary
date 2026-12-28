---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_61.cpp
    title: tests/sequence_transforms/range2_61.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedParityXorWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedParityXorWindow.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BalancedParityXorWindow.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedParityXorWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedParityXorWindow.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <map>\n#include\
    \ <utility>\n#include <optional>\nnamespace eez::daily {\ninline std::optional<std::pair<int,\
    \ int>>\nbalanced_parity_xor_window(const std::vector<std::uint32_t> &a, std::uint32_t\
    \ target_xor = 0,\n                           int even_minus_odd = 0) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  std::map<std::pair<std::uint32_t,\
    \ std::int64_t>, int> first;\n  first[{0, 0}] = 0;\n  std::int64_t bal = 0;\n\
    \  std::uint32_t xr = 0;\n  std::optional<std::pair<int, int>> best;\n  for (int\
    \ r = 1; r <= int(a.size()); ++r) {\n    xr ^= a[r - 1];\n    bal += a[r - 1]\
    \ % 2 ? -1 : 1;\n    auto it = first.find({xr ^ target_xor, bal - even_minus_odd});\n\
    \    if (it != first.end() && (!best || r - it->second > best->second - best->first))\
    \ {\n      best = {it->second, r};\n    }\n    first.try_emplace({xr, bal}, r);\n\
    \  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalancedParityXorWindow.hpp
  requiredBy:
  - tests/sequence_transforms/range2_61.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalancedParityXorWindow.hpp
layout: document
title: "\u5076\u5947\u500B\u6570\u5DEE\u3068 XOR \u304C\u3068\u3082\u306B\u6307\u5B9A\
  \u5024\u306B\u7B49\u3057\u3044\u6700\u9577\u533A\u9593\u3092\u6C42\u3081\u308B"
---

非負32ビット列から、偶数個数と奇数個数の差が指定値、区間 XOR も指定値となる最長非空区間を求める。

## API

`eez::daily::balanced_parity_xor_window(a,target_xor=0,even_minus_odd=0)`

半開区間、該当なしは nullopt。両目標を省略すれば偶奇同数・XOR 0。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BalancedParityXorWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=balanced_parity_xor_window({3,1,3,2,0}); assert(p && p->second-p->first==4);
}
~~~

## 成立する理由

累積 XOR と偶奇差の組ごとに最初の位置を保存する。右端の状態から目標を引き戻すと、候補の最も早い左端が決まる。

**関連問題：** [LC3755](https://leetcode.com/problems/find-maximum-balanced-xor-subarray-length/)
