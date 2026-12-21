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
    - https://28q.github.io/eezCPLibrary/daily/string/LexicographicQuotaSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LexicographicQuotaSubsequence.hpp
  bundledCode: "#line 2 \"daily/string/LexicographicQuotaSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LexicographicQuotaSubsequence.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Choose exactly the requested multiplicities. Symbols with no quota are\
    \ not selected.\n// Repeated quota entries are summed. Result is a list of positions,\
    \ or no solution.\ntemplate<class T, class Compare = std::less<T>>\nstd::optional<std::vector<std::size_t>>\
    \ lexicographic_quota_subsequence(\n    std::span<const T> text, std::span<const\
    \ std::pair<T, std::size_t>> quotas, Compare cmp = {}) {\n    struct Count { std::size_t\
    \ quota = 0, remaining = 0, used = 0; };\n    std::map<T, Count, Compare> counts(cmp);\n\
    \    std::size_t total = 0;\n    for (const auto& [value, k] : quotas) {\n   \
    \     if (k > text.size() - total) return std::nullopt;\n        if (k) counts[value].quota\
    \ += k;\n        total += k;\n    }\n    if (!total) return std::vector<std::size_t>{};\n\
    \    for (const auto& v : text)\n        if (const auto it = counts.find(v); it\
    \ != counts.end()) ++it->second.remaining;\n    for (const auto& [value, x] :\
    \ counts)\n        if (x.remaining < x.quota) return std::nullopt;\n    std::vector<std::pair<typename\
    \ decltype(counts)::iterator, std::size_t>> stack;\n    stack.reserve(total);\n\
    \    for (std::size_t i = 0; i < text.size(); ++i) {\n        const auto it =\
    \ counts.find(text[i]);\n        if (it == counts.end()) continue;\n        auto&\
    \ x = it->second;\n        --x.remaining;\n        if (x.used == x.quota) continue;\n\
    \        while (!stack.empty() && cmp(it->first, stack.back().first->first)) {\n\
    \            auto& y = stack.back().first->second;\n            if (y.used + y.remaining\
    \ <= y.quota) break;\n            --y.used;\n            stack.pop_back();\n \
    \       }\n        ++x.used;\n        stack.emplace_back(it, i);\n    }\n    std::vector<std::size_t>\
    \ out;\n    out.reserve(total);\n    for (const auto& [it, pos] : stack) out.push_back(pos);\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LexicographicQuotaSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LexicographicQuotaSubsequence.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Choose exactly the requested multiplicities. Symbols with no quota are\
    \ not selected.\n// Repeated quota entries are summed. Result is a list of positions,\
    \ or no solution.\ntemplate<class T, class Compare = std::less<T>>\nstd::optional<std::vector<std::size_t>>\
    \ lexicographic_quota_subsequence(\n    std::span<const T> text, std::span<const\
    \ std::pair<T, std::size_t>> quotas, Compare cmp = {}) {\n    struct Count { std::size_t\
    \ quota = 0, remaining = 0, used = 0; };\n    std::map<T, Count, Compare> counts(cmp);\n\
    \    std::size_t total = 0;\n    for (const auto& [value, k] : quotas) {\n   \
    \     if (k > text.size() - total) return std::nullopt;\n        if (k) counts[value].quota\
    \ += k;\n        total += k;\n    }\n    if (!total) return std::vector<std::size_t>{};\n\
    \    for (const auto& v : text)\n        if (const auto it = counts.find(v); it\
    \ != counts.end()) ++it->second.remaining;\n    for (const auto& [value, x] :\
    \ counts)\n        if (x.remaining < x.quota) return std::nullopt;\n    std::vector<std::pair<typename\
    \ decltype(counts)::iterator, std::size_t>> stack;\n    stack.reserve(total);\n\
    \    for (std::size_t i = 0; i < text.size(); ++i) {\n        const auto it =\
    \ counts.find(text[i]);\n        if (it == counts.end()) continue;\n        auto&\
    \ x = it->second;\n        --x.remaining;\n        if (x.used == x.quota) continue;\n\
    \        while (!stack.empty() && cmp(it->first, stack.back().first->first)) {\n\
    \            auto& y = stack.back().first->second;\n            if (y.used + y.remaining\
    \ <= y.quota) break;\n            --y.used;\n            stack.pop_back();\n \
    \       }\n        ++x.used;\n        stack.emplace_back(it, i);\n    }\n    std::vector<std::size_t>\
    \ out;\n    out.reserve(total);\n    for (const auto& [it, pos] : stack) out.push_back(pos);\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/LexicographicQuotaSubsequence.hpp
  requiredBy:
  - tests/daily_text_selection.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LexicographicQuotaSubsequence.hpp
layout: document
title: "\u8A18\u53F7\u3054\u3068\u306E\u9078\u629E\u6570\u3092\u6307\u5B9A\u3057\u305F\
  \u8F9E\u66F8\u9806\u6700\u5C0F\u90E8\u5206\u5217"
---

## 問題

列 $S$ と記号ごとの選択数に対して、各記号をちょうど指定回数だけ含む部分列のうち、辞書順最小のものを求める。
各記号を1回ずつ指定すれば重複を除いた辞書順最小の部分列を求められる。

## API

- `eez::daily::lexicographic_quota_subsequence<T>(text,quotas,cmp)`：`span<const T>` と `span<const pair<T,size_t>>` を渡す。元の0始まりの添字を昇順で返す。構成できなければ `nullopt`。 `cmp` は厳密弱順序、既定は `std::less<T>`。
- 指定は `pair<T,size_t>` の列で渡す。比較で同値の記号を区別せず、同じ記号の指定は足し合わせる。指定されていない記号や、合計指定数が0の記号は選ばない。指定総数が入力長を越えるか、各記号の出現数が不足すれば `nullopt`。
  正の指定がなければ、`nullopt` ではなく空の添字列を返す。

~~~cpp
#include "daily/string/LexicographicQuotaSubsequence.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view s = "cbacdcbc";
    const std::pair<char, std::size_t> counts[] = {
        {'a', 1}, {'b', 1}, {'c', 1}, {'d', 1}
    };
    const auto p = eez::daily::lexicographic_quota_subsequence<char>(s, counts);
    assert(p && (*p == std::vector<std::size_t>{2, 3, 4, 6}));
}
~~~

## 計算量

列の長さ $N$、指定数 $Q$、異なる正の指定記号数 $D$、出力長 $K$ として、
時間 $O((N+Q)\log(D+2))$、追加空間 $O(D+K)$。
