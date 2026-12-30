---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_01.cpp
    title: tests/fixed_string_operations_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/OptionalBackspaceKeys.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/OptionalBackspaceKeys.hpp
  bundledCode: "#line 2 \"daily/string/OptionalBackspaceKeys.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/OptionalBackspaceKeys.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <string>\n#include <string_view>\n\
    \nnamespace eez::daily {\n\n// Press each key once, either typing its own byte\
    \ ('T') or backspacing ('B').\n// A backspace on an empty buffer is legal. Returns\
    \ a minimum-backspace script.\ninline std::optional<std::string> optional_backspace_keys(std::string_view\
    \ p, std::string_view q) {\n    std::string ops(p.size(),'T');\n    auto i = p.size(),\
    \ j = q.size();\n    while (j) {\n        if (!i) return std::nullopt;\n     \
    \   if (p[i-1] == q[j-1]) { --i; --j; }\n        else {\n            if (i < 2)\
    \ return std::nullopt;\n            ops[i-1] = 'B';\n            i -= 2;\n   \
    \     }\n    }\n    if (i % 2) ops[0] = 'B';\n    for (std::size_t end=i; end>=2;\
    \ end-=2) ops[end-1] = 'B';\n    return ops;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/OptionalBackspaceKeys.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/OptionalBackspaceKeys.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <string>\n#include <string_view>\n\
    \nnamespace eez::daily {\n\n// Press each key once, either typing its own byte\
    \ ('T') or backspacing ('B').\n// A backspace on an empty buffer is legal. Returns\
    \ a minimum-backspace script.\ninline std::optional<std::string> optional_backspace_keys(std::string_view\
    \ p, std::string_view q) {\n    std::string ops(p.size(),'T');\n    auto i = p.size(),\
    \ j = q.size();\n    while (j) {\n        if (!i) return std::nullopt;\n     \
    \   if (p[i-1] == q[j-1]) { --i; --j; }\n        else {\n            if (i < 2)\
    \ return std::nullopt;\n            ops[i-1] = 'B';\n            i -= 2;\n   \
    \     }\n    }\n    if (i % 2) ops[0] = 'B';\n    for (std::size_t end=i; end>=2;\
    \ end-=2) ops[end-1] = 'B';\n    return ops;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/OptionalBackspaceKeys.hpp
  requiredBy:
  - tests/fixed_string_operations_01.cpp
  timestamp: '2026-12-25 01:44:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/OptionalBackspaceKeys.hpp
layout: document
title: "\u5404\u5165\u529B\u6587\u5B57\u3092\u672B\u5C3E\u8FFD\u52A0\u304B\u672B\u5C3E\
  \u524A\u9664\u306B\u4F7F\u3046\u5217\u5909\u63DB\u5224\u5B9A"
---

## 問題

キー列 $P$ が与えられる。各キーでその文字を入力するか、現在の末尾を 1 文字消す。空のときの削除は何もしない。最終結果を $Q$ にできるかを判定する。

## API

`optional_backspace_keys(P,Q)`（名前空間 `eez::daily`）。返す文字列の `T` は入力、`B` はバックスペース。操作列は元のキーと同じ長さ。

## 判定と計算量

後ろから、残すべき最後の文字に一致すれば残し、不一致なら未使用の末尾 2 キーを「入力、削除」で消す。残すキー同士の間と最後の後の捨てるキーは偶数個が必要で、偶数個飛ばして最も右の一致を採ればそれ以前に使える場所が減らない。先頭の余りも 2 個ずつ打って消し、奇数なら最初の 1 個だけ空の削除にする。削除 1 回で余分なキーは高々 2 個しか処理できず、この割当は下界 $\lceil(N-M)/2\rceil$ を達成する。

$N=\lvert P\rvert, M=\lvert Q\rvert$。時間 $O(N+M)$、結果以外 $O(1)$。

## 使用例

~~~cpp
#include "daily/string/OptionalBackspaceKeys.hpp"
#include <array>
#include <cassert>
int main() {
    auto w=eez::daily::optional_backspace_keys("abc","a");
    assert(w && *w=="TTB");
}
~~~
