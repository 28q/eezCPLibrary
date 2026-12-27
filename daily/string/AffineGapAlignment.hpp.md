---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/string/LocalAffineAlignment.hpp
    title: "\u30D0\u30A4\u30C8\u5217\u306E\u30A2\u30D5\u30A3\u30F3\u30AE\u30E3\u30C3\
      \u30D7\u5C40\u6240\u30A2\u30E9\u30A4\u30F3\u30E1\u30F3\u30C8"
  - icon: ':warning:'
    path: tests/daily_local_affine_alignment.cpp
    title: tests/daily_local_affine_alignment.cpp
  - icon: ':warning:'
    path: tests/daily_text_toolbox.cpp
    title: tests/daily_text_toolbox.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/AffineGapAlignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/AffineGapAlignment.hpp
  bundledCode: "#line 2 \"daily/string/AffineGapAlignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AffineGapAlignment.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class AlignmentColumn { pair, first_only, second_only\
    \ };\nstruct AffineGapCosts {\n    std::uint64_t mismatch, open, extend;\n};\n\
    struct AffineGapAlignment {\n    std::uint64_t cost;\n    std::vector<AlignmentColumn>\
    \ columns;\n};\n\n// A consecutive gap of length l costs open+(l-1)*extend.\n\
    inline AffineGapAlignment affine_gap_alignment(std::string_view a, std::string_view\
    \ b,\n                                               AffineGapCosts c, bool traceback\
    \ = true) {\n    using U = std::uint64_t;\n    using Row = std::array<U, 3>;\n\
    \    constexpr U inf = std::numeric_limits<U>::max();\n    const std::size_t n\
    \ = a.size(), m = b.size();\n    const U max_cost = std::max({c.mismatch, c.open,\
    \ c.extend});\n    if (n == std::numeric_limits<std::size_t>::max() || m == std::numeric_limits<std::size_t>::max()\
    \ ||\n        (max_cost && (n > (inf - 1) / max_cost || m > (inf - 1) / max_cost\
    \ - n)))\n        throw std::length_error(\"affine alignment length/cost overflow\"\
    );\n    std::vector<unsigned char> table;\n    if (traceback) {\n        if (n\
    \ + 1 > table.max_size() / (m + 1))\n            throw std::length_error(\"affine\
    \ alignment trace too large\");\n        table.resize((n + 1) * (m + 1));\n  \
    \  }\n    const Row unreachable{inf, inf, inf};\n    std::vector<Row> prev(m +\
    \ 1, unreachable), cur = prev;\n    const auto add = [&](U v, U x) { return v\
    \ == inf ? inf : v + x; };\n    for (std::size_t i = 0; i <= n; ++i) {\n     \
    \   for (std::size_t j = 0; j <= m; ++j) {\n            if (!i && !j) {\n    \
    \            cur[0] = {0, inf, inf};\n                continue;\n            }\n\
    \            unsigned char code = 0;\n            for (unsigned state = 0; state\
    \ < 3; ++state) {\n                cur[j][state] = inf;\n                if ((state\
    \ != 2 && !i) || (state != 1 && !j)) continue;\n                const Row& src\
    \ = state == 0 ? prev[j - 1] : state == 1 ? prev[j] : cur[j - 1];\n          \
    \      for (unsigned from = 0; from < 3; ++from) {\n                    const\
    \ U delta = state == 0 ? (a[i - 1] == b[j - 1] ? 0 : c.mismatch)\n           \
    \                                    : from == state ? c.extend : c.open;\n  \
    \                  if (const U x = add(src[from], delta); x < cur[j][state]) {\n\
    \                        cur[j][state] = x;\n                        code = static_cast<unsigned\
    \ char>((code & ~(3u << (2 * state))) | (from << (2 * state)));\n            \
    \        }\n                }\n            }\n            if (traceback) table[i\
    \ * (m + 1) + j] = code;\n        }\n        cur.swap(prev);\n    }\n    const\
    \ auto best = std::min_element(prev[m].begin(), prev[m].end());\n    AffineGapAlignment\
    \ out{*best, {}};\n    if (traceback) {\n        unsigned state = unsigned(best\
    \ - prev[m].begin());\n        for (std::size_t i = n, j = m; i || j;) {\n   \
    \         const auto from = (table[i * (m + 1) + j] >> (2 * state)) & 3u;\n  \
    \          out.columns.push_back(static_cast<AlignmentColumn>(state));\n     \
    \       if (state != 2) --i;\n            if (state != 1) --j;\n            state\
    \ = from;\n        }\n        std::reverse(out.columns.begin(), out.columns.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AffineGapAlignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/AffineGapAlignment.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class AlignmentColumn { pair, first_only, second_only\
    \ };\nstruct AffineGapCosts {\n    std::uint64_t mismatch, open, extend;\n};\n\
    struct AffineGapAlignment {\n    std::uint64_t cost;\n    std::vector<AlignmentColumn>\
    \ columns;\n};\n\n// A consecutive gap of length l costs open+(l-1)*extend.\n\
    inline AffineGapAlignment affine_gap_alignment(std::string_view a, std::string_view\
    \ b,\n                                               AffineGapCosts c, bool traceback\
    \ = true) {\n    using U = std::uint64_t;\n    using Row = std::array<U, 3>;\n\
    \    constexpr U inf = std::numeric_limits<U>::max();\n    const std::size_t n\
    \ = a.size(), m = b.size();\n    const U max_cost = std::max({c.mismatch, c.open,\
    \ c.extend});\n    if (n == std::numeric_limits<std::size_t>::max() || m == std::numeric_limits<std::size_t>::max()\
    \ ||\n        (max_cost && (n > (inf - 1) / max_cost || m > (inf - 1) / max_cost\
    \ - n)))\n        throw std::length_error(\"affine alignment length/cost overflow\"\
    );\n    std::vector<unsigned char> table;\n    if (traceback) {\n        if (n\
    \ + 1 > table.max_size() / (m + 1))\n            throw std::length_error(\"affine\
    \ alignment trace too large\");\n        table.resize((n + 1) * (m + 1));\n  \
    \  }\n    const Row unreachable{inf, inf, inf};\n    std::vector<Row> prev(m +\
    \ 1, unreachable), cur = prev;\n    const auto add = [&](U v, U x) { return v\
    \ == inf ? inf : v + x; };\n    for (std::size_t i = 0; i <= n; ++i) {\n     \
    \   for (std::size_t j = 0; j <= m; ++j) {\n            if (!i && !j) {\n    \
    \            cur[0] = {0, inf, inf};\n                continue;\n            }\n\
    \            unsigned char code = 0;\n            for (unsigned state = 0; state\
    \ < 3; ++state) {\n                cur[j][state] = inf;\n                if ((state\
    \ != 2 && !i) || (state != 1 && !j)) continue;\n                const Row& src\
    \ = state == 0 ? prev[j - 1] : state == 1 ? prev[j] : cur[j - 1];\n          \
    \      for (unsigned from = 0; from < 3; ++from) {\n                    const\
    \ U delta = state == 0 ? (a[i - 1] == b[j - 1] ? 0 : c.mismatch)\n           \
    \                                    : from == state ? c.extend : c.open;\n  \
    \                  if (const U x = add(src[from], delta); x < cur[j][state]) {\n\
    \                        cur[j][state] = x;\n                        code = static_cast<unsigned\
    \ char>((code & ~(3u << (2 * state))) | (from << (2 * state)));\n            \
    \        }\n                }\n            }\n            if (traceback) table[i\
    \ * (m + 1) + j] = code;\n        }\n        cur.swap(prev);\n    }\n    const\
    \ auto best = std::min_element(prev[m].begin(), prev[m].end());\n    AffineGapAlignment\
    \ out{*best, {}};\n    if (traceback) {\n        unsigned state = unsigned(best\
    \ - prev[m].begin());\n        for (std::size_t i = n, j = m; i || j;) {\n   \
    \         const auto from = (table[i * (m + 1) + j] >> (2 * state)) & 3u;\n  \
    \          out.columns.push_back(static_cast<AlignmentColumn>(state));\n     \
    \       if (state != 2) --i;\n            if (state != 1) --j;\n            state\
    \ = from;\n        }\n        std::reverse(out.columns.begin(), out.columns.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/AffineGapAlignment.hpp
  requiredBy:
  - tests/daily_local_affine_alignment.cpp
  - tests/daily_text_toolbox.cpp
  - daily/string/LocalAffineAlignment.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/AffineGapAlignment.hpp
layout: document
title: "\u30A2\u30D5\u30A3\u30F3\u30AE\u30E3\u30C3\u30D7\u8CBB\u7528\u3067\u306E\u5927\
  \u57DF\u30A2\u30E9\u30A4\u30F3\u30E1\u30F3\u30C8"
---

## 問題

2つの文字列を、両方の文字を対応させるか、片方だけの文字を置く列で先頭から末尾まで整列する。
不一致と連続するギャップに費用を課し、最小費用と整列の一例を求める。

## API

名前空間は `eez::daily`。

- `affine_gap_alignment(a,b,{mismatch,open,extend},traceback=true)`：一致は費用 $0$、長さ $L\geq 1$ の同じ側のギャップは $\mathrm{open}+(L-1)\mathrm{extend}$。両入力は `std::string_view`（バイト単位）。`pair` の不一致は `mismatch`。ギャップの側が変わると新しく開く。不一致を置く代わりに、反対側のギャップを直に続けることもできる。
- 結果の `cost` は最小費用。 `columns` の `pair`・`first_only`・`second_only` は、それぞれ消費する入力を表す。 列は先頭からの順序で、`pair` は両方、`first_only` は a のみ、`second_only` は b のみから各1バイトを消費する。`traceback=false` なら `columns` は空で、最小費用は同じ。
- 費用は `uint64_t`。$$(\lvert a\rvert+\lvert b\rvert)\max(\mathrm{mismatch},\mathrm{open},\mathrm{extend})<2^{64}-1$$ を満たさない長さ・費用の組は `std::length_error`。片方だけが空なら、空でない側すべてが連続した1つのギャップになる。

~~~cpp
#include "daily/string/AffineGapAlignment.hpp"
#include <cassert>
int main() {
    const auto out = eez::daily::affine_gap_alignment("ABCD", "AD", {10, 3, 1});
    assert(out.cost == 4 && out.columns.size() == 4);
}
~~~

## 計算量

両方が非空なら、長さ $N,M$ に対して時間 $O(NM)$。
片方だけが空なら長い側に対して線形、両方空なら定数時間。追加空間は復元ありで DP 状態数に比例し、復元なしでは第2入力に対し $O(M)$。
