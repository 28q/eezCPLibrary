---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_57.cpp
    title: tests/sequence_transforms/range2_57.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueLengthMaximumWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueLengthMaximumWindow.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ResidueLengthMaximumWindow.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueLengthMaximumWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueLengthMaximumWindow.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ResidueLengthWindow {\n  std::int64_t\
    \ sum;\n  int l, r;\n};\ninline std::optional<ResidueLengthWindow> residue_length_maximum_window(const\
    \ std::vector<int> &a,\n                                                     \
    \                   int mod, int residue = 0) {\n  if (mod < 1 || residue < 0\
    \ || residue >= mod) {\n    throw std::invalid_argument(\"invalid length residue\"\
    );\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  int n = int(a.size());\n\
    \  using I = std::int64_t;\n  struct P {\n    I sum = 0;\n    int pos = -1;\n\
    \  };\n  std::vector<P> prior(std::min<std::int64_t>(I(n) + 1, mod));\n  prior[0]\
    \ = {0, 0};\n  I sum = 0;\n  std::optional<ResidueLengthWindow> ans;\n  for (int\
    \ r = 1; r <= n; ++r) {\n    sum += a[r - 1];\n    int j = int((I(r) - residue\
    \ + mod) % mod);\n    if (j < int(prior.size()) && prior[j].pos >= 0) {\n    \
    \  auto p = prior[j];\n      auto s = sum - p.sum;\n      if (!ans || s > ans->sum)\
    \ {\n        ans = ResidueLengthWindow{s, p.pos, r};\n      }\n    }\n    auto\
    \ &cur = prior[r % mod];\n    if (cur.pos < 0 || sum < cur.sum) {\n      cur =\
    \ {sum, r};\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ResidueLengthMaximumWindow.hpp
  requiredBy:
  - tests/sequence_transforms/range2_57.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ResidueLengthMaximumWindow.hpp
layout: document
title: "\u9577\u3055\u306E\u5270\u4F59\u3092\u6307\u5B9A\u3057\u305F\u9023\u7D9A\u533A\
  \u9593\u306E\u6700\u5927\u548C\u3092\u6C42\u3081\u308B"
---

整数列に対し、長さを $M$ で割った余りが指定値になる非空連続区間のうち、要素和が最大となるものを求める。

## API

`eez::daily::residue_length_maximum_window(a,mod,residue=0)`

最大 sum と半開区間 [l,r)。可能な長さがなければ nullopt。 $M\ge1,\;0\le residue<M$。要素が全て負でも非空を保つ。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(\min(N+1,M))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ResidueLengthMaximumWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=residue_length_maximum_window({-1,-2,-3},2); assert(q && q->sum==-3 && q->l==0 && q->r==2);
}
~~~

## 成立する理由

右端の剰余から左端の剰余が決まる。その剰余の過去の最小接頭和を引けば最大。問い合わせの後で現在の接頭和を登録するので空区間は候補に入らない。

**関連問題：** [LC3381](https://leetcode.com/problems/maximum-subarray-sum-with-length-divisible-by-k/)
