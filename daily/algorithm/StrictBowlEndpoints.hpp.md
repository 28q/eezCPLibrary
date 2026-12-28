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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrictBowlEndpoints.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictBowlEndpoints.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StrictBowlEndpoints.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictBowlEndpoints.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictBowlEndpoints.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <utility>\nnamespace\
    \ eez::daily {\ninline std::vector<std::pair<int, int>> strict_bowl_endpoints(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<int>\
    \ st;\n  std::vector<std::pair<int, int>> out;\n  for (int r = 0; r < int(a.size());\
    \ ++r) {\n    bool equal = false;\n    while (!st.empty() && a[st.back()] <= a[r])\
    \ {\n      int l = st.back();\n      st.pop_back();\n      if (r - l > 1) {\n\
    \        out.emplace_back(l, r + 1);\n      }\n      if (a[l] == a[r]) {\n   \
    \     equal = true;\n        break;\n      }\n    }\n    if (!equal && !st.empty()\
    \ && r - st.back() > 1) {\n      out.emplace_back(st.back(), r + 1);\n    }\n\
    \    st.push_back(r);\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrictBowlEndpoints.hpp
  requiredBy:
  - tests/sequence_transforms/range2_61.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrictBowlEndpoints.hpp
layout: document
title: "\u4E21\u7AEF\u304C\u5168\u5185\u70B9\u3088\u308A\u9AD8\u3044\u533A\u9593\u3092\
  \u5217\u6319\u3059\u308B"
---

整数列から長さ3以上で両端の低い方が全内点の最大値を狭義に上回る区間を列挙する。

## API

`eez::daily::strict_bowl_endpoints(a)`

(左端,半開右端) を右端昇順に返す。同値の高さも許す。

**計算量：** $O(N)$ 時間・空間。出力も $O(N)$ 件。

## 使用例

~~~cpp
#include "daily/algorithm/StrictBowlEndpoints.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(strict_bowl_endpoints({2,5,3,1,4}).size()==2);
}
~~~

## 成立する理由

右から加わる一点から見える点は、減少スタックの低い頂点に続き、最初の同値または高い頂点まで。同値の点はそれ以前に対する遮蔽物なので必ずそこで打ち切る。

**関連問題：** [LC3676](https://leetcode.com/problems/count-bowl-subarrays/)
