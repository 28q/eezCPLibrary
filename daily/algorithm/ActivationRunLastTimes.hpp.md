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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ActivationRunLastTimes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ActivationRunLastTimes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ActivationRunLastTimes.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ActivationRunLastTimes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ActivationRunLastTimes.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<int> activation_run_last_times(const\
    \ std::vector<int> &order) {\n  if (order.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(order.size());\n  std::vector<int> last(n + 1, -1), width(n + 2);\n  std::vector<bool>\
    \ used(n);\n  for (int t = 0; t < n; ++t) {\n    int j = order[t];\n    if (j\
    \ < 0 || j >= n || used[j]) {\n      throw std::invalid_argument(\"not an activation\
    \ permutation\");\n    }\n    used[j] = true;\n    int p = j + 1, l = width[p\
    \ - 1], r = width[p + 1];\n    if (l) {\n      last[l] = t;\n    }\n    if (r)\
    \ {\n      last[r] = t;\n    }\n    int len = l + r + 1;\n    width[p - l] = len;\n\
    \    width[p + r] = len;\n  }\n  if (n) {\n    last[n] = n;\n  }\n  return last;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ActivationRunLastTimes.hpp
  requiredBy:
  - tests/sequence_transforms/range2_46.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ActivationRunLastTimes.hpp
layout: document
title: "\u5404\u9023\u7D9A\u6210\u5206\u30B5\u30A4\u30BA\u304C\u6700\u5F8C\u306B\u5B58\
  \u5728\u3059\u308B\u6D3B\u6027\u5316\u6642\u523B\u3092\u6C42\u3081\u308B"
---

一直線の $N$ 点を、与えられた順列の順に一つずつ有効にする。長さ $s$ の極大有効区間が存在する最後の時刻を全長について求める。

## API

`eez::daily::activation_run_last_times(order)`

返り値 [s] は最後の時刻（1 始まり）、出現しなければ -1。添字 0 は未使用。 点は 0 始まり。入力が順列でなければ invalid_argument。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ActivationRunLastTimes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto t=activation_run_last_times({2,4,0,1,3}); assert(t[1]==4 && t[5]==5);
}
~~~

## 成立する理由

活性化で消えるのは左右に接する二成分だけで、その消滅直前が各長さの存在時刻である。各成分の両端に長さを書いて連結し、同じ長さが後にも存在したなら後の消滅で上書きする。最後の全体成分は時刻 $N$。

**関連問題：** [LC1562](https://leetcode.com/problems/find-latest-group-of-size-m/)
