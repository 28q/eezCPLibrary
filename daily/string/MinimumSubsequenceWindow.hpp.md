---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_selection.cpp
    title: tests/daily_text_selection.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/MinimumSubsequenceWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumSubsequenceWindow.hpp
  bundledCode: "#line 2 \"daily/string/MinimumSubsequenceWindow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MinimumSubsequenceWindow.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass MinimumSubsequenceWindow {\n    std::array<std::vector<std::size_t>,\
    \ 256> positions_;\n    std::size_t m_;\npublic:\n    using Interval = std::pair<std::size_t,\
    \ std::size_t>;\n    explicit MinimumSubsequenceWindow(std::string_view pattern)\
    \ : m_(pattern.size()) {\n        for (std::size_t i = m_; i > 0; --i)\n     \
    \       positions_[static_cast<unsigned char>(pattern[i - 1])].push_back(i - 1);\n\
    \    }\n    // Shortest containing window, ties by smallest left endpoint; half-open.\n\
    \    std::optional<Interval> query(std::string_view text) const {\n        if\
    \ (!m_) return Interval{0, 0};\n        if (text.size() < m_) return std::nullopt;\n\
    \        constexpr auto missing = std::numeric_limits<std::size_t>::max();\n \
    \       std::vector<std::size_t> start(m_, missing);\n        std::optional<Interval>\
    \ best;\n        for (std::size_t i = 0; i < text.size(); ++i) {\n           \
    \ for (const auto j : positions_[static_cast<unsigned char>(text[i])]) {\n   \
    \             if (j && start[j - 1] == missing) continue;\n                start[j]\
    \ = j ? start[j - 1] : i;\n                if (j + 1 != m_) continue;\n      \
    \          const auto l = start[j], r = i + 1;\n                if (r - l == m_)\
    \ return Interval{l, r};\n                if (!best || r - l < best->second -\
    \ best->first ||\n                    (r - l == best->second - best->first &&\
    \ l < best->first))\n                    best = {l, r};\n            }\n     \
    \   }\n        return best;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumSubsequenceWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/MinimumSubsequenceWindow.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass MinimumSubsequenceWindow {\n    std::array<std::vector<std::size_t>,\
    \ 256> positions_;\n    std::size_t m_;\npublic:\n    using Interval = std::pair<std::size_t,\
    \ std::size_t>;\n    explicit MinimumSubsequenceWindow(std::string_view pattern)\
    \ : m_(pattern.size()) {\n        for (std::size_t i = m_; i > 0; --i)\n     \
    \       positions_[static_cast<unsigned char>(pattern[i - 1])].push_back(i - 1);\n\
    \    }\n    // Shortest containing window, ties by smallest left endpoint; half-open.\n\
    \    std::optional<Interval> query(std::string_view text) const {\n        if\
    \ (!m_) return Interval{0, 0};\n        if (text.size() < m_) return std::nullopt;\n\
    \        constexpr auto missing = std::numeric_limits<std::size_t>::max();\n \
    \       std::vector<std::size_t> start(m_, missing);\n        std::optional<Interval>\
    \ best;\n        for (std::size_t i = 0; i < text.size(); ++i) {\n           \
    \ for (const auto j : positions_[static_cast<unsigned char>(text[i])]) {\n   \
    \             if (j && start[j - 1] == missing) continue;\n                start[j]\
    \ = j ? start[j - 1] : i;\n                if (j + 1 != m_) continue;\n      \
    \          const auto l = start[j], r = i + 1;\n                if (r - l == m_)\
    \ return Interval{l, r};\n                if (!best || r - l < best->second -\
    \ best->first ||\n                    (r - l == best->second - best->first &&\
    \ l < best->first))\n                    best = {l, r};\n            }\n     \
    \   }\n        return best;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/MinimumSubsequenceWindow.hpp
  requiredBy:
  - tests/daily_text_selection.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/MinimumSubsequenceWindow.hpp
layout: document
title: "\u30D1\u30BF\u30FC\u30F3\u3092\u90E8\u5206\u5217\u3068\u3057\u3066\u542B\u3080\
  \u6700\u77ED\u533A\u9593"
---

## 問題

パターン $P$ とテキスト $S$ に対して、$P$ が部分列として含まれる $S$ の連続区間のうち、最短のものを求める。
同じ長さなら左端が最も小さいものを返す。

## API

- `eez::daily::MinimumSubsequenceWindow(p)`：`std::string_view` のバイト列パターンを前処理する。元のパターンは保持しない。
- `query(s)`：`std::string_view` のテキストに対して、0始まり半開区間を `std::optional<Interval>` で返す。`Interval` は `std::pair<std::size_t,std::size_t>`。存在しなければ `std::nullopt`。空パターンでは $[0,0)$。
- パターン中の相異なる位置でも、同じバイトならそれぞれ別の一致候補として処理する。テキスト内でパターンを構成する位置は連続でなくてよい。一致した各位置は返さず、答えの区間だけを返す。NUL を含む入力は正しい長さを持つビューで渡す。

~~~cpp
#include "daily/string/MinimumSubsequenceWindow.hpp"
#include <cassert>
int main() {
    const eez::daily::MinimumSubsequenceWindow index("bde");
    const auto p = index.query("abcdebdde");
    assert(p && p->first == 1 && p->second == 5);
}
~~~

## 計算量

パターン長 $M$ に対し構築と格納空間 $O(M)$（空なら定数）。
テキスト長 $N$、$S_i=P_j$ となる位置対の総数 $C$ に対して照会時間 $O(N+M+C)$、作業領域 $O(M)$。空パターンまたは $N<M$ の場合は定数時間で返る。
