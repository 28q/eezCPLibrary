---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/string/PrefixCoverIndex.hpp
    title: "\u6587\u5B57\u5217\u5168\u4F53\u3092\u8986\u3046\u63A5\u982D\u8F9E\u306E\
      \u9577\u3055"
  - icon: ':warning:'
    path: tests/daily_string.cpp
    title: tests/daily_string.cpp
  - icon: ':warning:'
    path: tests/daily_text_cover_and_fuzzy.cpp
    title: tests/daily_text_cover_and_fuzzy.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp
    title: verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ZAlgorithm.hpp
  bundledCode: "#line 2 \"daily/string/ZAlgorithm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s)\
    \ {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> z(n);\n\
    \    if (!n) return z;\n    z[0] = n;\n    for (std::size_t i = 1, l = 0, r =\
    \ 0; i < n; ++i) {\n        if (i < r) z[i] = std::min(r - i, z[i - l]);\n   \
    \     while (z[i] < n - i && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i +\
    \ z[i] > r) {\n            l = i;\n            r = i + z[i];\n        }\n    }\n\
    \    return z;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ZAlgorithm.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s) {\n\
    \    const std::size_t n = s.size();\n    std::vector<std::size_t> z(n);\n   \
    \ if (!n) return z;\n    z[0] = n;\n    for (std::size_t i = 1, l = 0, r = 0;\
    \ i < n; ++i) {\n        if (i < r) z[i] = std::min(r - i, z[i - l]);\n      \
    \  while (z[i] < n - i && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i + z[i]\
    \ > r) {\n            l = i;\n            r = i + z[i];\n        }\n    }\n  \
    \  return z;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ZAlgorithm.hpp
  requiredBy:
  - daily/string/PrefixCoverIndex.hpp
  - tests/daily_text_cover_and_fuzzy.cpp
  - tests/daily_string.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp
documentation_of: daily/string/ZAlgorithm.hpp
layout: document
title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\uFF08\
  Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
---

## 問題

列 $S$ に対して、各位置 $i$ から始まる接尾辞と、列全体の最長共通接頭辞の長さを求める。

## API

名前空間は `eez::daily`。

- `z_algorithm(s)`：長さ $$\lvert S\rvert$$ の `std::vector<std::size_t>` を返す。`z[i]` に $$S$$ と $$S[i:]$$ の最長共通接頭辞長を返す。空でなければ `z[0]` は $$\lvert S\rvert$$（0を入れる実装とは異なる）。空列の結果は空。
- 入力は `size()` と添字アクセスを備え、比較には `==` を用いる（例：`std::string_view`、`std::vector<int>`）。

~~~cpp
#include "daily/string/ZAlgorithm.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    auto z = eez::daily::z_algorithm("ababa"sv);
    assert(z[0] == 5 && z[1] == 0 && z[2] == 3);
}
~~~

## 計算量

比較・添字アクセスを定数時間とすると時間 $O(|S|)$、結果以外の追加空間 $O(1)$。
パターンとテキストの照合にも使える。両方に現れない区切り値を挟んで連結し、テキスト側でパターン長以上の一致を探す。すでに見つけた最も右まで届く一致区間を使い、既知の部分の比較を省く。

## 検証

[Library Checker: Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm)
