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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelPowerRoundIncrements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelPowerRoundIncrements.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ParallelPowerRoundIncrements.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelPowerRoundIncrements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelPowerRoundIncrements.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ParallelPowerRounds {\n  int rounds = 0;\n  std::vector<std::uint64_t>\
    \ mask;\n};\ninline ParallelPowerRounds parallel_power_round_increments(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  ParallelPowerRounds\
    \ p;\n  int hi = std::numeric_limits<int>::min();\n  for (int x : a) {\n    hi\
    \ = std::max(hi, x);\n    auto d = static_cast<std::uint64_t>(static_cast<std::int64_t>(hi)\
    \ - x);\n    p.mask.push_back(d);\n    p.rounds = std::max(p.rounds, static_cast<int>(std::bit_width(d)));\n\
    \  }\n  return p;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParallelPowerRoundIncrements.hpp
  requiredBy:
  - tests/sequence_transforms/range2_23.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelPowerRoundIncrements.hpp
layout: document
title: "\u4E8C\u51AA\u305A\u3064\u5897\u52A0\u5E45\u304C\u5909\u308F\u308B\u4E00\u6589\
  \u52A0\u7B97\u3067\u5217\u3092\u975E\u6E1B\u5C11\u306B\u3059\u308B"
---

第 $t$ 回に好きな個数の相異なる位置を選び、それぞれに $2^{t-1}$ を加える。最少回数で列を非減少にし、各回どの位置を選ぶか復元できる形で返す。

## API

`eez::daily::parallel_power_round_increments(a)`

最少回数と点別のビットマスク。第 $t$ 回の選択は下から $t$ ビット目。 入力の値は任意の int。マスクは uint64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ParallelPowerRoundIncrements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=parallel_power_round_increments({4,1,0}); assert(p.rounds==3 && p.mask[1]==3);
}
~~~

## 成立する理由

$T$ 回を経ると各点に加えられるのは独立に $0\ldots2^T-1$。各点より前の最大値まで埋める差が必要で、それ以上にする必要はない。最大の不足量のビット長が必要十分な回数。

**関連問題：** [CF1338A](https://codeforces.com/contest/1338/problem/A)
