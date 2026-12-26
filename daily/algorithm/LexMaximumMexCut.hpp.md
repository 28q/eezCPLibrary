---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_22.cpp
    title: tests/sequence_transforms/range2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LexMaximumMexCut.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexMaximumMexCut.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LexMaximumMexCut.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexMaximumMexCut.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LexMaximumMexCut.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct LexMexCut {\n  std::vector<int> values, ends;\n};\ninline LexMexCut lex_maximum_mex_cut(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size(), mex = 0;\n  std::vector<int> suffix(n), seen(n + 1, -1);\n  for\
    \ (int i = n - 1; i >= 0; --i) {\n    if (a[i] >= 0 && a[i] < n) {\n      seen[a[i]]\
    \ = n;\n    }\n    while (seen[mex] == n) {\n      ++mex;\n    }\n    suffix[i]\
    \ = mex;\n  }\n  std::fill(seen.begin(), seen.end(), -1);\n  LexMexCut out;\n\
    \  for (int l = 0; l < n;) {\n    int target = suffix[l], r = l, missing = target;\n\
    \    do {\n      int v = a[r++];\n      if (v >= 0 && v < target && seen[v] !=\
    \ l) {\n        seen[v] = l;\n        --missing;\n      }\n    } while (missing);\n\
    \    out.values.push_back(target);\n    out.ends.push_back(r);\n    l = r;\n \
    \ }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LexMaximumMexCut.hpp
  requiredBy:
  - tests/sequence_transforms/range2_22.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LexMaximumMexCut.hpp
layout: document
title: "\u63A5\u982D\u533A\u9593MEX\u3092\u4E26\u3079\u305F\u5217\u3092\u8F9E\u66F8\
  \u9806\u6700\u5927\u306B\u3059\u308B"
---

毎回、非空の接頭区間を一つ取り去り、その MEX を出力する。列が空になるまでの出力を辞書順で最大化し、切れ目を求める。

## API

`eez::daily::lex_maximum_mex_cut(a)`

各区間の MEX と、その区間の直後の添字。 MEX は非負整数のうち現れない最小値。入力中の負値も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/LexMaximumMexCut.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=lex_maximum_mex_cut({0,1,0,2,0}); assert((p.values==std::vector<int>{3,1}));
}
~~~

## 成立する理由

先頭の出力の最大値は残り全体の MEX。これを達成する最短接頭区間を取ると残りを最も長く保てる。さらに後ろで切った解の次の区間に余剰の先頭を足しても、その区間の MEX は減らない。

**関連問題：** [CF1628A](https://codeforces.com/contest/1628/problem/A)
