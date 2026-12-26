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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OnePointRisingRunRepair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OnePointRisingRunRepair.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OnePointRisingRunRepair.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OnePointRisingRunRepair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OnePointRisingRunRepair.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct RisingRunRepair {\n  int l = 0, r = 0, index = -1;\n  std::int64_t value\
    \ = 0;\n};\ninline RisingRunRepair one_point_rising_run_repair(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  std::vector<int> left(n, 1), right(n, 1);\n  for (int i =\
    \ 1; i < n; ++i) {\n    if (a[i - 1] < a[i]) {\n      left[i] = 1 + left[i - 1];\n\
    \    }\n  }\n  for (int i = n - 2; i >= 0; --i) {\n    if (a[i] < a[i + 1]) {\n\
    \      right[i] = 1 + right[i + 1];\n    }\n  }\n  RisingRunRepair o;\n  auto\
    \ offer = [&](int l, int r, int j, std::int64_t v) {\n    if (r - l > o.r - o.l)\
    \ {\n      o = {l, r, j, v};\n    }\n  };\n  for (int i = 0; i < n; ++i) {\n \
    \   offer(i + 1 - left[i], i + 1, -1, 0);\n    if (i) {\n      offer(i - left[i\
    \ - 1], i + 1, i, static_cast<std::int64_t>(a[i - 1]) + 1);\n    }\n    if (i\
    \ + 1 < n) {\n      offer(i, i + 1 + right[i + 1], i, static_cast<std::int64_t>(a[i\
    \ + 1]) - 1);\n    }\n    if (i && i + 1 < n && static_cast<std::int64_t>(a[i\
    \ - 1]) + 1 < a[i + 1]) {\n      offer(i - left[i - 1], i + 1 + right[i + 1],\
    \ i, static_cast<std::int64_t>(a[i - 1]) + 1);\n    }\n  }\n  return o;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OnePointRisingRunRepair.hpp
  requiredBy:
  - tests/sequence_transforms/range2_24.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OnePointRisingRunRepair.hpp
layout: document
title: "\u4E00\u70B9\u3092\u4EFB\u610F\u6574\u6570\u306B\u76F4\u3057\u3066\u6700\u9577\
  \u306E\u72ED\u7FA9\u5897\u52A0\u533A\u9593\u3092\u4F5C\u308B"
---

整数列の高々一点を任意の整数に変更できる。変更後に狭義単調増加となる最長の連続区間と、達成する変更を求める。

## API

`eez::daily::one_point_rising_run_repair(a)`

区間 [l,r)、変更添字と変更値。変更不要なら添字は −1。 元の値は int だが、変更値は int64_t を許す。区間外は変更しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OnePointRisingRunRepair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=one_point_rising_run_repair({1,2,9,5,6}); assert(p.r-p.l==5 && p.index==2);
}
~~~

## 成立する理由

変更点の両側には元から狭義増加の連が必要。左右の隣接値の間に整数が一個でも入れば両側をつなげる。つなげない場合は片側だけを一個延ばす二候補を調べる。

**関連問題：** [CF446A](https://codeforces.com/contest/446/problem/A)
