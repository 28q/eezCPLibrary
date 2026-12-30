---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_08.cpp
    title: tests/fixed_string_operations_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/NeighborWordReductions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/NeighborWordReductions.hpp
  bundledCode: "#line 2 \"daily/string/NeighborWordReductions.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/string/NeighborWordReductions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/NeighborWordReductions.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Merge unequal adjacent letters on {a,b,c} to the third one. Return the\
    \ ends of\n// source factors reducing to Q's letters, not a literal sequence of\
    \ merge indices.\ninline std::optional<std::vector<std::size_t>> ternary_neighbor_merge(std::string_view\
    \ p, std::string_view q,\n                                                   \
    \                   std::size_t max_n = 230) {\n    const auto n = p.size(), m\
    \ = q.size();\n    if (p.find_first_not_of(\"abc\") != p.npos || q.find_first_not_of(\"\
    abc\") != q.npos)\n        throw std::invalid_argument(\"ternary alphabet\");\n\
    \    if (m > n || (!m && n))\n        return std::nullopt;\n    if (n > max_n\
    \ || n == std::numeric_limits<std::size_t>::max() ||\n        n + 1 > std::numeric_limits<std::size_t>::max()\
    \ / (n + 1))\n        throw std::length_error(\"ternary DP limit\");\n    const\
    \ auto w = n + 1;\n    std::vector<unsigned char> d(w * w);\n    for (std::size_t\
    \ i = 0; i < n; i++)\n        d[i * w + i + 1] = static_cast<unsigned char>(1u\
    \ << (p[i] - 'a'));\n    unsigned char merge[8][8]{};\n    for (unsigned a = 0;\
    \ a < 8; a++)\n        for (unsigned b = 0; b < 8; b++)\n            for (int\
    \ i = 0; i < 3; i++)\n                for (int j = 0; j < 3; j++)\n          \
    \          if (i != j && (a >> i & 1) && (b >> j & 1))\n                     \
    \   merge[a][b] |= static_cast<unsigned char>(1u << (3 - i - j));\n    for (std::size_t\
    \ len = 2; len <= n; ++len)\n        for (std::size_t l = 0; l + len <= n; l++)\
    \ {\n            auto r = l + len;\n            for (auto k = l + 1; k < r &&\
    \ d[l * w + r] != 7; k++)\n                d[l * w + r] |= merge[d[l * w + k]][d[k\
    \ * w + r]];\n        }\n    std::vector<std::size_t> last((m + 1) * w, w);\n\
    \    last[0] = 0;\n    for (std::size_t j = 0; j < m; j++)\n        for (std::size_t\
    \ l = 0; l < n; l++)\n            if (last[j * w + l] != w) {\n              \
    \  for (auto r = l + 1; r <= n; r++)\n                    if (d[l * w + r] & (1u\
    \ << (q[j] - 'a')))\n                        last[(j + 1) * w + r] = l;\n    \
    \        }\n    if (last[m * w + n] == w)\n        return std::nullopt;\n    std::vector<std::size_t>\
    \ ends(m);\n    auto r = n;\n    for (auto j = m; j; j--) {\n        ends[j -\
    \ 1] = r;\n        r = last[j * w + r];\n    }\n    return ends;\n}\n// Erase\
    \ ADJACENT unequal letters until reaching Q. Return surviving original indices.\n\
    inline std::optional<std::vector<std::size_t>>\nadjacent_unlike_pair_erases(std::string_view\
    \ p, std::string_view q, std::size_t work = 50'000'000) {\n    const auto n =\
    \ p.size(), m = q.size();\n    if (m > n || (n - m) % 2)\n        return std::nullopt;\n\
    \    if (n == std::numeric_limits<std::size_t>::max() || n + 1 > work / (n + 1)\
    \ / (m + 1))\n        throw std::length_error(\"unlike erase work cap\");\n  \
    \  auto w = n + 1;\n    std::vector<bool> good(w * w);\n    for (std::size_t l\
    \ = 0; l <= n; l++) {\n        good[l * w + l] = true;\n        std::array<std::size_t,\
    \ 256> f{};\n        std::size_t hi = 0;\n        for (auto r = l; r < n; ++r)\
    \ {\n            hi = std::max(hi, ++f[static_cast<unsigned char>(p[r])]);\n \
    \           auto len = r - l + 1;\n            good[l * w + r + 1] = !(len % 2)\
    \ && hi <= len / 2;\n        }\n    }\n    std::vector<std::size_t> parent((m\
    \ + 1) * w, w);\n    parent[0] = 0;\n    for (std::size_t j = 0; j < m; j++)\n\
    \        for (std::size_t l = 0; l < n; l++)\n            if (parent[j * w + l]\
    \ != w)\n                for (auto i = l; i < n; ++i)\n                    if\
    \ (p[i] == q[j] && good[l * w + i])\n                        parent[(j + 1) *\
    \ w + i + 1] = l;\n    std::size_t r = 0;\n    while (r <= n && !(parent[m * w\
    \ + r] != w && good[r * w + n]))\n        ++r;\n    if (r > n)\n        return\
    \ std::nullopt;\n    std::vector<std::size_t> out(m);\n    for (auto j = m; j;\
    \ j--) {\n        out[j - 1] = r - 1;\n        r = parent[j * w + r];\n    }\n\
    \    return out;\n}\nstruct ErosionRounds {\n    std::string remaining;\n    std::vector<std::size_t>\
    \ removed_at;\n};\n// Simultaneously erase every byte with an unequal present\
    \ LEFT OR RIGHT neighbor in each round.\n// Round numbers are 1-based (zero for\
    \ survivors). Endpoints have only the actual neighbor.\ninline ErosionRounds color_boundary_erosion(std::string_view\
    \ p) {\n    const auto n = p.size();\n    ErosionRounds out{{}, std::vector<std::size_t>(n)};\n\
    \    std::vector<std::size_t> l(n), r(n), layer, next, check;\n    for (std::size_t\
    \ i = 0; i < n; i++) {\n        l[i] = i ? i - 1 : n;\n        r[i] = i + 1;\n\
    \    }\n    auto unstable = [&](std::size_t i) {\n        return (l[i] < n &&\
    \ p[l[i]] != p[i]) || (r[i] < n && p[r[i]] != p[i]);\n    };\n    for (std::size_t\
    \ i = 0; i < n; i++)\n        if (unstable(i)) {\n            layer.push_back(i);\n\
    \            out.removed_at[i] = 1;\n        }\n    for (std::size_t step = 1;\
    \ !layer.empty(); ++step) {\n        check.clear();\n        next.clear();\n \
    \       for (auto i : layer) {\n            auto a = l[i], b = r[i];\n       \
    \     if (a < n) {\n                r[a] = b;\n                check.push_back(a);\n\
    \            }\n            if (b < n) {\n                l[b] = a;\n        \
    \        check.push_back(b);\n            }\n        }\n        for (auto i :\
    \ check)\n            if (!out.removed_at[i] && unstable(i)) {\n             \
    \   next.push_back(i);\n                out.removed_at[i] = step + 1;\n      \
    \      }\n        layer.swap(next);\n    }\n    for (std::size_t i = 0; i < n;\
    \ i++)\n        if (!out.removed_at[i])\n            out.remaining += p[i];\n\
    \    return out;\n}\n// Partition a binary string into as few ALTERNATING subsequences\
    \ as possible.\ninline std::optional<std::vector<std::size_t>> alternating_subsequence_tracks(std::string_view\
    \ p) {\n    std::array<std::vector<std::size_t>, 2> end;\n    std::size_t num\
    \ = 0;\n    std::vector<std::size_t> out;\n    for (char c : p) {\n        if\
    \ (c != '0' && c != '1')\n            return std::nullopt;\n        auto bit =\
    \ unsigned(c - '0');\n        std::size_t id;\n        if (end[1 - bit].empty())\n\
    \            id = num++;\n        else {\n            id = end[1 - bit].back();\n\
    \            end[1 - bit].pop_back();\n        }\n        end[bit].push_back(id);\n\
    \        out.push_back(id);\n    }\n    return out;\n}\n// Five Roman-like ranks\
    \ A..E have magnitude 1,10,..10000. A term is negative\n// iff a strictly larger\
    \ rank occurs to its right. Maximize value under at most k substitutions.\ninline\
    \ std::int64_t ranom_substitution_value(std::string_view p, std::size_t k,\n \
    \                                            std::size_t work = 20'000'000) {\n\
    \    using I = std::int64_t;\n    if (p.find_first_not_of(\"ABCDE\") != p.npos)\n\
    \        throw std::invalid_argument(\"not A..E\");\n    if (p.empty())\n    \
    \    return 0;\n    k = std::min(k, p.size());\n    if (p.size() > std::uint64_t(std::numeric_limits<I>::max()\
    \ / 10000) || k + 1 > work / p.size())\n        throw std::length_error(\"Ranom\
    \ DP cap\");\n    constexpr std::array<I, 5> value{1, 10, 100, 1000, 10000};\n\
    \    const auto neg = std::numeric_limits<I>::min();\n    std::vector<std::array<I,\
    \ 6>> d(k + 1), nx = d;\n    for (auto &a : d)\n        a.fill(neg);\n    d[0][5]\
    \ = 0;\n    for (auto i = p.size(); i--;) {\n        for (auto &a : nx)\n    \
    \        a.fill(neg);\n        for (std::size_t t = 0; t <= k; t++)\n        \
    \    for (int high = 0; high < 6; high++) {\n                if (d[t][high] ==\
    \ neg)\n                    continue;\n                for (int c = 0; c < 5;\
    \ c++) {\n                    auto next = t + std::size_t(c != p[i] - 'A');\n\
    \                    if (next > k)\n                        continue;\n      \
    \              auto h = high == 5 ? c : std::max(c, high);\n                 \
    \   auto &ans = nx[next][h];\n                    ans = std::max(ans, d[t][high]\
    \ + (high != 5 && c < high ? -value[c] : value[c]));\n                }\n    \
    \        }\n        d.swap(nx);\n    }\n    I ans = neg;\n    for (const auto\
    \ &a : d)\n        ans = std::max(ans, *std::max_element(a.begin(), a.end()));\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/NeighborWordReductions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/NeighborWordReductions.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Merge unequal adjacent letters on {a,b,c} to the third one. Return the\
    \ ends of\n// source factors reducing to Q's letters, not a literal sequence of\
    \ merge indices.\ninline std::optional<std::vector<std::size_t>> ternary_neighbor_merge(std::string_view\
    \ p, std::string_view q,\n                                                   \
    \                   std::size_t max_n = 230) {\n    const auto n = p.size(), m\
    \ = q.size();\n    if (p.find_first_not_of(\"abc\") != p.npos || q.find_first_not_of(\"\
    abc\") != q.npos)\n        throw std::invalid_argument(\"ternary alphabet\");\n\
    \    if (m > n || (!m && n))\n        return std::nullopt;\n    if (n > max_n\
    \ || n == std::numeric_limits<std::size_t>::max() ||\n        n + 1 > std::numeric_limits<std::size_t>::max()\
    \ / (n + 1))\n        throw std::length_error(\"ternary DP limit\");\n    const\
    \ auto w = n + 1;\n    std::vector<unsigned char> d(w * w);\n    for (std::size_t\
    \ i = 0; i < n; i++)\n        d[i * w + i + 1] = static_cast<unsigned char>(1u\
    \ << (p[i] - 'a'));\n    unsigned char merge[8][8]{};\n    for (unsigned a = 0;\
    \ a < 8; a++)\n        for (unsigned b = 0; b < 8; b++)\n            for (int\
    \ i = 0; i < 3; i++)\n                for (int j = 0; j < 3; j++)\n          \
    \          if (i != j && (a >> i & 1) && (b >> j & 1))\n                     \
    \   merge[a][b] |= static_cast<unsigned char>(1u << (3 - i - j));\n    for (std::size_t\
    \ len = 2; len <= n; ++len)\n        for (std::size_t l = 0; l + len <= n; l++)\
    \ {\n            auto r = l + len;\n            for (auto k = l + 1; k < r &&\
    \ d[l * w + r] != 7; k++)\n                d[l * w + r] |= merge[d[l * w + k]][d[k\
    \ * w + r]];\n        }\n    std::vector<std::size_t> last((m + 1) * w, w);\n\
    \    last[0] = 0;\n    for (std::size_t j = 0; j < m; j++)\n        for (std::size_t\
    \ l = 0; l < n; l++)\n            if (last[j * w + l] != w) {\n              \
    \  for (auto r = l + 1; r <= n; r++)\n                    if (d[l * w + r] & (1u\
    \ << (q[j] - 'a')))\n                        last[(j + 1) * w + r] = l;\n    \
    \        }\n    if (last[m * w + n] == w)\n        return std::nullopt;\n    std::vector<std::size_t>\
    \ ends(m);\n    auto r = n;\n    for (auto j = m; j; j--) {\n        ends[j -\
    \ 1] = r;\n        r = last[j * w + r];\n    }\n    return ends;\n}\n// Erase\
    \ ADJACENT unequal letters until reaching Q. Return surviving original indices.\n\
    inline std::optional<std::vector<std::size_t>>\nadjacent_unlike_pair_erases(std::string_view\
    \ p, std::string_view q, std::size_t work = 50'000'000) {\n    const auto n =\
    \ p.size(), m = q.size();\n    if (m > n || (n - m) % 2)\n        return std::nullopt;\n\
    \    if (n == std::numeric_limits<std::size_t>::max() || n + 1 > work / (n + 1)\
    \ / (m + 1))\n        throw std::length_error(\"unlike erase work cap\");\n  \
    \  auto w = n + 1;\n    std::vector<bool> good(w * w);\n    for (std::size_t l\
    \ = 0; l <= n; l++) {\n        good[l * w + l] = true;\n        std::array<std::size_t,\
    \ 256> f{};\n        std::size_t hi = 0;\n        for (auto r = l; r < n; ++r)\
    \ {\n            hi = std::max(hi, ++f[static_cast<unsigned char>(p[r])]);\n \
    \           auto len = r - l + 1;\n            good[l * w + r + 1] = !(len % 2)\
    \ && hi <= len / 2;\n        }\n    }\n    std::vector<std::size_t> parent((m\
    \ + 1) * w, w);\n    parent[0] = 0;\n    for (std::size_t j = 0; j < m; j++)\n\
    \        for (std::size_t l = 0; l < n; l++)\n            if (parent[j * w + l]\
    \ != w)\n                for (auto i = l; i < n; ++i)\n                    if\
    \ (p[i] == q[j] && good[l * w + i])\n                        parent[(j + 1) *\
    \ w + i + 1] = l;\n    std::size_t r = 0;\n    while (r <= n && !(parent[m * w\
    \ + r] != w && good[r * w + n]))\n        ++r;\n    if (r > n)\n        return\
    \ std::nullopt;\n    std::vector<std::size_t> out(m);\n    for (auto j = m; j;\
    \ j--) {\n        out[j - 1] = r - 1;\n        r = parent[j * w + r];\n    }\n\
    \    return out;\n}\nstruct ErosionRounds {\n    std::string remaining;\n    std::vector<std::size_t>\
    \ removed_at;\n};\n// Simultaneously erase every byte with an unequal present\
    \ LEFT OR RIGHT neighbor in each round.\n// Round numbers are 1-based (zero for\
    \ survivors). Endpoints have only the actual neighbor.\ninline ErosionRounds color_boundary_erosion(std::string_view\
    \ p) {\n    const auto n = p.size();\n    ErosionRounds out{{}, std::vector<std::size_t>(n)};\n\
    \    std::vector<std::size_t> l(n), r(n), layer, next, check;\n    for (std::size_t\
    \ i = 0; i < n; i++) {\n        l[i] = i ? i - 1 : n;\n        r[i] = i + 1;\n\
    \    }\n    auto unstable = [&](std::size_t i) {\n        return (l[i] < n &&\
    \ p[l[i]] != p[i]) || (r[i] < n && p[r[i]] != p[i]);\n    };\n    for (std::size_t\
    \ i = 0; i < n; i++)\n        if (unstable(i)) {\n            layer.push_back(i);\n\
    \            out.removed_at[i] = 1;\n        }\n    for (std::size_t step = 1;\
    \ !layer.empty(); ++step) {\n        check.clear();\n        next.clear();\n \
    \       for (auto i : layer) {\n            auto a = l[i], b = r[i];\n       \
    \     if (a < n) {\n                r[a] = b;\n                check.push_back(a);\n\
    \            }\n            if (b < n) {\n                l[b] = a;\n        \
    \        check.push_back(b);\n            }\n        }\n        for (auto i :\
    \ check)\n            if (!out.removed_at[i] && unstable(i)) {\n             \
    \   next.push_back(i);\n                out.removed_at[i] = step + 1;\n      \
    \      }\n        layer.swap(next);\n    }\n    for (std::size_t i = 0; i < n;\
    \ i++)\n        if (!out.removed_at[i])\n            out.remaining += p[i];\n\
    \    return out;\n}\n// Partition a binary string into as few ALTERNATING subsequences\
    \ as possible.\ninline std::optional<std::vector<std::size_t>> alternating_subsequence_tracks(std::string_view\
    \ p) {\n    std::array<std::vector<std::size_t>, 2> end;\n    std::size_t num\
    \ = 0;\n    std::vector<std::size_t> out;\n    for (char c : p) {\n        if\
    \ (c != '0' && c != '1')\n            return std::nullopt;\n        auto bit =\
    \ unsigned(c - '0');\n        std::size_t id;\n        if (end[1 - bit].empty())\n\
    \            id = num++;\n        else {\n            id = end[1 - bit].back();\n\
    \            end[1 - bit].pop_back();\n        }\n        end[bit].push_back(id);\n\
    \        out.push_back(id);\n    }\n    return out;\n}\n// Five Roman-like ranks\
    \ A..E have magnitude 1,10,..10000. A term is negative\n// iff a strictly larger\
    \ rank occurs to its right. Maximize value under at most k substitutions.\ninline\
    \ std::int64_t ranom_substitution_value(std::string_view p, std::size_t k,\n \
    \                                            std::size_t work = 20'000'000) {\n\
    \    using I = std::int64_t;\n    if (p.find_first_not_of(\"ABCDE\") != p.npos)\n\
    \        throw std::invalid_argument(\"not A..E\");\n    if (p.empty())\n    \
    \    return 0;\n    k = std::min(k, p.size());\n    if (p.size() > std::uint64_t(std::numeric_limits<I>::max()\
    \ / 10000) || k + 1 > work / p.size())\n        throw std::length_error(\"Ranom\
    \ DP cap\");\n    constexpr std::array<I, 5> value{1, 10, 100, 1000, 10000};\n\
    \    const auto neg = std::numeric_limits<I>::min();\n    std::vector<std::array<I,\
    \ 6>> d(k + 1), nx = d;\n    for (auto &a : d)\n        a.fill(neg);\n    d[0][5]\
    \ = 0;\n    for (auto i = p.size(); i--;) {\n        for (auto &a : nx)\n    \
    \        a.fill(neg);\n        for (std::size_t t = 0; t <= k; t++)\n        \
    \    for (int high = 0; high < 6; high++) {\n                if (d[t][high] ==\
    \ neg)\n                    continue;\n                for (int c = 0; c < 5;\
    \ c++) {\n                    auto next = t + std::size_t(c != p[i] - 'A');\n\
    \                    if (next > k)\n                        continue;\n      \
    \              auto h = high == 5 ? c : std::max(c, high);\n                 \
    \   auto &ans = nx[next][h];\n                    ans = std::max(ans, d[t][high]\
    \ + (high != 5 && c < high ? -value[c] : value[c]));\n                }\n    \
    \        }\n        d.swap(nx);\n    }\n    I ans = neg;\n    for (const auto\
    \ &a : d)\n        ans = std::max(ans, *std::max_element(a.begin(), a.end()));\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/NeighborWordReductions.hpp
  requiredBy:
  - tests/fixed_string_operations_08.cpp
  timestamp: '2026-12-25 02:25:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/NeighborWordReductions.hpp
layout: document
title: "\u96A3\u63A5\u7E2E\u7D04\u30FB\u4E00\u6589\u524A\u9664\u30FB\u4EA4\u4E92\u90E8\
  \u5206\u5217\u5206\u5272"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="merge-adjacent-distinct-ternary-to-third"></a>

## 三文字アルファベットの隣接異字2項から第三文字への縮約判定

a,b,c の列 P の隣接する異字2つを、残りの第三の文字に置換できる。Q に到達するか求める。

- **API:** `ternary_neighbor_merge(P,Q,max_n=230)`。不可能は nullopt、文字不正は invalid_argument、一般DP上限超過は length_error。返すのは元ブロックであり個々の融合位置ではない。
- **根拠:** 1つの残存文字の祖先は連続区間。最後の融合で区間を二分することから、区間ごとの可能な1文字を3ビットで計算する。次に Q の文字を順に作る区間分割があるかを調べる。
- **計算量:** 時間 $O(N^3+MN^2)$、領域 $O(N^2+NM)$。

<a id="adjacent-unlike-pair-erasure-to-target"></a>

## 隣接する異字ペアだけを消して目標を残す

P の隣接した異なる2文字を一緒に消し、Q を残せるか判定する。離れた位置の対は直接消せない。

- **API:** `adjacent_unlike_pair_erases(P,Q,work=50000000)`。不能は nullopt、作業量上限超過は length_error。空白部分も全て消去できる埋め込みを返す。
- **根拠:** 長さ2h の区間を全消去できる必要十分条件は最大頻度が h 以下。最大が h ならその文字を含む異字境界を消し、同率2種なら両方を含む境界を消す。全て h 未満なら任意の異字境界でよい。帰納的に条件を維持できる。Q の埋め込みの各隙間にこの条件を課す。
- **計算量:** 時間 $O(N^2(M+1))$、領域 $O(N^2+NM)$。

<a id="parallel-different-neighbor-erosion"></a>

## 左右いずれかの残存隣接文字が異なる全位置の一斉削除

各操作で、左右いずれかの残存隣接位置の文字が自身と異なる全位置を同時に削除する。各元位置の削除時刻と最終安定列を求める。

- **API:** `color_boundary_erosion(P)`。removed_at は1始まりで、生存は0。列端には存在する側の隣人しかいない。
- **根拠:** 現在の隣接を双方向リンクで保持。1ラウンド分を全て外してから、隣接が変わった候補だけを再判定するので、途中の逐次消去を混ぜない。各消去あたり候補は定数個。
- **計算量:** 時間・領域 $O(N)$。

<a id="partition-binary-into-alternating-tracks"></a>

## 二値列を最少本数の交互部分列へ分ける

元の順序を保つ部分列に全位置を割り振り、各部分列内で0と1を交互にする。必要な本数を最小化する。

- **API:** `alternating_subsequence_tracks(P)`。いずれの値から始めてもよい。不正な二値入力は nullopt、空入力は空の割当。
- **根拠:** 次の値と反対で終わる列があればそこへ付け、なければ新しく始める。使える既存列があるのに新設した解も、その2本の以降の割当を交換して再利用する形に直せる。
- **計算量:** 時間・領域 $O(N)$。

<a id="maximize-ranom-notation-by-substitutions"></a>

## 右側に大きい文字があれば符号が負となる重み和の最大化

A..E の重みは1,10,100,1000,10000。右側に自分より大きな文字があれば負、なければ正として和を取る。高々 K 文字の置換で値を最大化する。

- **API:** `ranom_substitution_value(P,K,work=20000000)`。不正な文字は invalid_argument。作業量・総絶対値の安全上限超過は length_error。
- **根拠:** 右から処理すれば、既に決めた接尾辞は最大の文字だけが新しい符号に影響する。変更数と接尾辞最大値ごとに合計を最大化し、元文字を含む5候補を試す。
- **計算量:** 時間 $O(N(K+1))$、領域 $O(K+1)$。

## 使用例

~~~cpp
#include "daily/string/NeighborWordReductions.hpp"
#include <cassert>
int main() {
    { auto w=eez::daily::ternary_neighbor_merge("abc","cc"); assert(w && w->size()==2); }
    { assert(!eez::daily::adjacent_unlike_pair_erases("axb","x"));  }
    { auto w=eez::daily::color_boundary_erosion("aabb"); assert(w.remaining.empty() && w.removed_at[0]==2); }
    { auto w=eez::daily::alternating_subsequence_tracks("00110"); assert(w && *std::max_element(w->begin(),w->end())==1); }
    { assert(eez::daily::ranom_substitution_value("AB",1)==10010); }
}
~~~
