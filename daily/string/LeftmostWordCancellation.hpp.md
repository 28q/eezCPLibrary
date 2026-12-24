---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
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
    - https://28q.github.io/eezCPLibrary/daily/string/LeftmostWordCancellation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LeftmostWordCancellation.hpp
  bundledCode: "#line 2 \"daily/string/LeftmostWordCancellation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LeftmostWordCancellation.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <vector>\n#line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #line 4 \"daily/string/PrefixFunction.hpp\"\n#include <numeric>\n#line 6 \"daily/string/PrefixFunction.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const\
    \ Seq& s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t>\
    \ pi(n);\n    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n\
    \        while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k])\
    \ ++k;\n        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class\
    \ Pattern>\nstd::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern&\
    \ pattern) {\n    const std::size_t n = text.size(), m = pattern.size();\n   \
    \ if (!m) {\n        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 9 \"daily/string/LeftmostWordCancellation.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct LeftmostWordResult { std::string remaining; std::size_t deletions=0;\
    \ };\n// Always erase the LEFTMOST occurrence of a single nonempty literal word.\n\
    inline LeftmostWordResult leftmost_word_cancellation(std::string_view p,std::string_view\
    \ word) {\n    if(word.empty()) throw std::invalid_argument(\"empty removal word\"\
    );\n    const auto pi=prefix_function(word);\n    std::vector<std::size_t> lens;\n\
    \    LeftmostWordResult ans;\n    for(auto c:p) {\n        auto j=lens.empty()?\
    \ 0 : lens.back();\n        while(j && word[j]!=c) j=pi[j-1];\n        if(word[j]==c)\
    \ ++j;\n        lens.push_back(j);\n        ans.remaining.push_back(c);\n    \
    \    if(j==word.size()) {\n            lens.resize(lens.size()-word.size());\n\
    \            ans.remaining.resize(ans.remaining.size()-word.size());\n       \
    \     ++ans.deletions;\n        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LeftmostWordCancellation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LeftmostWordCancellation.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <vector>\n#include \"PrefixFunction.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct LeftmostWordResult { std::string remaining; std::size_t deletions=0;\
    \ };\n// Always erase the LEFTMOST occurrence of a single nonempty literal word.\n\
    inline LeftmostWordResult leftmost_word_cancellation(std::string_view p,std::string_view\
    \ word) {\n    if(word.empty()) throw std::invalid_argument(\"empty removal word\"\
    );\n    const auto pi=prefix_function(word);\n    std::vector<std::size_t> lens;\n\
    \    LeftmostWordResult ans;\n    for(auto c:p) {\n        auto j=lens.empty()?\
    \ 0 : lens.back();\n        while(j && word[j]!=c) j=pi[j-1];\n        if(word[j]==c)\
    \ ++j;\n        lens.push_back(j);\n        ans.remaining.push_back(c);\n    \
    \    if(j==word.size()) {\n            lens.resize(lens.size()-word.size());\n\
    \            ans.remaining.resize(ans.remaining.size()-word.size());\n       \
    \     ++ans.deletions;\n        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/LeftmostWordCancellation.hpp
  requiredBy:
  - tests/fixed_string_operations_01.cpp
  timestamp: '2026-12-25 01:44:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LeftmostWordCancellation.hpp
layout: document
title: "\u56FA\u5B9A\u8A9E\u306E\u5DE6\u7AEF\u51FA\u73FE\u3092\u7E70\u308A\u8FD4\u3057\
  \u6D88\u3059"
---

## 問題

空でない語 $W$ がある間、現在の $P$ で最も左にある $W$ を消す。最後に残る列と削除回数を求める。

## API

`leftmost_word_cancellation(P,W)`（名前空間 `eez::daily`）。`LeftmostWordResult{remaining,deletions}`。$W$ が空なら `invalid_argument`。自己重なりする語も可。

## 判定と計算量

固定長の語では最初に右端が確定した出現が左端の出現。読み終えた部分は常に出現を含まないように保ち、新たな末尾一致だけを取り除く。出力の各位置に KMP の一致長を保存すれば削除直後も再走査不要。削除時に戻る一致長は高々語長であり、削った文字数に償却できる。

$N=\lvert P\rvert$。時間・領域 $O(N+\lvert W\rvert)$。

## 使用例

~~~cpp
#include "daily/string/LeftmostWordCancellation.hpp"
#include <array>
#include <cassert>
int main() {
    auto w=eez::daily::leftmost_word_cancellation("daabcbaabcbc","abc");
    assert(w.remaining=="dab" && w.deletions==3);
}
~~~
