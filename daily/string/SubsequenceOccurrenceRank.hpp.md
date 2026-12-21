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
    - https://28q.github.io/eezCPLibrary/daily/string/SubsequenceOccurrenceRank.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubsequenceOccurrenceRank.hpp
  bundledCode: "#line 2 \"daily/string/SubsequenceOccurrenceRank.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SubsequenceOccurrenceRank.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass SubsequenceOccurrenceRank\
    \ {\npublic:\n    struct Count {\n        std::uint64_t value = 0;\n        bool\
    \ overflow = false;\n        friend bool operator==(Count, Count) = default;\n\
    \    };\nprivate:\n    static Count add(Count a, Count b) {\n        constexpr\
    \ auto max = std::numeric_limits<std::uint64_t>::max();\n        if (a.overflow\
    \ || b.overflow || b.value > max - a.value) return {max, true};\n        return\
    \ {a.value + b.value, false};\n    }\n    std::string text_, pattern_;\n    std::vector<Count>\
    \ ways_;\n    const Count& at(std::size_t i, std::size_t j) const { return ways_[i\
    \ * (pattern_.size() + 1) + j]; }\npublic:\n    SubsequenceOccurrenceRank(std::string_view\
    \ text, std::string_view pattern)\n        : text_(text), pattern_(pattern) {\n\
    \        const auto n = text_.size(), m = pattern_.size();\n        if (n + 1\
    \ > ways_.max_size() / (m + 1))\n            throw std::length_error(\"subsequence\
    \ rank table too large\");\n        ways_.resize((n + 1) * (m + 1));\n       \
    \ for (std::size_t i = n + 1; i-- > 0;) {\n            ways_[i * (m + 1) + m]\
    \ = {1, false};\n            if (i == n) continue;\n            for (std::size_t\
    \ j = m; j-- > 0;) {\n                auto x = at(i + 1, j);\n               \
    \ if (text_[i] == pattern_[j]) x = add(x, at(i + 1, j + 1));\n               \
    \ ways_[i * (m + 1) + j] = x;\n            }\n        }\n    }\n    Count count_suffix(std::size_t\
    \ text_start = 0, std::size_t pattern_start = 0) const {\n        if (text_start\
    \ > text_.size() || pattern_start > pattern_.size())\n            throw std::out_of_range(\"\
    subsequence suffix range\");\n        return at(text_start, pattern_start);\n\
    \    }\n    std::optional<std::vector<std::size_t>> kth(std::uint64_t rank) const\
    \ {\n        const auto n = text_.size(), m = pattern_.size();\n        const\
    \ auto c = at(0, 0);\n        if (!c.overflow && rank >= c.value) return std::nullopt;\n\
    \        std::vector<std::size_t> result;\n        result.reserve(m);\n      \
    \  for (std::size_t i = 0, j = 0; i < n && j < m; ++i) if (text_[i] == pattern_[j])\
    \ {\n            const auto go = at(i + 1, j + 1);\n            if (go.overflow\
    \ || rank < go.value) { result.push_back(i); ++j; }\n            else rank -=\
    \ go.value;\n        }\n        return result;\n    }\n    std::optional<Count>\
    \ rank(std::span<const std::size_t> positions) const {\n        if (positions.size()\
    \ != pattern_.size()) return std::nullopt;\n        Count out;\n        for (std::size_t\
    \ i = 0, j = 0; j < positions.size(); ++j) {\n            const auto end = positions[j];\n\
    \            if (end < i || end >= text_.size() || text_[end] != pattern_[j])\
    \ return std::nullopt;\n            for (; i < end; ++i) if (text_[i] == pattern_[j])\
    \ out = add(out, at(i + 1, j + 1));\n            ++i;\n        }\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubsequenceOccurrenceRank.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/SubsequenceOccurrenceRank.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass SubsequenceOccurrenceRank\
    \ {\npublic:\n    struct Count {\n        std::uint64_t value = 0;\n        bool\
    \ overflow = false;\n        friend bool operator==(Count, Count) = default;\n\
    \    };\nprivate:\n    static Count add(Count a, Count b) {\n        constexpr\
    \ auto max = std::numeric_limits<std::uint64_t>::max();\n        if (a.overflow\
    \ || b.overflow || b.value > max - a.value) return {max, true};\n        return\
    \ {a.value + b.value, false};\n    }\n    std::string text_, pattern_;\n    std::vector<Count>\
    \ ways_;\n    const Count& at(std::size_t i, std::size_t j) const { return ways_[i\
    \ * (pattern_.size() + 1) + j]; }\npublic:\n    SubsequenceOccurrenceRank(std::string_view\
    \ text, std::string_view pattern)\n        : text_(text), pattern_(pattern) {\n\
    \        const auto n = text_.size(), m = pattern_.size();\n        if (n + 1\
    \ > ways_.max_size() / (m + 1))\n            throw std::length_error(\"subsequence\
    \ rank table too large\");\n        ways_.resize((n + 1) * (m + 1));\n       \
    \ for (std::size_t i = n + 1; i-- > 0;) {\n            ways_[i * (m + 1) + m]\
    \ = {1, false};\n            if (i == n) continue;\n            for (std::size_t\
    \ j = m; j-- > 0;) {\n                auto x = at(i + 1, j);\n               \
    \ if (text_[i] == pattern_[j]) x = add(x, at(i + 1, j + 1));\n               \
    \ ways_[i * (m + 1) + j] = x;\n            }\n        }\n    }\n    Count count_suffix(std::size_t\
    \ text_start = 0, std::size_t pattern_start = 0) const {\n        if (text_start\
    \ > text_.size() || pattern_start > pattern_.size())\n            throw std::out_of_range(\"\
    subsequence suffix range\");\n        return at(text_start, pattern_start);\n\
    \    }\n    std::optional<std::vector<std::size_t>> kth(std::uint64_t rank) const\
    \ {\n        const auto n = text_.size(), m = pattern_.size();\n        const\
    \ auto c = at(0, 0);\n        if (!c.overflow && rank >= c.value) return std::nullopt;\n\
    \        std::vector<std::size_t> result;\n        result.reserve(m);\n      \
    \  for (std::size_t i = 0, j = 0; i < n && j < m; ++i) if (text_[i] == pattern_[j])\
    \ {\n            const auto go = at(i + 1, j + 1);\n            if (go.overflow\
    \ || rank < go.value) { result.push_back(i); ++j; }\n            else rank -=\
    \ go.value;\n        }\n        return result;\n    }\n    std::optional<Count>\
    \ rank(std::span<const std::size_t> positions) const {\n        if (positions.size()\
    \ != pattern_.size()) return std::nullopt;\n        Count out;\n        for (std::size_t\
    \ i = 0, j = 0; j < positions.size(); ++j) {\n            const auto end = positions[j];\n\
    \            if (end < i || end >= text_.size() || text_[end] != pattern_[j])\
    \ return std::nullopt;\n            for (; i < end; ++i) if (text_[i] == pattern_[j])\
    \ out = add(out, at(i + 1, j + 1));\n            ++i;\n        }\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/SubsequenceOccurrenceRank.hpp
  requiredBy:
  - tests/daily_text_edits_and_ladders.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/SubsequenceOccurrenceRank.hpp
layout: document
title: "\u90E8\u5206\u5217\u306E\u57CB\u3081\u8FBC\u307F\u306E\u500B\u6570\u30FB\u8F9E\
  \u66F8\u9806\u9806\u4F4D\u30FB\u9806\u4F4D\u9078\u629E"
---

## 問題

テキスト $S$ に部分列としてパターン $P$ を現す、増加する添字列の個数を求める。添字列を辞書順に並べ、指定した添字列の順位や指定順位の添字列を求める。

## API

- `eez::daily::SubsequenceOccurrenceRank(text,pattern)`：バイト列を前処理する。同じバイト列を選んでも、選んだ位置が異なれば別の埋め込み。
- `count_suffix(i=0,j=0)`：テキストの $i$ 以降にパターンの $j$ 以降を埋め込む個数。末尾位置 $i=N,j=M$ を含めて指定できる。どちらかの位置が末尾を超えると `std::out_of_range`。
- `rank(positions)`：0-indexed 添字列の0始まり順位。不正な埋め込みなら `nullopt`。 `kth(k)`：順位 $k$ の添字列、範囲外なら `nullopt`。
- 個数と順位は `value` に64ビットで保持し、真の値が `UINT64_MAX` を厳密に超えると `overflow=true` で飽和。個数が飽和しても、$0$ から `UINT64_MAX` までの順位で `kth` は有効。空パターンの埋め込みは空の添字列1通り。

~~~cpp
#include "daily/string/SubsequenceOccurrenceRank.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::SubsequenceOccurrenceRank index("aaaa", "aa");
    assert(index.count_suffix().value == 6);
    const auto p = index.kth(2);
    assert(p && (*p == std::vector<std::size_t>{0, 3}));
}
~~~

## 計算量

テキスト長 $N$、パターン長 $M$ に対して、両方が非空なら構築時間・空間 $O(NM)$。片方だけが空なら高々長い側に対して線形、両方空なら定数。
個数照会 $O(1)$、順位・順位選択は時間 $O(N+M)$。
