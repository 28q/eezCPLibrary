---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_23.cpp
    title: tests/sequence_transforms/range2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MirroredCommonSumRepairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MirroredCommonSumRepairs.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MirroredCommonSumRepairs.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MirroredCommonSumRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MirroredCommonSumRepairs.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct MirroredSumRepair {\n  std::int64_t target = 2;\n  int\
    \ edits = 0;\n  std::vector<int> result;\n};\ninline MirroredSumRepair mirrored_common_sum_repairs(const\
    \ std::vector<int> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  if (k < 1 || a.size() % 2) {\n    throw std::invalid_argument(\"\
    bound or odd length\");\n  }\n  int n = (int)a.size();\n  std::map<I, int> changes;\n\
    \  changes[2] = 0;\n  for (int i = 0; i < n / 2; ++i) {\n    I x = a[i], y = a[n\
    \ - 1 - i];\n    if (x < 1 || x > k || y < 1 || y > k) {\n      throw std::invalid_argument(\"\
    entry out of range\");\n    }\n    --changes[std::min(x, y) + 1];\n    ++changes[std::max(x,\
    \ y) + k + 1];\n    --changes[x + y];\n    ++changes[x + y + 1];\n  }\n  MirroredSumRepair\
    \ out;\n  out.result = a;\n  out.edits = n + 1;\n  int cnt = n;\n  for (auto [p,\
    \ delta] : changes) {\n    cnt += delta;\n    if (p <= 2 * static_cast<I>(k) &&\
    \ cnt < out.edits) {\n      out.edits = cnt;\n      out.target = p;\n    }\n \
    \ }\n  for (int i = 0; i < n / 2; ++i) {\n    int &x = out.result[i];\n    int\
    \ &y = out.result[n - 1 - i];\n    I z = out.target;\n    if (static_cast<I>(x)\
    \ + y == z) {\n      continue;\n    }\n    if (1 <= z - x && z - x <= k) {\n \
    \     y = static_cast<int>(z - x);\n    } else if (1 <= z - y && z - y <= k) {\n\
    \      x = static_cast<int>(z - y);\n    } else {\n      x = static_cast<int>(std::max<I>(1,\
    \ z - k));\n      y = static_cast<int>(z - x);\n    }\n  }\n  return out;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MirroredCommonSumRepairs.hpp
  requiredBy:
  - tests/sequence_transforms/range2_23.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MirroredCommonSumRepairs.hpp
layout: document
title: "\u93E1\u4F4D\u7F6E\u306E\u5168\u30DA\u30A2\u3092\u5171\u901A\u548C\u306B\u63C3\
  \u3048\u308B\u6700\u5C11\u66F8\u63DB\u3048\u3092\u5FA9\u5143\u3059\u308B"
---

偶数長列の各値は $1\ldots K$。値を同範囲の別の整数へ書き換えて、全ての鏡位置ペアの和を一致させる最少手数を求める。

## API

`eez::daily::mirrored_common_sum_repairs(a,k)`

共通の和、最少変更数、完成列。 $K$ は正の int。値域全体を列挙しない。空入力なら共通和を二とする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MirroredCommonSumRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=mirrored_common_sum_repairs({1,2,4,3},4); assert(p.edits==1);
}
~~~

## 成立する理由

一組の目標和について二変更が常に可能。一変更で届く整数帯では費用が一減り、元の和ならさらに一減る。帯両端と一点の差分を重ね合わせ、費用最小の位置を選んで各ペアを作り直す。

**関連問題：** [CF1343D](https://codeforces.com/contest/1343/problem/D)
