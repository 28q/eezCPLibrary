---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_52.cpp
    title: tests/sequence_transforms/range2_52.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CarryFreeWindowStarts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CarryFreeWindowStarts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CarryFreeWindowStarts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CarryFreeWindowStarts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CarryFreeWindowStarts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <bit>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<int> carry_free_window_starts(const\
    \ std::vector<std::uint32_t> &a) {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::array<int,\
    \ 32> last;\n  last.fill(-1);\n  int left = 0;\n  std::vector<int> start;\n  for\
    \ (int i = 0; i < int(a.size()); ++i) {\n    auto x = a[i];\n    while (x) {\n\
    \      int b = int(std::countr_zero(x));\n      left = std::max(left, last[b]\
    \ + 1);\n      last[b] = i;\n      x &= x - 1;\n    }\n    start.push_back(left);\n\
    \  }\n  return start;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CarryFreeWindowStarts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_52.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CarryFreeWindowStarts.hpp
layout: document
title: "\u30D3\u30C3\u30C8\u885D\u7A81\u306E\u306A\u3044\u9023\u7D9A\u533A\u9593\u306E\
  \u6700\u5DE6\u7AEF\u3092\u6C42\u3081\u308B"
---

非負整数列に対して、区間内のどの二要素にも共通の立ちビットがないような最左端を右端ごとに求める。

## API

`eez::daily::carry_free_window_starts(a)`

出力 [r] を l とすると、全合法開始位置は l から r。区間長の最大と全合法区間数を同時に取り出せる。 各要素は符号なし32ビット。0 は何回現れてもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+\sum_i\operatorname{popcount}(a_i))$ 時間、出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CarryFreeWindowStarts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=carry_free_window_starts({1,2,1,4}); assert((v==std::vector<int>{0,0,1,1}));
}
~~~

## 成立する理由

各ビットが直前に現れた位置を記録する。右端の値と以前の要素がビットを共有するなら、その直近位置より後を開始位置にする必要があり、それ以外の衝突は直前の最左端が排除している。

**関連問題：** [ABC098D](https://atcoder.jp/contests/abc098/tasks/arc098_b)
