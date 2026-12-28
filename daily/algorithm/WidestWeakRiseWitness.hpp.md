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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WidestWeakRiseWitness.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WidestWeakRiseWitness.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WidestWeakRiseWitness.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WidestWeakRiseWitness.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WidestWeakRiseWitness.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::optional<std::pair<int, int>> widest_weak_rise_witness(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  std::vector<int> st;\n  for (int i = 0; i < n; ++i) {\n  \
    \  if (st.empty() || a[i] < a[st.back()]) {\n      st.push_back(i);\n    }\n \
    \ }\n  std::optional<std::pair<int, int>> out;\n  for (int j = n - 1; j >= 0;\
    \ --j) {\n    while (!st.empty() && a[st.back()] <= a[j]) {\n      int i = st.back();\n\
    \      st.pop_back();\n      if (i < j && (!out || j - i > out->second - out->first))\
    \ {\n        out = std::pair{i, j};\n      }\n    }\n  }\n  return out;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WidestWeakRiseWitness.hpp
  requiredBy:
  - tests/sequence_transforms/range2_60.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WidestWeakRiseWitness.hpp
layout: document
title: "\u5024\u304C\u4E0B\u304C\u3089\u306A\u3044\u6700\u3082\u96E2\u308C\u305F\u4E8C\
  \u4F4D\u7F6E\u3092\u5FA9\u5143\u3059\u308B"
---

整数列に対し $i<j$ かつ $A_i\le A_j$ を満たす二位置のうち、添字差 $j-i$ が最大の組を求める。

## API

`eez::daily::widest_weak_rise_witness(a)`

解があれば (i,j)、なければ nullopt。 負値と同値を許す。最大幅0の自己対は返さない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WidestWeakRiseWitness.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=widest_weak_rise_witness({6,0,8,2,1,5}); assert(p && p->second-p->first==4);
}
~~~

## 成立する理由

左候補は過去の最小値を狭義に更新する位置だけで十分。右から見ると成立した左候補に対して今の右端が最遠なので、候補を一度ずつ取り除ける。

**関連問題：** [LC962](https://leetcode.com/problems/maximum-width-ramp/)
