---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_53.cpp
    title: tests/sequence_transforms/range2_53.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedColorContactWords.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedColorContactWords.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FixedColorContactWords.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedColorContactWords.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedColorContactWords.hpp.html\n\
    #pragma once\n#include \"../math/PrimeCombinatorics.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline int fixed_color_contact_words(int red, int green, int blue, int count)\
    \ {\n  constexpr int mod = 998244353;\n  if (red < 0 || green < 0 || blue < 0\
    \ || count < 0) {\n    throw std::invalid_argument(\"negative multiplicity\");\n\
    \  }\n  if (count > std::min(red, green)) {\n    return 0;\n  }\n  auto lim =\
    \ std::int64_t(blue) + std::max(red, green);\n  if (lim >= mod) {\n    throw std::length_error(\"\
    factorial limit reaches modulus\");\n  }\n  int m = blue + count;\n  PrimeCombinatorics\
    \ c(mod, unsigned(lim));\n  std::uint64_t ans = c.choose(blue + red, m);\n  ans\
    \ = ans * c.choose(blue + green, m) % mod;\n  return int(ans * c.choose(m, count)\
    \ % mod);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: false
  path: daily/algorithm/FixedColorContactWords.hpp
  requiredBy:
  - tests/sequence_transforms/range2_53.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedColorContactWords.hpp
layout: document
title: "\u6307\u5B9A\u8272\u6570\u3068\u6307\u5B9A\u96A3\u63A5\u56DE\u6570\u3092\u6E80\
  \u305F\u3059\u4E09\u8272\u5217\u3092\u6570\u3048\u308B"
---

3色の出現数 $R,G,B$ と回数 $K$ に対して、赤の直後に緑がちょうど $K$ 回現れる色列の個数を求める。

## API

`eez::daily::fixed_color_contact_words(red,green,blue,count)`

法 998244353 の個数。各色が0個のケースも扱う。 非負整数。可能な場合は $B+\max(R,G)<998244353$。

**計算量：** 固定法で $O(B+\max(R,G))$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/FixedColorContactWords.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(fixed_color_contact_words(2,1,1,1)==6);
}
~~~

## 成立する理由

RG を一つの印に縮約する。青と印の並びの隙間は、別の RG を作らないため必ず緑の列の後に赤の列が続く。隙間への2色の独立な配分と印の置き方を二項係数で掛ける。

**関連問題：** [ABC266G](https://atcoder.jp/contests/abc266/tasks/abc266_g)
