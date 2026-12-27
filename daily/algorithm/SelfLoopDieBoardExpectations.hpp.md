---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_41.cpp
    title: tests/sequence_transforms/range2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SelfLoopDieBoardExpectations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelfLoopDieBoardExpectations.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SelfLoopDieBoardExpectations.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelfLoopDieBoardExpectations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SelfLoopDieBoardExpectations.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<int> self_loop_die_board_expectations(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  constexpr int m = 998244353;\n\
    \  if (a.size() >= std::size_t(m - 1)) {\n    throw std::length_error(\"board\
    \ size too large\");\n  }\n  int n = int(a.size()) + 1;\n  std::vector<int> v(n),\
    \ sum(n + 1), inv(n);\n  if (n >= 2) {\n    inv[1] = 1;\n  }\n  for (int i = 2;\
    \ i < n; ++i) {\n    inv[i] = int(m - I(m / i) * inv[m % i] % m);\n  }\n  for\
    \ (int i = n - 2; i >= 0; --i) {\n    int d = a[i];\n    if (d < 1 || d > n -\
    \ i - 1) {\n      throw std::invalid_argument(\"invalid die\");\n    }\n    v[i]\
    \ = int((I(d) + 1 + sum[i + 1] - sum[i + d + 1] + m) % m * inv[d] % m);\n    sum[i]\
    \ = int((I(v[i]) + sum[i + 1]) % m);\n  }\n  return v;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SelfLoopDieBoardExpectations.hpp
  requiredBy:
  - tests/sequence_transforms/range2_41.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SelfLoopDieBoardExpectations.hpp
layout: document
title: "\u4F4D\u7F6E\u5225\u306B\u9762\u6570\u304C\u7570\u306A\u308B\u505C\u6EDE\u3042\
  \u308A\u306E\u30B5\u30A4\u30B3\u30ED\u306E\u6B8B\u308A\u624B\u6570\u3092\u6C42\u3081\
  \u308B"
---

位置 $i$ から $0,1,\ldots,A_i$ マスが等確率で進める。終点を超えない前進盤で、各初期位置から終点へ到達するまでの期待手数を求める。

## API

`eez::daily::self_loop_die_board_expectations(max_step)`

各開始位置の期待値を法 998244353 で返す。空のルール列は終点一つだけ。 $1\le A_i\le N-1-i$。位置数 $N<998244353$。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/SelfLoopDieBoardExpectations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=self_loop_die_board_expectations({1,1}); assert((q==std::vector<int>{4,2,0}));
}
~~~

## 成立する理由

0 の出目による自己遷移を左辺に移すと、分母は $A_i$、分子は $A_i+1$ と後続状態の和になる。後ろから累積和を持てばその和は定数時間で求められる。

**関連問題：** [ABC263E](https://atcoder.jp/contests/abc263/tasks/abc263_e)
