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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedTwoRowIntervalSelections.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedTwoRowIntervalSelections.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BalancedTwoRowIntervalSelections.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedTwoRowIntervalSelections.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedTwoRowIntervalSelections.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> balanced_two_row_interval_selections(const\
    \ std::vector<int> &upper,\n                                                 \
    \            const std::vector<int> &lower) {\n  using I = std::int64_t;\n  constexpr\
    \ int mod = 1000000007;\n  if (upper.size() != lower.size()) {\n    throw std::invalid_argument(\"\
    row lengths differ\");\n  }\n  if (upper.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"row too long\");\n  }\n  std::map<I,\
    \ int> dp;\n  std::vector<int> out;\n  for (std::size_t i = 0; i < upper.size();\
    \ ++i) {\n    std::map<I, int> next;\n    auto add = [&](I k, int v) {\n     \
    \ int &z = next[k];\n      z += v;\n      if (z >= mod) {\n        z -= mod;\n\
    \      }\n    };\n    I x = upper[i], y = -I(lower[i]);\n    add(x, 1);\n    add(y,\
    \ 1);\n    for (auto [z, v] : dp) {\n      add(z + x, v);\n      add(z + y, v);\n\
    \    }\n    auto it = next.find(0);\n    out.push_back(it == next.end() ? 0 :\
    \ it->second);\n    dp.swap(next);\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalancedTwoRowIntervalSelections.hpp
  requiredBy:
  - tests/sequence_transforms/range2_46.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalancedTwoRowIntervalSelections.hpp
layout: document
title: "\u4E8C\u5217\u306E\u5404\u4F4D\u7F6E\u304B\u3089\u4E00\u65B9\u3092\u9078\u3093\
  \u3067\u9078\u629E\u5143\u3054\u3068\u306E\u548C\u304C\u7B49\u3057\u3044\u533A\u9593\
  \u6570"
---

長さの等しい整数列 $A,B$ に対して非空の連続区間を選び、各位置で上列または下列の一方を採用する。上列の採用値の和と下列の採用値の和が等しい選び方を、右端別に数える。

## API

`eez::daily::balanced_two_row_interval_selections(upper,lower)`

出力 [i] は右端 i を含む区間と列選択の組数を $10^9+7$ で割った値。 選んだ寄与が同じでも、どちらの列を選ぶかは区別する。数値幅が大きいと状態数が急増する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(ND\log(D+1))$ 時間、出力以外に $O(D)$ 空間。$D$ は一つの右端に対する異なる和差の最大数。

## 使用例

~~~cpp
#include "daily/algorithm/BalancedTwoRowIntervalSelections.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=balanced_two_row_interval_selections({1,1},{1,1}); assert(q==std::vector<int>({0,2}));
}
~~~

## 成立する理由

上を $+A_i$、下を $-B_i$ として和差を記録する。区間を新しく始める二択と、直前の右端までの区間に一択を追加する二通りを足す。各右端の和差 0 が必要な答え。

**関連問題：** [LC2143](https://leetcode.com/problems/choose-numbers-from-two-arrays-in-range/)
