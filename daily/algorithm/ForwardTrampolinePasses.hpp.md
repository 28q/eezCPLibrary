---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_08.cpp
    title: tests/sequence_transforms/range2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardTrampolinePasses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardTrampolinePasses.hpp
  bundledCode: "#line 2 \"daily/algorithm/ForwardTrampolinePasses.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardTrampolinePasses.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardTrampolinePasses.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct TrampolinePassPlan\
    \ {\n  std::int64_t passes;\n  std::vector<std::int64_t> start;\n};\ninline TrampolinePassPlan\
    \ forward_trampoline_passes(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  std::vector<std::int64_t> diff(n + 2), starts(n);\n\
    \  std::int64_t visits = 0, sum = 0;\n  for (int i = 0; i < n; ++i) {\n    if\
    \ (a[i] < 1) {\n      throw std::invalid_argument(\"nonpositive spring\");\n \
    \   }\n    visits += diff[i];\n    auto need = std::int64_t(a[i]) - 1;\n    starts[i]\
    \ = std::max<std::int64_t>(0, need - visits);\n    sum += starts[i];\n    auto\
    \ extra = std::max<std::int64_t>(0, visits - need);\n    diff[i + 1] += extra;\n\
    \    diff[i + 2] -= extra;\n    if (a[i] >= 2 && i + 2 < n) {\n      ++diff[i\
    \ + 2];\n      auto stop = std::min<std::int64_t>(n, std::int64_t(i) + a[i] +\
    \ 1);\n      --diff[stop];\n    }\n  }\n  return {sum, starts};\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardTrampolinePasses.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardTrampolinePasses.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct TrampolinePassPlan\
    \ {\n  std::int64_t passes;\n  std::vector<std::int64_t> start;\n};\ninline TrampolinePassPlan\
    \ forward_trampoline_passes(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  std::vector<std::int64_t> diff(n + 2), starts(n);\n\
    \  std::int64_t visits = 0, sum = 0;\n  for (int i = 0; i < n; ++i) {\n    if\
    \ (a[i] < 1) {\n      throw std::invalid_argument(\"nonpositive spring\");\n \
    \   }\n    visits += diff[i];\n    auto need = std::int64_t(a[i]) - 1;\n    starts[i]\
    \ = std::max<std::int64_t>(0, need - visits);\n    sum += starts[i];\n    auto\
    \ extra = std::max<std::int64_t>(0, visits - need);\n    diff[i + 1] += extra;\n\
    \    diff[i + 2] -= extra;\n    if (a[i] >= 2 && i + 2 < n) {\n      ++diff[i\
    \ + 2];\n      auto stop = std::min<std::int64_t>(n, std::int64_t(i) + a[i] +\
    \ 1);\n      --diff[stop];\n    }\n  }\n  return {sum, starts};\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ForwardTrampolinePasses.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForwardTrampolinePasses.hpp
layout: document
title: "\u73FE\u5728\u5024\u3092\u6B69\u5E45\u3068\u3057\u3066\u53F3\u79FB\u52D5\u3057\
  \u5358\u4F4D\u6E1B\u7B97\u3059\u308B\u6700\u5C0F\u8D70\u67FB\u56DE\u6570"
---

正の整数列の任意の位置から走査を開始する。現在値 $s$ だけ右へ跳び、踏んだ点の値は $\max(1,s-1)$ にする。列外で一走査を終える。全点を 1 にする最少走査数を求める。

## API

`eez::daily::forward_trampoline_passes(a)`

最少走査数と各位置から追加で開始する回数。 各点の値は正。0 以下は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/ForwardTrampolinePasses.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=forward_trampoline_passes({3,1,2}); assert(p.passes==2);
}
~~~

## 成立する理由

位置 $i$ には最低 $a_i-1$ 回の訪問が必要。不足分をここから開始し、過剰分は幅 1 で次へ送る。最初の $a_i-1$ 回の着地点は $i+2$ から $i+a_i$ へ一回ずつなので差分配列に記録できる。余分な開始をより左に置いても、処理済みの幅 1 の点を通ってここへ来るだけで必要回数を節約できない。

**関連問題：** [CF1491C](https://codeforces.com/problemset/problem/1491/C)
