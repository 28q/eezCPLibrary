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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWindowMexWidths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumWindowMexWidths.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MinimumWindowMexWidths.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumWindowMexWidths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWindowMexWidths.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct WidthMexWitness {\n  int mex, left;\n};\ninline std::vector<WidthMexWitness>\
    \ minimum_window_mex_widths(const std::vector<int> &a) {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  std::vector<int> last(n + 1, -1), gap(n + 1), start(n + 1);\n\
    \  auto update = [&](int v, int r) {\n    int width = r - last[v] - 1;\n    if\
    \ (width > gap[v]) {\n      gap[v] = width;\n      start[v] = last[v] + 1;\n \
    \   }\n    last[v] = r;\n  };\n  for (int i = 0; i < n; ++i) {\n    if (a[i] >=\
    \ 0 && a[i] <= n) {\n      update(a[i], i);\n    }\n  }\n  std::vector<WidthMexWitness>\
    \ res(n);\n  int filled = 0;\n  for (int v = 0; v <= n && filled < n; ++v) {\n\
    \    update(v, n);\n    while (filled < gap[v]) {\n      res[filled++] = {v, start[v]};\n\
    \    }\n  }\n  return res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumWindowMexWidths.hpp
  requiredBy:
  - tests/sequence_transforms/range2_58.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumWindowMexWidths.hpp
layout: document
title: "\u533A\u9593\u9577\u3054\u3068\u306E\u6700\u5C0FMEX\u3068\u5B9F\u73FE\u3059\
  \u308B\u5DE6\u7AEF\u3092\u3059\u3079\u3066\u6C42\u3081\u308B"
---

整数列と区間長 $1,\ldots,N$ に対し、その長さの連続区間の MEX として可能な最小値と一つの左端を求める。

## API

`eez::daily::minimum_window_mex_widths(a)`

出力 [w−1] が mex と left。MEX は不在の最小非負整数。 範囲外や負の値も可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumWindowMexWidths.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=minimum_window_mex_widths({0,2,0}); assert(v[0].mex==0 && v[2].mex==1);
}
~~~

## 成立する理由

各値が出ない最長連続区間を計算する。値を0から試し、その値が現れずに入る幅のうち未回答のものを埋める。小さい値なら既にその幅が埋まっているため、今の不在値がそのまま最小MEX。

**関連問題：** [ABC194E](https://atcoder.jp/contests/abc194/tasks/abc194_e)
