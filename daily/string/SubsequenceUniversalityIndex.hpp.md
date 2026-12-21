---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_subsequence_universality_index.cpp
    title: tests/daily_subsequence_universality_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/SubsequenceUniversalityIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubsequenceUniversalityIndex.hpp
  bundledCode: "#line 2 \"daily/string/SubsequenceUniversalityIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SubsequenceUniversalityIndex.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass SubsequenceUniversalityIndex\
    \ {\n    std::string text_;\n    std::array<bool, 256> alphabet_{};\n    std::size_t\
    \ sigma_ = 0;\n    std::vector<std::vector<std::size_t>> jump_;\n    void check(std::size_t\
    \ l, std::size_t r) const {\n        if (l > r || r > text_.size()) throw std::out_of_range(\"\
    subsequence universality interval\");\n    }\npublic:\n    SubsequenceUniversalityIndex(std::string_view\
    \ text, std::string_view alphabet) : text_(text) {\n        for (unsigned char\
    \ c : alphabet) if (!alphabet_[c]) { alphabet_[c] = true; ++sigma_; }\n      \
    \  if (!sigma_) throw std::invalid_argument(\"empty universality alphabet\");\n\
    \        const auto n = text_.size();\n        if (n > std::numeric_limits<std::size_t>::max()\
    \ - 2) throw std::length_error(\"universality index length\");\n        const\
    \ auto none = n + 1;\n        std::vector<std::size_t> first(n + 2, none);\n \
    \       std::array<std::size_t, 256> freq{};\n        std::size_t missing = sigma_,\
    \ r = 0;\n        for (std::size_t l = 0; l < n; ++l) {\n            while (missing\
    \ && r < n) {\n                const auto c = static_cast<unsigned char>(text_[r++]);\n\
    \                if (alphabet_[c] && !freq[c]++) --missing;\n            }\n \
    \           if (!missing) first[l] = r;\n            const auto c = static_cast<unsigned\
    \ char>(text_[l]);\n            if (alphabet_[c] && !--freq[c]) ++missing;\n \
    \       }\n        jump_.push_back(std::move(first));\n        const auto levels\
    \ = std::bit_width(n / sigma_);\n        for (int b = 1; b < levels; ++b) {\n\
    \            const auto& prev = jump_.back();\n            std::vector<std::size_t>\
    \ next(n + 2);\n            for (std::size_t i = 0; i <= none; ++i) next[i] =\
    \ prev[prev[i]];\n            jump_.push_back(std::move(next));\n        }\n \
    \   }\n    std::size_t query(std::size_t l, std::size_t r) const {\n        check(l,\
    \ r);\n        std::size_t answer = 0;\n        for (std::size_t b = jump_.size();\
    \ b > 0; --b)\n            if (const auto next = jump_[b - 1][l]; next <= r) {\n\
    \                answer += std::size_t{1} << (b - 1);\n                l = next;\n\
    \            }\n        return answer;\n    }\n    // Return one shortest absent\
    \ subsequence of the interval; not necessarily lexicographically smallest.\n \
    \   std::string witness(std::size_t l, std::size_t r) const {\n        check(l,\
    \ r);\n        std::string answer;\n        while (jump_[0][l] <= r) {\n     \
    \       l = jump_[0][l];\n            answer.push_back(text_[l - 1]);\n      \
    \  }\n        std::array<bool, 256> present{};\n        for (std::size_t i = l;\
    \ i < r; ++i) present[static_cast<unsigned char>(text_[i])] = true;\n        for\
    \ (unsigned c = 0; c < 256; ++c)\n            if (alphabet_[c] && !present[c])\
    \ { answer.push_back(static_cast<char>(c)); break; }\n        return answer;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubsequenceUniversalityIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/SubsequenceUniversalityIndex.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass SubsequenceUniversalityIndex\
    \ {\n    std::string text_;\n    std::array<bool, 256> alphabet_{};\n    std::size_t\
    \ sigma_ = 0;\n    std::vector<std::vector<std::size_t>> jump_;\n    void check(std::size_t\
    \ l, std::size_t r) const {\n        if (l > r || r > text_.size()) throw std::out_of_range(\"\
    subsequence universality interval\");\n    }\npublic:\n    SubsequenceUniversalityIndex(std::string_view\
    \ text, std::string_view alphabet) : text_(text) {\n        for (unsigned char\
    \ c : alphabet) if (!alphabet_[c]) { alphabet_[c] = true; ++sigma_; }\n      \
    \  if (!sigma_) throw std::invalid_argument(\"empty universality alphabet\");\n\
    \        const auto n = text_.size();\n        if (n > std::numeric_limits<std::size_t>::max()\
    \ - 2) throw std::length_error(\"universality index length\");\n        const\
    \ auto none = n + 1;\n        std::vector<std::size_t> first(n + 2, none);\n \
    \       std::array<std::size_t, 256> freq{};\n        std::size_t missing = sigma_,\
    \ r = 0;\n        for (std::size_t l = 0; l < n; ++l) {\n            while (missing\
    \ && r < n) {\n                const auto c = static_cast<unsigned char>(text_[r++]);\n\
    \                if (alphabet_[c] && !freq[c]++) --missing;\n            }\n \
    \           if (!missing) first[l] = r;\n            const auto c = static_cast<unsigned\
    \ char>(text_[l]);\n            if (alphabet_[c] && !--freq[c]) ++missing;\n \
    \       }\n        jump_.push_back(std::move(first));\n        const auto levels\
    \ = std::bit_width(n / sigma_);\n        for (int b = 1; b < levels; ++b) {\n\
    \            const auto& prev = jump_.back();\n            std::vector<std::size_t>\
    \ next(n + 2);\n            for (std::size_t i = 0; i <= none; ++i) next[i] =\
    \ prev[prev[i]];\n            jump_.push_back(std::move(next));\n        }\n \
    \   }\n    std::size_t query(std::size_t l, std::size_t r) const {\n        check(l,\
    \ r);\n        std::size_t answer = 0;\n        for (std::size_t b = jump_.size();\
    \ b > 0; --b)\n            if (const auto next = jump_[b - 1][l]; next <= r) {\n\
    \                answer += std::size_t{1} << (b - 1);\n                l = next;\n\
    \            }\n        return answer;\n    }\n    // Return one shortest absent\
    \ subsequence of the interval; not necessarily lexicographically smallest.\n \
    \   std::string witness(std::size_t l, std::size_t r) const {\n        check(l,\
    \ r);\n        std::string answer;\n        while (jump_[0][l] <= r) {\n     \
    \       l = jump_[0][l];\n            answer.push_back(text_[l - 1]);\n      \
    \  }\n        std::array<bool, 256> present{};\n        for (std::size_t i = l;\
    \ i < r; ++i) present[static_cast<unsigned char>(text_[i])] = true;\n        for\
    \ (unsigned c = 0; c < 256; ++c)\n            if (alphabet_[c] && !present[c])\
    \ { answer.push_back(static_cast<char>(c)); break; }\n        return answer;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/SubsequenceUniversalityIndex.hpp
  requiredBy:
  - tests/daily_subsequence_universality_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/SubsequenceUniversalityIndex.hpp
layout: document
title: "\u533A\u9593\u306B\u5168\u7A2E\u985E\u306E\u90E8\u5206\u5217\u304C\u305D\u308D\
  \u3046\u6700\u5927\u9577"
---

## 問題

バイト列と空でないアルファベットに対して、照会区間に、許された記号で作る長さ $K$ の全語が部分列として現れる最大の $K$ を求める。

## API

- `eez::daily::SubsequenceUniversalityIndex(text,alphabet)`：アルファベットの重複は無視し、空なら `std::invalid_argument`。テキストは構築時にコピーする。テキストには集合外のバイトも使える。
- `query(l,r)`：0-indexed 半開区間の最大長。`witness(l,r)`：長さ $K+1$ の、現れない最短語を1つ返す。空区間なら長さ1の語を返す。両照会とも不正な区間は `std::out_of_range`。欠けた語の中で辞書順最小とは限らない。

~~~cpp
#include "daily/string/SubsequenceUniversalityIndex.hpp"
#include <cassert>
int main() {
    const eez::daily::SubsequenceUniversalityIndex index("abxabba", "ab");
    assert(index.query(0, 7) == 3);
    assert(index.witness(0, 7).size() == 4);
}
~~~

## 計算量

テキスト長 $N$、アルファベット入力長 $A$、重複除去後の記号数 $\sigma$ とする。$B=1+\lfloor\log_2(1+N/\sigma)\rfloor$ とおくと、構築は時間 $O(NB+A)$、領域 $O(NB)$。空テキストではアルファベットの走査に $O(A)$ 時間、追加領域は定数。
長さの照会は $O(B)$。証明用の語の出力は $O(K+T)$、$T$ は最後の全種類ブロックより右に残った長さ。$K=T=0$ では定数時間。
