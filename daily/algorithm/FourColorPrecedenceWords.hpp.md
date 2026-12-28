---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_55.cpp
    title: tests/sequence_transforms/range2_55.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FourColorPrecedenceWords.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourColorPrecedenceWords.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FourColorPrecedenceWords.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourColorPrecedenceWords.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FourColorPrecedenceWords.hpp.html\n\
    #pragma once\n#include \"../math/PrimeCombinatorics.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline int four_color_precedence_words(int a, int b, int c, int d) {\n  constexpr\
    \ int mod = 998244353;\n  if (std::min({a, b, c, d}) < 0) {\n    throw std::invalid_argument(\"\
    negative multiplicity\");\n  }\n  auto lim = std::int64_t(a) + b + c + d;\n  if\
    \ (lim >= mod) {\n    throw std::length_error(\"factorial limit reaches modulus\"\
    );\n  }\n  PrimeCombinatorics comb(mod, unsigned(lim));\n  if (a == 0) {\n   \
    \ return int(comb.choose(b + c + d, c));\n  }\n  std::uint64_t out = 0;\n  for\
    \ (int i = 0; i <= b; ++i) {\n    out = (out + std::uint64_t(comb.choose(a - 1\
    \ + i, i)) * comb.choose(b - i + c + d, c)) % mod;\n  }\n  return int(out);\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: false
  path: daily/algorithm/FourColorPrecedenceWords.hpp
  requiredBy:
  - tests/sequence_transforms/range2_55.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FourColorPrecedenceWords.hpp
layout: document
title: "\u56DB\u7A2E\u985E\u306E\u5168\u51FA\u73FE\u306B\u304B\u304B\u308B\u5148\u884C\
  \u5236\u7D04\u3092\u6E80\u305F\u3059\u4E26\u3073\u3092\u6570\u3048\u308B"
---

4種類の出現数 $A,B,C,D$ が与えられる。全Aが全C・全Dより前、かつ全Bが全Dより前にある列の個数を求める。

## API

`eez::daily::four_color_precedence_words(a,b,c,d)`

法 998244353 での個数。同じ種類の個体は区別しない。 各出現数は非負で、合計は法未満。

**計算量：** 固定法で $O(A+B+C+D)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/FourColorPrecedenceWords.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(four_color_precedence_words(1,1,1,1)==5);
}
~~~

## 成立する理由

最後のAより前に置くBの数を固定すると、そこまではAとBを並べるだけ。その後は残るBをDの前に置いた固定列にCを差し込む。Aが空の場合も後半のみを数えればよい。

**関連問題：** [ABC405E](https://atcoder.jp/contests/abc405/tasks/abc405_e)
