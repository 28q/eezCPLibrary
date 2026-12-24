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
    - https://28q.github.io/eezCPLibrary/daily/string/ChunkQueueRefill.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ChunkQueueRefill.hpp
  bundledCode: "#line 2 \"daily/string/ChunkQueueRefill.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ChunkQueueRefill.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <string_view>\n#line 2 \"daily/string/PrefixFunction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #line 4 \"daily/string/PrefixFunction.hpp\"\n#include <numeric>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const\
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
    #line 7 \"daily/string/ChunkQueueRefill.hpp\"\n\nnamespace eez::daily {\n\n//\
    \ Remove k front bytes and append any k bytes, preserving the length.\n// If positive\
    \ is true, require at least one round, including when P==Q.\ninline std::optional<std::size_t>\
    \ chunk_queue_refill(std::string_view p, std::string_view q,\n               \
    \                                      std::size_t k, bool positive=false) {\n\
    \    const auto n=p.size();\n    if (q.size()!=n || !k || k>n) return std::nullopt;\n\
    \    if (!positive && p==q) return 0;\n    const auto pi=prefix_function(q);\n\
    \    std::size_t l=0;\n    for(auto c:p) {\n        while (l && q[l]!=c) l=pi[l-1];\n\
    \        if(q[l]==c) ++l;\n        // A full match is possible only at the end\
    \ since P and Q have equal length.\n    }\n    if(l==n) l=pi[l-1];\n    for(;l;l=pi[l-1])\
    \ if((n-l)%k==0) return (n-l)/k;\n    return n/k + (n%k!=0);\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ChunkQueueRefill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ChunkQueueRefill.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <string_view>\n#include \"PrefixFunction.hpp\"\
    \n\nnamespace eez::daily {\n\n// Remove k front bytes and append any k bytes,\
    \ preserving the length.\n// If positive is true, require at least one round,\
    \ including when P==Q.\ninline std::optional<std::size_t> chunk_queue_refill(std::string_view\
    \ p, std::string_view q,\n                                                   \
    \  std::size_t k, bool positive=false) {\n    const auto n=p.size();\n    if (q.size()!=n\
    \ || !k || k>n) return std::nullopt;\n    if (!positive && p==q) return 0;\n \
    \   const auto pi=prefix_function(q);\n    std::size_t l=0;\n    for(auto c:p)\
    \ {\n        while (l && q[l]!=c) l=pi[l-1];\n        if(q[l]==c) ++l;\n     \
    \   // A full match is possible only at the end since P and Q have equal length.\n\
    \    }\n    if(l==n) l=pi[l-1];\n    for(;l;l=pi[l-1]) if((n-l)%k==0) return (n-l)/k;\n\
    \    return n/k + (n%k!=0);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/ChunkQueueRefill.hpp
  requiredBy:
  - tests/fixed_string_operations_01.cpp
  timestamp: '2026-12-25 01:44:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ChunkQueueRefill.hpp
layout: document
title: "\u5148\u982D\u3092\u56FA\u5B9A\u9577\u3060\u3051\u6368\u3066\u3001\u672B\u5C3E\
  \u306B\u540C\u3058\u9577\u3055\u3092\u8DB3\u3059"
---

## 問題

長さ $N$ の列 $P,Q$ に対して、1 回で先頭 $K$ 文字を消し、自由に選んだ $K$ 文字を末尾に足す。$P$ を $Q$ に変える最少回数を求める。

## API

`chunk_queue_refill(P,Q,K,positive=false)`（名前空間 `eez::daily`）。長さ不一致、$K=0$ または $K>N$ は `nullopt`。`positive=true` は $P=Q$ のときも 1 回以上要求する。

## 判定と計算量

$tK<N$ 回分の文字を捨てた時点では $P[tK,N)$ が $Q$ の先頭と一致することが必要十分。KMP の失敗リンクで $P$ の接尾辞かつ $Q$ の接頭辞である長さを降順に調べる。一致が残らない場合も $\lceil N/K\rceil$ 回後には全位置を指定できる。

$N=\lvert P\rvert, M=\lvert Q\rvert$。時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/ChunkQueueRefill.hpp"
#include <array>
#include <cassert>
int main() {
    assert(eez::daily::chunk_queue_refill("abcab","cabxy",2)==1);
    assert(eez::daily::chunk_queue_refill("aaaa","aaaa",2,true)==1);
}
~~~
