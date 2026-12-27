---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_37.cpp
    title: tests/sequence_transforms/range2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicModularRiseIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicModularRiseIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PeriodicModularRiseIndex.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicModularRiseIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicModularRiseIndex.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass PeriodicModularRiseIndex\
    \ {\n  int m;\n  std::vector<std::int64_t> sum;\n  std::vector<int> nonzero;\n\
    \  int residue(int x) const {\n    std::int64_t r = std::int64_t(x) % m;\n   \
    \ return int(r < 0 ? r + m : r);\n  }\n\npublic:\n  PeriodicModularRiseIndex(const\
    \ std::vector<int> &d, int mod) : m(mod) {\n    if (d.empty() || m <= 0) {\n \
    \     throw std::invalid_argument(\"empty period or nonpositive modulus\");\n\
    \    }\n    if (d.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n\
    \      throw std::length_error(\"period too long\");\n    }\n    sum.push_back(0);\n\
    \    nonzero.push_back(0);\n    for (int v : d) {\n      int x = residue(v);\n\
    \      sum.push_back(sum.back() + x);\n      nonzero.push_back(nonzero.back()\
    \ + (x != 0));\n    }\n  }\n  int count(int n, int start) const {\n    if (n <\
    \ 0) {\n      throw std::invalid_argument(\"negative length\");\n    }\n    if\
    \ (n <= 1) {\n      return 0;\n    }\n    int d = int(sum.size()) - 1, q = (n\
    \ - 1) / d, r = (n - 1) % d;\n    std::int64_t wraps = (sum.back() * q + sum[r]\
    \ + residue(start)) / m;\n    return int(std::int64_t(nonzero.back()) * q + nonzero[r]\
    \ - wraps);\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicModularRiseIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_37.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicModularRiseIndex.hpp
layout: document
title: "\u5468\u671F\u5897\u5206\u3067\u5270\u4F59\u304C\u5897\u3048\u308B\u30B9\u30C6\
  \u30C3\u30D7\u6570\u3092\u6C42\u3081\u308B"
---

周期 $D$ の増分列と法 $M$ が与えられる。初期値から増分を順に繰り返すとき、先頭 $N$ 項の隣接剰余が狭義に増える回数を求める。

## API

`eez::daily::PeriodicModularRiseIndex(steps,m).count(n,start)`

法を固定して周期を前処理し、開始値と長さの各問に定数時間で答える。 空の周期、$M\le0$、$N<0$ は invalid_argument。負の増分や負の開始値も標準剰余に直す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(D)$ 時間・空間、照会 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicModularRiseIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    PeriodicModularRiseIndex f({3,1,4},2); assert(f.count(5,3)==1);
}
~~~

## 成立する理由

増分を $[0,M)$ に移すと、剰余が下がるのは境界をまたぐときだけで、一歩で二度はまたがない。ゼロ増分以外の歩数から境界をまたいだ回数を引く。

**関連問題：** [ABC156F](https://atcoder.jp/contests/abc156/tasks/abc156_f)
