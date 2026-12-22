---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_indices.cpp
    title: tests/daily_text_indices.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ShortestAbsentSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ShortestAbsentSubsequence.hpp
  bundledCode: "#line 2 \"daily/string/ShortestAbsentSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ShortestAbsentSubsequence.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <string>\n#include <string_view>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Alphabet is treated as a set.\
    \ Return nullopt if it is empty.\ntemplate<std::integral T, std::integral U, std::size_t\
    \ E, std::size_t F>\n    requires std::same_as<std::remove_cv_t<T>, std::remove_cv_t<U>>\n\
    std::optional<std::vector<std::remove_cv_t<T>>>\nshortest_absent_subsequence(std::span<T,\
    \ E> text, std::span<U, F> alphabet) {\n    using V = std::remove_cv_t<T>;\n \
    \   const std::size_t n = text.size();\n    if (n == std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"text too large\");\n    std::vector<V> symbols(alphabet.begin(),\
    \ alphabet.end());\n    std::sort(symbols.begin(), symbols.end());\n    symbols.erase(std::unique(symbols.begin(),\
    \ symbols.end()), symbols.end());\n    if (symbols.empty()) return std::nullopt;\n\
    \    std::vector<std::size_t> score(symbols.size()), next(symbols.size());\n \
    \   std::vector<std::size_t> length(n + 1, 1), jump(n + 1), choice(n + 1);\n \
    \   std::set<std::pair<std::size_t, std::size_t>> options;\n    for (std::size_t\
    \ i = 0; i < symbols.size(); ++i) options.emplace_hint(options.end(), 0, i);\n\
    \    for (std::size_t i = n; i > 0; --i) {\n        const auto at = std::lower_bound(symbols.begin(),\
    \ symbols.end(), text[i - 1]);\n        if (at != symbols.end() && *at == text[i\
    \ - 1]) {\n            const auto c = std::size_t(at - symbols.begin());\n   \
    \         options.erase({score[c], c});\n            score[c] = length[i];\n \
    \           next[c] = i;\n            options.emplace(score[c], c);\n        }\n\
    \        const auto [cost, c] = *options.begin();\n        length[i - 1] = cost\
    \ + 1;\n        choice[i - 1] = c;\n        jump[i - 1] = next[c];\n    }\n  \
    \  std::vector<V> out;\n    out.reserve(length.front());\n    for (std::size_t\
    \ i = 0;;) {\n        out.push_back(symbols[choice[i]]);\n        i = jump[i];\n\
    \        if (!i) break;\n    }\n    return out;\n}\n\ninline std::optional<std::string>\n\
    shortest_absent_subsequence(std::string_view text, std::string_view alphabet)\
    \ {\n    std::vector<unsigned char> a(text.begin(), text.end()), b(alphabet.begin(),\
    \ alphabet.end());\n    const auto out = shortest_absent_subsequence(std::span(a),\
    \ std::span(b));\n    if (!out) return std::nullopt;\n    return std::string(out->begin(),\
    \ out->end());\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ShortestAbsentSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ShortestAbsentSubsequence.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <string>\n#include <string_view>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Alphabet is treated as a set.\
    \ Return nullopt if it is empty.\ntemplate<std::integral T, std::integral U, std::size_t\
    \ E, std::size_t F>\n    requires std::same_as<std::remove_cv_t<T>, std::remove_cv_t<U>>\n\
    std::optional<std::vector<std::remove_cv_t<T>>>\nshortest_absent_subsequence(std::span<T,\
    \ E> text, std::span<U, F> alphabet) {\n    using V = std::remove_cv_t<T>;\n \
    \   const std::size_t n = text.size();\n    if (n == std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"text too large\");\n    std::vector<V> symbols(alphabet.begin(),\
    \ alphabet.end());\n    std::sort(symbols.begin(), symbols.end());\n    symbols.erase(std::unique(symbols.begin(),\
    \ symbols.end()), symbols.end());\n    if (symbols.empty()) return std::nullopt;\n\
    \    std::vector<std::size_t> score(symbols.size()), next(symbols.size());\n \
    \   std::vector<std::size_t> length(n + 1, 1), jump(n + 1), choice(n + 1);\n \
    \   std::set<std::pair<std::size_t, std::size_t>> options;\n    for (std::size_t\
    \ i = 0; i < symbols.size(); ++i) options.emplace_hint(options.end(), 0, i);\n\
    \    for (std::size_t i = n; i > 0; --i) {\n        const auto at = std::lower_bound(symbols.begin(),\
    \ symbols.end(), text[i - 1]);\n        if (at != symbols.end() && *at == text[i\
    \ - 1]) {\n            const auto c = std::size_t(at - symbols.begin());\n   \
    \         options.erase({score[c], c});\n            score[c] = length[i];\n \
    \           next[c] = i;\n            options.emplace(score[c], c);\n        }\n\
    \        const auto [cost, c] = *options.begin();\n        length[i - 1] = cost\
    \ + 1;\n        choice[i - 1] = c;\n        jump[i - 1] = next[c];\n    }\n  \
    \  std::vector<V> out;\n    out.reserve(length.front());\n    for (std::size_t\
    \ i = 0;;) {\n        out.push_back(symbols[choice[i]]);\n        i = jump[i];\n\
    \        if (!i) break;\n    }\n    return out;\n}\n\ninline std::optional<std::string>\n\
    shortest_absent_subsequence(std::string_view text, std::string_view alphabet)\
    \ {\n    std::vector<unsigned char> a(text.begin(), text.end()), b(alphabet.begin(),\
    \ alphabet.end());\n    const auto out = shortest_absent_subsequence(std::span(a),\
    \ std::span(b));\n    if (!out) return std::nullopt;\n    return std::string(out->begin(),\
    \ out->end());\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ShortestAbsentSubsequence.hpp
  requiredBy:
  - tests/daily_text_indices.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ShortestAbsentSubsequence.hpp
layout: document
title: "\u90E8\u5206\u5217\u3068\u3057\u3066\u73FE\u308C\u306A\u3044\u6700\u77ED\u5217"
---

## 問題

固定列 $S$ と許される記号の集合に対して、許された記号だけで作られ、$S$ の部分列として現れない最短の列を求める。
同じ長さの解では辞書順最小を返す。部分列の位置は連続でなくてよい。

## API

- `eez::daily::shortest_absent_subsequence(text,alphabet)`：2つの `std::string_view` を渡すと `std::optional<std::string>`、同じ整数型を要素とする2つの `std::span` を渡すと、その整数のベクトルを包んだ `std::optional` を返す。
- 記号集合の入力順・重複は無視する。各整数または符号なしバイトの大小で辞書順を定める。
- 記号集合が空なら `std::nullopt`（空列は常に部分列なので解がない）。テキストが空で記号集合が非空なら最小の記号1個。テキストに集合外の記号があってもよい。

~~~cpp
#include "daily/string/ShortestAbsentSubsequence.hpp"
#include <cassert>
int main() {
    const auto a = eez::daily::shortest_absent_subsequence("abba", "ba");
    assert(a && *a == "aaa");
}
~~~

## 計算量

テキスト長 $N$、記号集合の入力長 $A$、異なる記号数 $D$ とする。整数版では集合が空なら直ちに終了する。
集合の整列・重複除去とDPの初期化は、$A\ge2$ で $O(A\log A)$、1要素なら定数時間。その後の走査・復元は $D\ge2$ と $N>0$ で $O(N\log D)$、1種類ならテキスト長に線形。空のテキストでは初期化後に記号を1個返すだけ。作業領域は $O(N+A)$。バイト列版は符号なしバイトへの変換用コピーも作る。
