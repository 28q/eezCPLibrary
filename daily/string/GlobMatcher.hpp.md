---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_edits_and_ladders.cpp
    title: tests/daily_text_edits_and_ladders.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/GlobMatcher.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/GlobMatcher.hpp
  bundledCode: "#line 2 \"daily/string/GlobMatcher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/GlobMatcher.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass GlobMatcher {\n    using U = std::uint64_t;\n    std::vector<U> star_,\
    \ any_;\n    std::array<std::vector<U>, 256> literal_;\n    std::size_t m_;\n\
    \    void close(std::vector<U>& state) const {\n        U carry = 0;\n       \
    \ // No adjacent stars, so one epsilon step suffices.\n        for (std::size_t\
    \ w = 0; w < state.size(); ++w) {\n            const U take = state[w] & star_[w];\n\
    \            state[w] |= (take << 1) | carry;\n            carry = take >> 63;\n\
    \        }\n    }\n    template<class Visit>\n    void scan(std::string_view text,\
    \ Visit visit) const {\n        std::vector<U> state(star_.size()), next(state.size());\n\
    \        state[0] = 1;\n        close(state);\n        const auto accept = [&]\
    \ { return bool((state[m_ / 64] >> (m_ % 64)) & 1); };\n        visit(0, accept());\n\
    \        std::size_t len = 0;\n        for (unsigned char c : text) {\n      \
    \      U carry = 0;\n            const auto& literal = literal_[c];\n        \
    \    for (std::size_t w = 0; w < state.size(); ++w) {\n                const U\
    \ x = state[w] & (any_[w] | (literal.empty() ? 0 : literal[w]));\n           \
    \     next[w] = (state[w] & star_[w]) | (x << 1) | carry;\n                carry\
    \ = x >> 63;\n            }\n            close(next);\n            state.swap(next);\n\
    \            visit(++len, accept());\n        }\n    }\npublic:\n    // ? matches\
    \ one byte, * any byte sequence, backslash quotes one byte.\n    explicit GlobMatcher(std::string_view\
    \ pattern) {\n        enum Kind { literal, one, many };\n        std::vector<std::pair<Kind,\
    \ unsigned char>> tokens;\n        for (std::size_t i = 0; i < pattern.size();\
    \ ++i) {\n            const auto c = static_cast<unsigned char>(pattern[i]);\n\
    \            if (c == '\\\\') {\n                if (++i == pattern.size()) throw\
    \ std::invalid_argument(\"dangling glob escape\");\n                tokens.emplace_back(literal,\
    \ static_cast<unsigned char>(pattern[i]));\n            } else if (c == '?') tokens.emplace_back(one,\
    \ c);\n            else if (c == '*') {\n                if (tokens.empty() ||\
    \ tokens.back().first != many) tokens.emplace_back(many, c);\n            } else\
    \ tokens.emplace_back(literal, c);\n        }\n        m_ = tokens.size();\n \
    \       const auto words = m_ / 64 + 1;\n        star_.resize(words);\n      \
    \  any_.resize(words);\n        for (std::size_t i = 0; i < m_; ++i) {\n     \
    \       const auto [kind, c] = tokens[i];\n            auto& mask = kind == many\
    \ ? star_ : kind == one ? any_ : literal_[c];\n            if (mask.empty()) mask.resize(words);\n\
    \            mask[i / 64] |= U{1} << (i % 64);\n        }\n    }\n    bool matches(std::string_view\
    \ text) const {\n        bool exact = false;\n        scan(text, [&](std::size_t,\
    \ bool matched) { exact = matched; });\n        return exact;\n    }\n    std::vector<std::size_t>\
    \ prefix_lengths(std::string_view text) const {\n        std::vector<std::size_t>\
    \ result;\n        scan(text, [&](std::size_t i, bool matched) { if (matched)\
    \ result.push_back(i); });\n        return result;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/GlobMatcher.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/GlobMatcher.hpp.html\n#include\
    \ <array>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include\
    \ <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass GlobMatcher {\n    using U = std::uint64_t;\n    std::vector<U> star_,\
    \ any_;\n    std::array<std::vector<U>, 256> literal_;\n    std::size_t m_;\n\
    \    void close(std::vector<U>& state) const {\n        U carry = 0;\n       \
    \ // No adjacent stars, so one epsilon step suffices.\n        for (std::size_t\
    \ w = 0; w < state.size(); ++w) {\n            const U take = state[w] & star_[w];\n\
    \            state[w] |= (take << 1) | carry;\n            carry = take >> 63;\n\
    \        }\n    }\n    template<class Visit>\n    void scan(std::string_view text,\
    \ Visit visit) const {\n        std::vector<U> state(star_.size()), next(state.size());\n\
    \        state[0] = 1;\n        close(state);\n        const auto accept = [&]\
    \ { return bool((state[m_ / 64] >> (m_ % 64)) & 1); };\n        visit(0, accept());\n\
    \        std::size_t len = 0;\n        for (unsigned char c : text) {\n      \
    \      U carry = 0;\n            const auto& literal = literal_[c];\n        \
    \    for (std::size_t w = 0; w < state.size(); ++w) {\n                const U\
    \ x = state[w] & (any_[w] | (literal.empty() ? 0 : literal[w]));\n           \
    \     next[w] = (state[w] & star_[w]) | (x << 1) | carry;\n                carry\
    \ = x >> 63;\n            }\n            close(next);\n            state.swap(next);\n\
    \            visit(++len, accept());\n        }\n    }\npublic:\n    // ? matches\
    \ one byte, * any byte sequence, backslash quotes one byte.\n    explicit GlobMatcher(std::string_view\
    \ pattern) {\n        enum Kind { literal, one, many };\n        std::vector<std::pair<Kind,\
    \ unsigned char>> tokens;\n        for (std::size_t i = 0; i < pattern.size();\
    \ ++i) {\n            const auto c = static_cast<unsigned char>(pattern[i]);\n\
    \            if (c == '\\\\') {\n                if (++i == pattern.size()) throw\
    \ std::invalid_argument(\"dangling glob escape\");\n                tokens.emplace_back(literal,\
    \ static_cast<unsigned char>(pattern[i]));\n            } else if (c == '?') tokens.emplace_back(one,\
    \ c);\n            else if (c == '*') {\n                if (tokens.empty() ||\
    \ tokens.back().first != many) tokens.emplace_back(many, c);\n            } else\
    \ tokens.emplace_back(literal, c);\n        }\n        m_ = tokens.size();\n \
    \       const auto words = m_ / 64 + 1;\n        star_.resize(words);\n      \
    \  any_.resize(words);\n        for (std::size_t i = 0; i < m_; ++i) {\n     \
    \       const auto [kind, c] = tokens[i];\n            auto& mask = kind == many\
    \ ? star_ : kind == one ? any_ : literal_[c];\n            if (mask.empty()) mask.resize(words);\n\
    \            mask[i / 64] |= U{1} << (i % 64);\n        }\n    }\n    bool matches(std::string_view\
    \ text) const {\n        bool exact = false;\n        scan(text, [&](std::size_t,\
    \ bool matched) { exact = matched; });\n        return exact;\n    }\n    std::vector<std::size_t>\
    \ prefix_lengths(std::string_view text) const {\n        std::vector<std::size_t>\
    \ result;\n        scan(text, [&](std::size_t i, bool matched) { if (matched)\
    \ result.push_back(i); });\n        return result;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/GlobMatcher.hpp
  requiredBy:
  - tests/daily_text_edits_and_ladders.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/GlobMatcher.hpp
layout: document
title: "\u4EFB\u610F\u9577\u306E\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u3092\u542B\
  \u3080glob\u7167\u5408"
---

## 問題

固定globパターンとバイト列に対して、列全体がパターンと一致するか、一致する接頭辞の長さは何かを求める。
`?` は1バイト、`*` は空を含む任意長の列に一致する。

## API

- `eez::daily::GlobMatcher(pattern)`：パターンを前処理する。バックスラッシュの直後の1バイトはリテラルとなる。末尾の単独バックスラッシュは `std::invalid_argument`。
- `matches(text)`：全体一致を判定。 `prefix_lengths(text)`：一致する接頭辞の長さを昇順で返す。テキスト全体を消費する照合なので、途中に現れる部分文字列は探索しない。
  空接頭辞も対象。空パターンは空接頭辞だけに一致する。
- バイト単位の比較。特別な文字クラス・ファイルシステム上の区切り・改行除外は定義しない。

~~~cpp
#include "daily/string/GlobMatcher.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::GlobMatcher glob(R"(a*\?b)");
    assert(glob.matches("abc?b"));
    assert((glob.prefix_lengths("a?b?b") == std::vector<std::size_t>{3, 5}));
}
~~~

## 計算量

元のパターン長 $M$、隣接スターをまとめたトークン数 $P$、リテラルの種類数 $D$、
$W=\lfloor P/64\rfloor+1$ とする。構築時間 $O(M+(D+1)W)$、格納空間 $O((D+1)W)$ ワード。
非空の照会では長さ $N$ に対して時間 $O(NW)$、空の照会では準備だけで $O(W)$、出力を除く追加空間 $O(W)$。
