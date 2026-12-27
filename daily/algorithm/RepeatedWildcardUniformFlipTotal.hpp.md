---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_40.cpp
    title: tests/sequence_transforms/range2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <string_view>\n\nnamespace eez::daily {\ninline int repeated_wildcard_uniform_flip_total(std::string_view\
    \ s, std::uint64_t k) {\n  using I = std::int64_t;\n  constexpr int M = 1000000007;\n\
    \  if (s.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"pattern too long\");\n  }\n  I single = 1;\n  for (char\
    \ c : s) {\n    if (c == '?') {\n      single = single * 2 % M;\n    } else if\
    \ (c != '0' && c != '1') {\n      throw std::invalid_argument(\"invalid wildcard\
    \ letter\");\n    }\n  }\n  if (s.empty() || !k) {\n    return 0;\n  }\n  auto\
    \ w = [](char a, char b) { return a == '?' || b == '?' ? 1 : 2 * (a != b); };\n\
    \  I inside = 0;\n  for (std::size_t i = 1; i < s.size(); ++i) {\n    inside +=\
    \ w(s[i - 1], s[i]);\n  }\n  I end = w(s.front(), s.back());\n  I doubled =\n\
    \      (inside % M * I(k % M) + end * I((k - 1) % M) + ((s.size() > 1 || k > 1)\
    \ ? end : 0)) % M;\n  I ways = 1;\n  for (auto e = k; e; e /= 2, single = single\
    \ * single % M) {\n    if (e % 2) {\n      ways = ways * single % M;\n    }\n\
    \  }\n  return int(ways * doubled % M * 250000002 % M);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp
  requiredBy:
  - tests/sequence_transforms/range2_40.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp
layout: document
title: "\u7E70\u308A\u8FD4\u3059\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u5217\u3092\
  \u5358\u8272\u5316\u3059\u308B\u6700\u5C11\u53CD\u8EE2\u56DE\u6570\u306E\u7DCF\u548C"
---

0・1・? の列を $K$ 回連結する。すべての ? を独立に埋める各方法について、区間ビット反転で全体を単色にする最少手数を求め、その総和を返す。

## API

`eez::daily::repeated_wildcard_uniform_flip_total(pattern,copies)`

繰り返した列を構築せず、全割当での手数和を法 $10^9+7$ で返す。 文字は 0,1,? のみ。空列または 0 回コピーでは 0。別のコピーの ? は独立。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+\log(K+1))$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(repeated_wildcard_uniform_flip_total("?",2)==2);
}
~~~

## 成立する理由

異なる隣接境界が $T$ 本なら、最少反転数は少ない色のラン数で $\lceil T/2\rceil$。従って 2 倍した手数は $T$ と両端が異なる指標の和になる。各対が異なる割当数を、コピー内・境界・両端に分けて合計する。

**関連問題：** [ABC200F](https://atcoder.jp/contests/abc200/tasks/abc200_f)
