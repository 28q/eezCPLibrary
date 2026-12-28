---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_56.cpp
    title: tests/sequence_transforms/range2_56.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConcatenatedProgressionResidue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConcatenatedProgressionResidue.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ConcatenatedProgressionResidue.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConcatenatedProgressionResidue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConcatenatedProgressionResidue.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily {\n\
    inline std::uint32_t concatenated_progression_residue(std::uint64_t count, std::uint64_t\
    \ first,\n                                                      std::uint64_t\
    \ step, std::uint32_t mod,\n                                                 \
    \     int radix = 10) {\n  using U = std::uint64_t;\n  using Mat = std::array<std::array<U,\
    \ 3>, 3>;\n  if (!mod || radix < 2) {\n    throw std::invalid_argument(\"invalid\
    \ radix or modulus\");\n  }\n  if (!count) {\n    return 0;\n  }\n  if (step &&\
    \ (count - 1) > (std::numeric_limits<U>::max() - first) / step) {\n    throw std::overflow_error(\"\
    term exceeds uint64\");\n  }\n  auto mul = [&](const Mat &a, const Mat &b) {\n\
    \    Mat c{};\n    for (int i = 0; i < 3; ++i) {\n      for (int k = 0; k < 3;\
    \ ++k) {\n        for (int j = 0; j < 3; ++j) {\n          c[i][j] = (c[i][j]\
    \ + (a[i][k] * b[k][j]) % mod) % mod;\n        }\n      }\n    }\n    return c;\n\
    \  };\n  U ans = 0, cur = first, base = U(radix), bound = U(radix) - 1, scale\
    \ = base % mod;\n  while (count) {\n    while (cur > bound) {\n      bound = bound\
    \ > (std::numeric_limits<U>::max() - (base - 1)) / base\n                  ? std::numeric_limits<U>::max()\n\
    \                  : bound * base + base - 1;\n      scale = scale * base % mod;\n\
    \    }\n    U skip = count;\n    if (step) {\n      U k = (bound - cur) / step;\n\
    \      if (k < count - 1) {\n        skip = k + 1;\n      }\n    }\n    Mat m{{{scale,\
    \ 1 % mod, 0}, {0, 1 % mod, step % mod}, {0, 0, 1 % mod}}},\n        acc{{{1 %\
    \ mod, 0, 0}, {0, 1 % mod, 0}, {0, 0, 1 % mod}}};\n    for (U e = skip; e; e >>=\
    \ 1) {\n      if (e & 1) {\n        acc = mul(acc, m);\n      }\n      m = mul(m,\
    \ m);\n    }\n    ans = ((acc[0][0] * ans % mod + acc[0][1] * (cur % mod) % mod)\
    \ % mod + acc[0][2]) % mod;\n    count -= skip;\n    if (count) {\n      cur +=\
    \ step * skip;\n    }\n  }\n  return std::uint32_t(ans);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ConcatenatedProgressionResidue.hpp
  requiredBy:
  - tests/sequence_transforms/range2_56.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConcatenatedProgressionResidue.hpp
layout: document
title: "\u7B49\u5DEE\u6570\u5217\u306E\u8868\u8A18\u3092\u9806\u306B\u9023\u7D50\u3057\
  \u305F\u5024\u306E\u5270\u4F59\u3092\u6C42\u3081\u308B"
---

同じ基数で表記した非負の等差数列を順につなぐ。連結結果を指定法で割った余りを、文字列を展開せずに求める。

## API

`eez::daily::concatenated_progression_residue(count,first,step,mod,radix=10)`

項数0なら空の値0。0自体は1桁。 非負の公差、各項は uint64 に収まること。法は正の uint32、基数2以上。

**計算量：** 同じ桁数のまとまりが $D$ 個なら $O(D\log(N+2)+\log_B(V+2))$ 時間、$O(1)$ 空間（最大項 $V$）。

## 使用例

~~~cpp
#include "daily/algorithm/ConcatenatedProgressionResidue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(concatenated_progression_residue(3,9,1,1000000)==91011);
}
~~~

## 成立する理由

桁数が同じ区間では、連結済み値を基数の桁数乗でずらし、現在項を足し、次の項に公差を足す。この三成分の一次変換をまとめて累乗する。桁境界は整数で判定する。

**関連問題：** [ABC129F](https://atcoder.jp/contests/abc129/tasks/abc129_f)
