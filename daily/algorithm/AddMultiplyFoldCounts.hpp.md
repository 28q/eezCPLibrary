---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_42.cpp
    title: tests/sequence_transforms/range2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AddMultiplyFoldCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AddMultiplyFoldCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AddMultiplyFoldCounts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AddMultiplyFoldCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AddMultiplyFoldCounts.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ add_multiply_fold_counts(const std::vector<int> &a, int m,\n               \
    \                                  int count_mod = 998244353) {\n  using I = std::int64_t;\n\
    \  if (a.empty() || m < 1 || count_mod < 1) {\n    throw std::invalid_argument(\"\
    empty values or nonpositive modulus\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"fold too long\");\n  }\n  auto norm =\
    \ [&](int x) { return int((I(x) % m + m) % m); };\n  std::vector<int> v(m);\n\
    \  v[norm(a[0])] = 1 % count_mod;\n  for (std::size_t i = 1; i < a.size(); ++i)\
    \ {\n    int x = norm(a[i]);\n    std::vector<int> w(m);\n    for (int r = 0;\
    \ r < m; ++r) {\n      for (int t : {int((I(r) + x) % m), int(I(r) * x % m)})\
    \ {\n        w[t] = int((I(w[t]) + v[r]) % count_mod);\n      }\n    }\n    v.swap(w);\n\
    \  }\n  return v;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AddMultiplyFoldCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_42.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AddMultiplyFoldCounts.hpp
layout: document
title: "\u5DE6\u304B\u3089\u8DB3\u3059\u30FB\u639B\u3051\u308B\u4E8C\u629E\u3067\u5F97\
  \u3089\u308C\u308B\u5270\u4F59\u306E\u5206\u5E03\u3092\u6C42\u3081\u308B"
---

非空の整数列がある。左から次の項を足すか掛けるかを毎回選び、各回の結果を $M$ で割った剰余にする。最終値ごとの操作列の個数を求める。

## API

`eez::daily::add_multiply_fold_counts(values,m,count_mod=998244353)`

各剰余への到達手順数を、別に指定した法で返す。 $M,\mathrm{count\_mod}>0$。負の入力は非負剰余に変換。二つの操作が同じ結果でも別の手順として数える。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NM)$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AddMultiplyFoldCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((add_multiply_fold_counts({2,3},5)==std::vector<int>{1,1,0,0,0}));
}
~~~

## 成立する理由

途中の値の剰余だけで次の加算・乗算の行き先が決まる。各状態の個数をその二つの行き先へ加えると手順の重なりなく数えられる。

**関連問題：** [ABC220D](https://atcoder.jp/contests/abc220/tasks/abc220_d)
