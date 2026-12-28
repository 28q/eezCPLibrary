---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMaskedDigitRows.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMaskedDigitRows.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedMaskedDigitRows.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMaskedDigitRows.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMaskedDigitRows.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <string>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline int ordered_masked_digit_rows(const std::vector<std::string>\
    \ &rows, int radix = 10) {\n  constexpr int mod = 998244353;\n  if (radix < 2\
    \ || radix > 10) {\n    throw std::invalid_argument(\"radix must be 2..10\");\n\
    \  }\n  if (rows.empty()) {\n    return 1;\n  }\n  if (rows.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many rows\");\n  }\n  const auto\
    \ m = rows[0].size();\n  for (const auto &s : rows) {\n    if (s.size() != m)\
    \ {\n      throw std::invalid_argument(\"unequal row length\");\n    }\n    for\
    \ (char c : s) {\n      if (c != '?' && (c < '0' || c >= '0' + radix)) {\n   \
    \     throw std::invalid_argument(\"invalid digit\");\n      }\n    }\n  }\n \
    \ int n = int(rows.size());\n  using Tab = std::vector<std::vector<int>>;\n  Tab\
    \ suffix(n + 1, std::vector<int>(n + 1));\n  for (int l = 0; l <= n; ++l) {\n\
    \    for (int r = l; r <= std::min(n, l + 1); ++r) {\n      suffix[l][r] = 1;\n\
    \    }\n  }\n  for (auto c = m; c-- > 0;) {\n    Tab rest(n + 1, std::vector<int>(n\
    \ + 1));\n    for (int l = 0; l <= n; ++l) {\n      rest[l][l] = 1;\n    }\n \
    \   for (int digit = radix; digit-- > 0;) {\n      Tab next = rest;\n      for\
    \ (int l = 0; l < n; ++l) {\n        for (int e = l + 1; e <= n; ++e) {\n    \
    \      char ch = rows[e - 1][c];\n          if (ch != '?' && ch != '0' + digit)\
    \ {\n            break;\n          }\n          for (int r = e; r <= n; ++r) {\n\
    \            next[l][r] = int((next[l][r] + std::int64_t(suffix[l][e]) * rest[e][r])\
    \ % mod);\n          }\n        }\n      }\n      rest.swap(next);\n    }\n  \
    \  suffix.swap(rest);\n  }\n  return suffix[0][n];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedMaskedDigitRows.hpp
  requiredBy:
  - tests/sequence_transforms/range2_53.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedMaskedDigitRows.hpp
layout: document
title: "\u7A7A\u6B04\u6570\u5B57\u3092\u57CB\u3081\u3066\u56FA\u5B9A\u5E45\u306E\u6574\
  \u6570\u5217\u3092\u72ED\u7FA9\u5897\u52A0\u306B\u3059\u308B\u65B9\u6CD5\u3092\u6570\
  \u3048\u308B"
---

同じ桁数の整数を表す数字列が複数与えられる。各 ? を独立に数字で埋めて、整数列全体が狭義増加となる割当て数を求める。

## API

`eez::daily::ordered_masked_digit_rows(rows,radix=10)`

法 998244353 での個数。先頭零も固定幅の数字として扱う。 基数2から10。行幅はすべて同じ。空列には1通り。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 行数 $N$、桁数 $L$、基数 $B$ として $O(LBN^3+N^2)$ 時間、$O(N^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedMaskedDigitRows.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(ordered_masked_digit_rows({"?","?"},3)==3);
}
~~~

## 成立する理由

同じ接頭辞を持つ行区間は連続する。次の桁が d になる先頭部分区間を選び、その内部の大小は後続桁へ、残りは d より大きい桁へ任せて積を取る。全桁が尽きた同値群は高々1行だけ許す。

**関連問題：** [ABC292G](https://atcoder.jp/contests/abc292/tasks/abc292_g)
