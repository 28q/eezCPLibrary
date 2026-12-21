---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_arithmetic_and_cyclic.cpp
    title: tests/daily_text_arithmetic_and_cyclic.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/BalancedParenthesesRank.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/BalancedParenthesesRank.hpp
  bundledCode: "#line 2 \"daily/string/BalancedParenthesesRank.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BalancedParenthesesRank.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass BalancedParenthesesRank {\n\
    public:\n    struct Count {\n        std::uint64_t value = 0;\n        bool overflow\
    \ = false; // True iff the exact count is strictly larger than UINT64_MAX.\n \
    \       friend bool operator==(Count, Count) = default;\n    };\nprivate:\n  \
    \  std::size_t n_;\n    std::vector<std::vector<Count>> dp_;\n    static Count\
    \ add(Count a, Count b) {\n        constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        if (a.overflow || b.overflow || b.value > max - a.value) return {max,\
    \ true};\n        return {a.value + b.value, false};\n    }\n    std::optional<std::pair<std::size_t,\
    \ std::size_t>> parse(std::string_view p) const {\n        std::size_t o = 0,\
    \ c = 0;\n        for (char v : p)\n            if (v == '(' && o < n_) ++o;\n\
    \            else if (v == ')' && c < o) ++c;\n            else return std::nullopt;\n\
    \        return std::pair{o, c};\n    }\npublic:\n    explicit BalancedParenthesesRank(std::size_t\
    \ pairs) : n_(pairs) {\n        const auto max = std::numeric_limits<std::size_t>::max();\n\
    \        if (n_ > (max - 1) / 2) throw std::length_error(\"bracket sequence too\
    \ large\");\n        // The table is triangular; this additional size bound avoids\
    \ overflow even before allocation.\n        if (n_ + 1 > max / (n_ + 1)) throw\
    \ std::length_error(\"bracket rank table too large\");\n        dp_.resize(n_\
    \ + 1);\n        for (std::size_t o = n_ + 1; o-- > 0;) {\n            auto& row\
    \ = dp_[o];\n            row.resize(o + 1);\n            for (std::size_t c =\
    \ o + 1; c-- > 0;) {\n                if (c == n_) { row[c] = {1, false}; continue;\
    \ }\n                if (o < n_) row[c] = dp_[o + 1][c];\n                if (c\
    \ < o) row[c] = add(row[c], row[c + 1]);\n            }\n        }\n    }\n  \
    \  Count count(std::string_view prefix = {}) const {\n        const auto parsed\
    \ = parse(prefix);\n        return parsed ? dp_[parsed->first][parsed->second]\
    \ : Count{};\n    }\n    std::optional<Count> rank(std::string_view word) const\
    \ {\n        if (word.size() != 2 * n_) return std::nullopt;\n        Count result;\n\
    \        std::size_t o = 0, c = 0;\n        for (char v : word) {\n          \
    \  if (v == '(' && o < n_) ++o;\n            else if (v == ')' && c < o) {\n \
    \               if (o < n_) result = add(result, dp_[o + 1][c]);\n           \
    \     ++c;\n            } else return std::nullopt;\n        }\n        return\
    \ result;\n    }\n    std::optional<std::string> kth(std::uint64_t k, std::string_view\
    \ prefix = {}) const {\n        const auto parsed = parse(prefix);\n        if\
    \ (!parsed) return std::nullopt;\n        auto [o, c] = *parsed;\n        const\
    \ auto cap = dp_[o][c];\n        if (!cap.overflow && k >= cap.value) return std::nullopt;\n\
    \        std::string out(prefix);\n        out.reserve(2 * n_);\n        while\
    \ (c < n_) {\n            const auto left = o < n_ ? dp_[o + 1][c] : Count{};\n\
    \            if (left.overflow || k < left.value) { out.push_back('('); ++o; }\n\
    \            else { k -= left.value; out.push_back(')'); ++c; }\n        }\n \
    \       return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BalancedParenthesesRank.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/BalancedParenthesesRank.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass BalancedParenthesesRank {\n\
    public:\n    struct Count {\n        std::uint64_t value = 0;\n        bool overflow\
    \ = false; // True iff the exact count is strictly larger than UINT64_MAX.\n \
    \       friend bool operator==(Count, Count) = default;\n    };\nprivate:\n  \
    \  std::size_t n_;\n    std::vector<std::vector<Count>> dp_;\n    static Count\
    \ add(Count a, Count b) {\n        constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        if (a.overflow || b.overflow || b.value > max - a.value) return {max,\
    \ true};\n        return {a.value + b.value, false};\n    }\n    std::optional<std::pair<std::size_t,\
    \ std::size_t>> parse(std::string_view p) const {\n        std::size_t o = 0,\
    \ c = 0;\n        for (char v : p)\n            if (v == '(' && o < n_) ++o;\n\
    \            else if (v == ')' && c < o) ++c;\n            else return std::nullopt;\n\
    \        return std::pair{o, c};\n    }\npublic:\n    explicit BalancedParenthesesRank(std::size_t\
    \ pairs) : n_(pairs) {\n        const auto max = std::numeric_limits<std::size_t>::max();\n\
    \        if (n_ > (max - 1) / 2) throw std::length_error(\"bracket sequence too\
    \ large\");\n        // The table is triangular; this additional size bound avoids\
    \ overflow even before allocation.\n        if (n_ + 1 > max / (n_ + 1)) throw\
    \ std::length_error(\"bracket rank table too large\");\n        dp_.resize(n_\
    \ + 1);\n        for (std::size_t o = n_ + 1; o-- > 0;) {\n            auto& row\
    \ = dp_[o];\n            row.resize(o + 1);\n            for (std::size_t c =\
    \ o + 1; c-- > 0;) {\n                if (c == n_) { row[c] = {1, false}; continue;\
    \ }\n                if (o < n_) row[c] = dp_[o + 1][c];\n                if (c\
    \ < o) row[c] = add(row[c], row[c + 1]);\n            }\n        }\n    }\n  \
    \  Count count(std::string_view prefix = {}) const {\n        const auto parsed\
    \ = parse(prefix);\n        return parsed ? dp_[parsed->first][parsed->second]\
    \ : Count{};\n    }\n    std::optional<Count> rank(std::string_view word) const\
    \ {\n        if (word.size() != 2 * n_) return std::nullopt;\n        Count result;\n\
    \        std::size_t o = 0, c = 0;\n        for (char v : word) {\n          \
    \  if (v == '(' && o < n_) ++o;\n            else if (v == ')' && c < o) {\n \
    \               if (o < n_) result = add(result, dp_[o + 1][c]);\n           \
    \     ++c;\n            } else return std::nullopt;\n        }\n        return\
    \ result;\n    }\n    std::optional<std::string> kth(std::uint64_t k, std::string_view\
    \ prefix = {}) const {\n        const auto parsed = parse(prefix);\n        if\
    \ (!parsed) return std::nullopt;\n        auto [o, c] = *parsed;\n        const\
    \ auto cap = dp_[o][c];\n        if (!cap.overflow && k >= cap.value) return std::nullopt;\n\
    \        std::string out(prefix);\n        out.reserve(2 * n_);\n        while\
    \ (c < n_) {\n            const auto left = o < n_ ? dp_[o + 1][c] : Count{};\n\
    \            if (left.overflow || k < left.value) { out.push_back('('); ++o; }\n\
    \            else { k -= left.value; out.push_back(')'); ++c; }\n        }\n \
    \       return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/BalancedParenthesesRank.hpp
  requiredBy:
  - tests/daily_text_arithmetic_and_cyclic.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/BalancedParenthesesRank.hpp
layout: document
title: "\u6B63\u3057\u3044\u62EC\u5F27\u5217\u306E\u88DC\u5B8C\u6570\u30FB\u8F9E\u66F8\
  \u9806\u9806\u4F4D\u30FB\u9806\u4F4D\u9078\u629E"
---

## 問題

括弧の組数 $N$ に対して、正しい括弧列のうち指定の接頭辞を持つ列の個数、指定列の辞書順順位、指定順位にある括弧列を求める。

## API

- `eez::daily::BalancedParenthesesRank(n)`：組数 $N$ を指定する。 `'('` が `')'` より先。
- `count(prefix="")`：接頭辞を補完できる個数。補完できない接頭辞には0を返す。 `rank(word)`：全体での0始まりの順位。正しい長さの括弧列でなければ `nullopt`。
- `kth(k,prefix="")`：その接頭辞を持つ列だけに限り、0始まり順位 $k$ の列を返す。順位が範囲外か、接頭辞を補完できない場合は `nullopt`。$N=0$ では空列だけが順位0を持つ。
- 個数・順位は `value` に64ビット符号なしで返す。数学的な値が `UINT64_MAX` を超える場合だけ `overflow` が真となり、`value` は飽和する。

~~~cpp
#include "daily/string/BalancedParenthesesRank.hpp"
#include <cassert>
int main() {
    const eez::daily::BalancedParenthesesRank index(3);
    assert(index.count("((").value == 3);
    const auto s = index.kth(4);
    assert(s && *s == "()()()" && index.rank(*s)->value == 4);
}
~~~

## 計算量

構築は時間・空間 $O(N^2)$。接頭辞長 $M$ の個数照会は時間 $O(M)$、順位と順位選択は時間 $O(N)$。$N=0$ と空接頭辞の個数照会は定数時間。
