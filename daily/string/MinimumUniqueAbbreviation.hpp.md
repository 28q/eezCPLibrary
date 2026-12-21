---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
    title: tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/MinimumUniqueAbbreviation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumUniqueAbbreviation.hpp
  bundledCode: "#line 2 \"daily/string/MinimumUniqueAbbreviation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MinimumUniqueAbbreviation.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct UniqueAbbreviation\
    \ {\n    std::uint32_t keep_mask;\n    std::string text;\n};\n\n// Decimal omitted-run\
    \ lengths count by digits, literal bytes count by one.\ninline std::optional<UniqueAbbreviation>\
    \ minimum_unique_abbreviation(\n    std::string_view target, std::span<const std::string_view>\
    \ dictionary) {\n    const auto n = target.size();\n    if (n > 22) throw std::length_error(\"\
    unique abbreviation target length exceeds 22\");\n    const auto full = (std::uint32_t{1}\
    \ << n) - 1;\n    std::vector<std::uint32_t> constraints;\n    for (auto word\
    \ : dictionary) if (word.size() == n) {\n        std::uint32_t diff = 0;\n   \
    \     for (std::size_t i = 0; i < n; ++i)\n            if (word[i] != target[i])\
    \ diff |= std::uint32_t{1} << i;\n        if (!diff) return std::nullopt;\n  \
    \      constraints.push_back(diff);\n    }\n    if (constraints.empty()) return\
    \ UniqueAbbreviation{0, n ? std::to_string(n) : std::string{}};\n    std::vector<unsigned\
    \ char> bad(std::size_t(full) + 1);\n    for (auto d : constraints) bad[d] = 1;\n\
    \    for (std::uint32_t step = 1; step <= full; step <<= 1)\n        for (std::uint32_t\
    \ mask = 0; mask <= full; mask += 2 * step)\n            for (std::uint32_t i\
    \ = 0; i < step; ++i) bad[mask + step + i] |= bad[mask + i];\n    std::size_t\
    \ best = std::numeric_limits<std::size_t>::max();\n    std::uint32_t keep = full;\n\
    \    for (std::uint32_t m = 0; m <= full; ++m) if (!bad[full ^ m]) {\n       \
    \ std::size_t cost = 0, run = 0;\n        for (std::size_t i = 0; i < n; ++i)\n\
    \            if (m >> i & 1) {\n                cost += 1 + (run != 0) + (run\
    \ >= 10);\n                run = 0;\n            } else ++run;\n        cost +=\
    \ (run != 0) + (run >= 10);\n        if (cost < best) { best = cost; keep = m;\
    \ }\n    }\n    std::string text;\n    text.reserve(best);\n    std::size_t run\
    \ = 0;\n    for (std::size_t i = 0; i < n; ++i)\n        if (keep >> i & 1) {\n\
    \            if (run) text += std::to_string(run);\n            text += target[i];\n\
    \            run = 0;\n        } else ++run;\n    if (run) text += std::to_string(run);\n\
    \    return UniqueAbbreviation{keep, std::move(text)};\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumUniqueAbbreviation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/MinimumUniqueAbbreviation.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct UniqueAbbreviation\
    \ {\n    std::uint32_t keep_mask;\n    std::string text;\n};\n\n// Decimal omitted-run\
    \ lengths count by digits, literal bytes count by one.\ninline std::optional<UniqueAbbreviation>\
    \ minimum_unique_abbreviation(\n    std::string_view target, std::span<const std::string_view>\
    \ dictionary) {\n    const auto n = target.size();\n    if (n > 22) throw std::length_error(\"\
    unique abbreviation target length exceeds 22\");\n    const auto full = (std::uint32_t{1}\
    \ << n) - 1;\n    std::vector<std::uint32_t> constraints;\n    for (auto word\
    \ : dictionary) if (word.size() == n) {\n        std::uint32_t diff = 0;\n   \
    \     for (std::size_t i = 0; i < n; ++i)\n            if (word[i] != target[i])\
    \ diff |= std::uint32_t{1} << i;\n        if (!diff) return std::nullopt;\n  \
    \      constraints.push_back(diff);\n    }\n    if (constraints.empty()) return\
    \ UniqueAbbreviation{0, n ? std::to_string(n) : std::string{}};\n    std::vector<unsigned\
    \ char> bad(std::size_t(full) + 1);\n    for (auto d : constraints) bad[d] = 1;\n\
    \    for (std::uint32_t step = 1; step <= full; step <<= 1)\n        for (std::uint32_t\
    \ mask = 0; mask <= full; mask += 2 * step)\n            for (std::uint32_t i\
    \ = 0; i < step; ++i) bad[mask + step + i] |= bad[mask + i];\n    std::size_t\
    \ best = std::numeric_limits<std::size_t>::max();\n    std::uint32_t keep = full;\n\
    \    for (std::uint32_t m = 0; m <= full; ++m) if (!bad[full ^ m]) {\n       \
    \ std::size_t cost = 0, run = 0;\n        for (std::size_t i = 0; i < n; ++i)\n\
    \            if (m >> i & 1) {\n                cost += 1 + (run != 0) + (run\
    \ >= 10);\n                run = 0;\n            } else ++run;\n        cost +=\
    \ (run != 0) + (run >= 10);\n        if (cost < best) { best = cost; keep = m;\
    \ }\n    }\n    std::string text;\n    text.reserve(best);\n    std::size_t run\
    \ = 0;\n    for (std::size_t i = 0; i < n; ++i)\n        if (keep >> i & 1) {\n\
    \            if (run) text += std::to_string(run);\n            text += target[i];\n\
    \            run = 0;\n        } else ++run;\n    if (run) text += std::to_string(run);\n\
    \    return UniqueAbbreviation{keep, std::move(text)};\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/MinimumUniqueAbbreviation.hpp
  requiredBy:
  - tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/MinimumUniqueAbbreviation.hpp
layout: document
title: "\u540C\u3058\u9577\u3055\u306E\u4ED6\u306E\u8A9E\u3068\u533A\u5225\u3067\u304D\
  \u308B\u6700\u77ED\u7565\u8A18"
---

## 問題

対象語と辞書に対して、文字を一部残し、連続して省略する区間を十進の長さで置き換える。
同じ長さの辞書語のうち、残した全位置で一致するものがない最短の略記を求める。

## API

- `eez::daily::minimum_unique_abbreviation(target,dictionary)`：最短の略記、または区別不能なら `nullopt`。対象語と辞書語は `string_view` バイト列、対象の長さが22バイトを超えると `std::length_error`。同一の対象語が辞書にあれば区別不能。
- 結果の `text` は略記、`keep_mask` の下位から第 $i$ ビットは、元の第 $i$ バイトを残すかを表す。同じ長さなら数値として最小のマスク。元の語に数字がある場合も区別条件はマスクで定義する。
- 長さが異なる辞書語は比較の対象外。同じ長さの辞書語がなければ、対象の長さの十進表記だけを返す（空の対象なら空文字列）。
  略記の長さは出力バイト数。省略区間の長さが10以上なら、十進の桁数に応じて2バイト分を数える。

~~~cpp
#include "daily/string/MinimumUniqueAbbreviation.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view d[]{"blade"};
    const auto r = eez::daily::minimum_unique_abbreviation("apple", d);
    assert(r && r->text == "a4" && r->keep_mask == 1);
}
~~~

## 計算量

対象長 $N$、辞書語数 $D$ に対して、時間 $O(D(N+1)+(N+1)2^N)$、追加空間 $O(D+2^N)$。
同じ長さの辞書語との相違位置をマスクにし、部分集合の累積で区別不能な候補を判定する。
