---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_cover_and_fuzzy.cpp
    title: tests/daily_text_cover_and_fuzzy.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PrefixSuffixPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixSuffixPairs.hpp
  bundledCode: "#line 2 \"daily/string/PrefixSuffixPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixSuffixPairs.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <optional>\n\
    #include <span>\n#include <string_view>\n#include <unordered_map>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct PrefixSuffixPairInfo {\n    std::size_t count\
    \ = 0;\n    std::optional<std::size_t> earliest;\n};\n\ninline std::vector<PrefixSuffixPairInfo>\
    \ prefix_suffix_pairs(std::span<const std::string_view> words) {\n    struct Key\
    \ {\n        std::size_t parent;\n        unsigned pair;\n        bool operator==(const\
    \ Key&) const = default;\n    };\n    struct Hash {\n        std::size_t operator()(Key\
    \ k) const {\n            return std::hash<std::size_t>{}(k.parent) ^\n      \
    \          (std::hash<unsigned>{}(k.pair) + std::size_t(0x9e3779b9u) + (k.parent\
    \ << 6) + (k.parent >> 2));\n        }\n    };\n    std::unordered_map<Key, std::size_t,\
    \ Hash> child;\n    std::vector<PrefixSuffixPairInfo> terminal(1), results;\n\
    \    results.reserve(words.size());\n    for (std::size_t i = 0; i < words.size();\
    \ ++i) {\n        auto one = terminal[0];\n        std::size_t v = 0;\n      \
    \  const auto s = words[i];\n        for (std::size_t j = 0; j < s.size(); ++j)\
    \ {\n            const auto a = static_cast<unsigned char>(s[j]), b = static_cast<unsigned\
    \ char>(s[s.size() - 1 - j]);\n            const auto [it, fresh] = child.try_emplace(Key{v,\
    \ (unsigned(a) << 8) | b}, terminal.size());\n            v = it->second;\n  \
    \          if (fresh) terminal.emplace_back();\n            one.count += terminal[v].count;\n\
    \            if (terminal[v].earliest && (!one.earliest || *terminal[v].earliest\
    \ < *one.earliest))\n                one.earliest = terminal[v].earliest;\n  \
    \      }\n        results.push_back(one);\n        ++terminal[v].count;\n    \
    \    if (!terminal[v].earliest) terminal[v].earliest = i;\n    }\n    return results;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixSuffixPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PrefixSuffixPairs.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <optional>\n\
    #include <span>\n#include <string_view>\n#include <unordered_map>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct PrefixSuffixPairInfo {\n    std::size_t count\
    \ = 0;\n    std::optional<std::size_t> earliest;\n};\n\ninline std::vector<PrefixSuffixPairInfo>\
    \ prefix_suffix_pairs(std::span<const std::string_view> words) {\n    struct Key\
    \ {\n        std::size_t parent;\n        unsigned pair;\n        bool operator==(const\
    \ Key&) const = default;\n    };\n    struct Hash {\n        std::size_t operator()(Key\
    \ k) const {\n            return std::hash<std::size_t>{}(k.parent) ^\n      \
    \          (std::hash<unsigned>{}(k.pair) + std::size_t(0x9e3779b9u) + (k.parent\
    \ << 6) + (k.parent >> 2));\n        }\n    };\n    std::unordered_map<Key, std::size_t,\
    \ Hash> child;\n    std::vector<PrefixSuffixPairInfo> terminal(1), results;\n\
    \    results.reserve(words.size());\n    for (std::size_t i = 0; i < words.size();\
    \ ++i) {\n        auto one = terminal[0];\n        std::size_t v = 0;\n      \
    \  const auto s = words[i];\n        for (std::size_t j = 0; j < s.size(); ++j)\
    \ {\n            const auto a = static_cast<unsigned char>(s[j]), b = static_cast<unsigned\
    \ char>(s[s.size() - 1 - j]);\n            const auto [it, fresh] = child.try_emplace(Key{v,\
    \ (unsigned(a) << 8) | b}, terminal.size());\n            v = it->second;\n  \
    \          if (fresh) terminal.emplace_back();\n            one.count += terminal[v].count;\n\
    \            if (terminal[v].earliest && (!one.earliest || *terminal[v].earliest\
    \ < *one.earliest))\n                one.earliest = terminal[v].earliest;\n  \
    \      }\n        results.push_back(one);\n        ++terminal[v].count;\n    \
    \    if (!terminal[v].earliest) terminal[v].earliest = i;\n    }\n    return results;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/PrefixSuffixPairs.hpp
  requiredBy:
  - tests/daily_text_cover_and_fuzzy.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PrefixSuffixPairs.hpp
layout: document
title: "\u4EE5\u524D\u306E\u8A9E\u304C\u63A5\u982D\u8F9E\u304B\u3064\u63A5\u5C3E\u8F9E\
  \u306B\u306A\u308B\u7D44"
---

## 問題

入力順の語の列に対して、各語の接頭辞でもあり接尾辞でもある以前の語を数え、該当する最初の入力位置も求める。
接頭辞と接尾辞は重なってよい。

## API

- `eez::daily::prefix_suffix_pairs(words)`：バイト列の `span<const string_view>` を渡す。入力順に `PrefixSuffixPairInfo{count,earliest}` を1件ずつ返す。`count` の型は `size_t` で、現位置と後続の語は含めない。
- `earliest` は0始まりで、該当なしなら `nullopt`。同一の全長の語も条件を満たし、重複語は入力位置ごとに数える。空語は任意の語の接頭辞・接尾辞とし、現在の語が空なら以前の空語だけを数える。

~~~cpp
#include "daily/string/PrefixSuffixPairs.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view w[]{"", "a", "aba", "aa", "aba"};
    const auto result = eez::daily::prefix_suffix_pairs(w);
    assert(result[4].count == 3 && result[4].earliest == 0);
}
~~~

## 計算量

語数 $W$、総長 $L$ として、先頭と末尾から同時に読んだ文字対のトライを使う。ハッシュ表を用いるので期待時間 $O(L+W)$。追加空間 $O(L+W)$。各照会で辞書全体を走査するわけではない。
