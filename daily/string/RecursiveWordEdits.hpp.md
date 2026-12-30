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
    - https://28q.github.io/eezCPLibrary/daily/string/RecursiveWordEdits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/RecursiveWordEdits.hpp
  bundledCode: "#line 2 \"daily/string/RecursiveWordEdits.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/RecursiveWordEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/RecursiveWordEdits.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\n// Actions 'A': append A, 'B': append B THEN reverse\
    \ the whole current word.\ninline std::optional<std::string> append_ab_and_reverse_plan(std::string_view\
    \ p, std::string_view q,\n                                                   \
    \          std::size_t cells = 12'000'000) {\n    if (p.find_first_not_of(\"AB\"\
    ) != p.npos || q.find_first_not_of(\"AB\") != q.npos)\n        throw std::invalid_argument(\"\
    not an AB word\");\n    const auto n = q.size(), m = p.size();\n    if (m > n)\n\
    \        return std::nullopt;\n    if (p == q)\n        return std::string{};\n\
    \    if (n == std::numeric_limits<std::size_t>::max() || n + 1 > cells / (n +\
    \ 1) / 2)\n        throw std::length_error(\"AB table limit\");\n    const auto\
    \ w = n + 1;\n    std::vector<std::array<char, 2>> d(w * w);\n    for (std::size_t\
    \ l = 0; l + m <= n; l++)\n        for (unsigned rev = 0; rev < 2; rev++) {\n\
    \            bool ok = true;\n            for (std::size_t j = 0; j < m; ++j)\
    \ {\n                if (p[j] != q[rev ? l + m - 1 - j : l + j]) {\n         \
    \           ok = false;\n                    break;\n                }\n     \
    \       }\n            if (ok)\n                d[m * w + l][rev] = '.';\n   \
    \     }\n    for (auto len = m + 1; len <= n; len++)\n        for (std::size_t\
    \ l = 0; l + len <= n; l++)\n            for (unsigned v = 0; v < 2; v++) {\n\
    \                auto r = l + len;\n                char last = q[v ? l : r -\
    \ 1], first = q[v ? r - 1 : l];\n                if (last == 'A' && d[(len - 1)\
    \ * w + l + v][v])\n                    d[len * w + l][v] = 'A';\n           \
    \     else if (first == 'B' && d[(len - 1) * w + l + 1 - v][1 - v])\n        \
    \            d[len * w + l][v] = 'B';\n            }\n    if (!d[n * w][0])\n\
    \        return std::nullopt;\n    std::string out;\n    std::size_t l = 0;\n\
    \    unsigned v = 0;\n    for (auto len = n; len > m; --len) {\n        auto c\
    \ = d[len * w + l][v];\n        out += c;\n        if (c == 'A')\n           \
    \ l += v;\n        else {\n            l += 1 - v;\n            v = 1 - v;\n \
    \       }\n    }\n    std::reverse(out.begin(), out.end());\n    return out;\n\
    }\n// Recursively split into two nonempty parts, optionally exchange them, then\n\
    // apply the same construction inside each; count exchanged internal nodes.\n\
    inline std::optional<std::size_t> minimum_scramble_swaps(std::string_view p, std::string_view\
    \ q,\n                                                         std::size_t max_n\
    \ = 55) {\n    const auto n = p.size();\n    if (n != q.size())\n        return\
    \ std::nullopt;\n    if (p == q)\n        return 0;\n    if (n > max_n || n ==\
    \ std::numeric_limits<std::size_t>::max() ||\n        n + 1 > std::numeric_limits<std::size_t>::max()\
    \ / n / n)\n        throw std::length_error(\"scramble table limit\");\n    const\
    \ auto inf = n + 1;\n    std::vector<std::size_t> d((n + 1) * n * n, inf);\n \
    \   auto at = [&](std::size_t len, std::size_t i, std::size_t j) -> std::size_t\
    \ & {\n        return d[(len * n + i) * n + j];\n    };\n    for (std::size_t\
    \ i = 0; i < n; i++)\n        for (std::size_t j = 0; j < n; j++)\n          \
    \  if (p[i] == q[j])\n                at(1, i, j) = 0;\n    for (std::size_t len\
    \ = 2; len <= n; len++)\n        for (std::size_t i = 0; i <= n - len; i++)\n\
    \            for (std::size_t j = 0; j <= n - len; j++) {\n                auto\
    \ &best = at(len, i, j);\n                for (std::size_t k = 1; k < len && best;\
    \ k++) {\n                    best = std::min({best, at(k, i, j) + at(len - k,\
    \ i + k, j + k),\n                                     1 + at(k, i, j + len -\
    \ k) + at(len - k, i + k, j)});\n                }\n            }\n    if (at(n,\
    \ 0, 0) >= inf)\n        return std::nullopt;\n    return at(n, 0, 0);\n}\nstruct\
    \ GoodWordEdits {\n    std::size_t substitutions;\n    std::string word;\n};\n\
    // Level d: singleton is levels[d]; otherwise one half is all levels[d] and the\
    \ other is good at d+1.\ninline GoodWordEdits good_halves_substitutions(std::string_view\
    \ p,\n                                               std::string_view levels =\
    \ \"abcdefghijklmnopqrstuvwxyz\") {\n    auto n = p.size();\n    if (!std::has_single_bit(n)\
    \ || levels.size() < std::size_t(std::bit_width(n)))\n        throw std::invalid_argument(\"\
    power-of-two length and enough levels required\");\n    std::vector<bool> solid_left(n);\n\
    \    std::string word(p);\n    auto solve = [&](auto &&self, std::size_t u, std::size_t\
    \ l, std::size_t r, unsigned h) -> std::size_t {\n        if (r - l == 1)\n  \
    \          return p[l] != levels[h];\n        auto mid = l + (r - l) / 2;\n  \
    \      auto a = self(self, 2 * u, l, mid, h + 1), b = self(self, 2 * u + 1, mid,\
    \ r, h + 1);\n        auto mismatch = [&](std::size_t l0, std::size_t r0) {\n\
    \            return std::size_t(\n                std::count_if(p.begin() + l0,\
    \ p.begin() + r0, [&](char c) { return c != levels[h]; }));\n        };\n    \
    \    auto left = mismatch(l, mid) + b, right = mismatch(mid, r) + a;\n       \
    \ solid_left[u] = left <= right;\n        return std::min(left, right);\n    };\n\
    \    auto write = [&](auto &&self, std::size_t u, std::size_t l, std::size_t r,\
    \ unsigned h) -> void {\n        if (r - l == 1) {\n            word[l] = levels[h];\n\
    \            return;\n        }\n        auto mid = l + (r - l) / 2;\n       \
    \ if (solid_left[u]) {\n            std::fill(word.begin() + l, word.begin() +\
    \ mid, levels[h]);\n            self(self, 2 * u + 1, mid, r, h + 1);\n      \
    \  } else {\n            self(self, 2 * u, l, mid, h + 1);\n            std::fill(word.begin()\
    \ + mid, word.begin() + r, levels[h]);\n        }\n    };\n    auto cost = solve(solve,\
    \ 1, 0, n, 0);\n    write(write, 1, 0, n, 0);\n    return {cost, std::move(word)};\n\
    }\n// Shortest subsequence of P that is NOT a subsequence of Q. Return original\
    \ P positions.\ninline std::optional<std::vector<std::size_t>>\nshortest_uncommon_selection(std::string_view\
    \ p, std::string_view q, std::size_t cap = 20'000'000) {\n    const auto n = p.size(),\
    \ m = q.size(), lim = std::numeric_limits<std::size_t>::max();\n    if (!n)\n\
    \        return std::nullopt;\n    if (n == lim || m == lim || (n + 1) > cap /\
    \ (m + 1))\n        throw std::length_error(\"uncommon DP limit\");\n    const\
    \ auto w = m + 1, inf = n + 1;\n    std::vector<std::size_t> d((n + 1) * w, inf);\n\
    \    for (auto i = n; i--;) {\n        auto next = m;\n        for (auto j = m\
    \ + 1; j--;) {\n            if (j < m && q[j] == p[i])\n                next =\
    \ j;\n            auto take = next == m ? 1 : std::min(inf, 1 + d[(i + 1) * w\
    \ + next + 1]);\n            d[i * w + j] = std::min(take, d[(i + 1) * w + j]);\n\
    \        }\n    }\n    if (d[0] == inf)\n        return std::nullopt;\n    std::vector<std::size_t>\
    \ out;\n    std::size_t j = 0;\n    for (std::size_t i = 0; i < n; i++)\n    \
    \    if (d[i * w + j] != d[(i + 1) * w + j]) {\n            out.push_back(i);\n\
    \            auto k = q.find(p[i], j);\n            if (k == q.npos)\n       \
    \         break;\n            j = k + 1;\n        }\n    return out;\n}\n// Each\
    \ position may be changed into a new distinct symbol outside the original byte\
    \ alphabet.\n// Minimize changes so equal labels are always farther apart than\
    \ k.\ninline std::vector<std::size_t> fresh_label_spacing(std::string_view p,\
    \ std::size_t k) {\n    std::array<std::size_t, 256> last;\n    last.fill(p.size());\n\
    \    std::vector<std::size_t> changed;\n    for (std::size_t i = 0; i < p.size();\
    \ i++) {\n        auto c = static_cast<unsigned char>(p[i]);\n        if (last[c]\
    \ != p.size() && i - last[c] <= k)\n            changed.push_back(i);\n      \
    \  else\n            last[c] = i;\n    }\n    return changed;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/RecursiveWordEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/RecursiveWordEdits.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\n// Actions 'A': append A, 'B': append B THEN reverse\
    \ the whole current word.\ninline std::optional<std::string> append_ab_and_reverse_plan(std::string_view\
    \ p, std::string_view q,\n                                                   \
    \          std::size_t cells = 12'000'000) {\n    if (p.find_first_not_of(\"AB\"\
    ) != p.npos || q.find_first_not_of(\"AB\") != q.npos)\n        throw std::invalid_argument(\"\
    not an AB word\");\n    const auto n = q.size(), m = p.size();\n    if (m > n)\n\
    \        return std::nullopt;\n    if (p == q)\n        return std::string{};\n\
    \    if (n == std::numeric_limits<std::size_t>::max() || n + 1 > cells / (n +\
    \ 1) / 2)\n        throw std::length_error(\"AB table limit\");\n    const auto\
    \ w = n + 1;\n    std::vector<std::array<char, 2>> d(w * w);\n    for (std::size_t\
    \ l = 0; l + m <= n; l++)\n        for (unsigned rev = 0; rev < 2; rev++) {\n\
    \            bool ok = true;\n            for (std::size_t j = 0; j < m; ++j)\
    \ {\n                if (p[j] != q[rev ? l + m - 1 - j : l + j]) {\n         \
    \           ok = false;\n                    break;\n                }\n     \
    \       }\n            if (ok)\n                d[m * w + l][rev] = '.';\n   \
    \     }\n    for (auto len = m + 1; len <= n; len++)\n        for (std::size_t\
    \ l = 0; l + len <= n; l++)\n            for (unsigned v = 0; v < 2; v++) {\n\
    \                auto r = l + len;\n                char last = q[v ? l : r -\
    \ 1], first = q[v ? r - 1 : l];\n                if (last == 'A' && d[(len - 1)\
    \ * w + l + v][v])\n                    d[len * w + l][v] = 'A';\n           \
    \     else if (first == 'B' && d[(len - 1) * w + l + 1 - v][1 - v])\n        \
    \            d[len * w + l][v] = 'B';\n            }\n    if (!d[n * w][0])\n\
    \        return std::nullopt;\n    std::string out;\n    std::size_t l = 0;\n\
    \    unsigned v = 0;\n    for (auto len = n; len > m; --len) {\n        auto c\
    \ = d[len * w + l][v];\n        out += c;\n        if (c == 'A')\n           \
    \ l += v;\n        else {\n            l += 1 - v;\n            v = 1 - v;\n \
    \       }\n    }\n    std::reverse(out.begin(), out.end());\n    return out;\n\
    }\n// Recursively split into two nonempty parts, optionally exchange them, then\n\
    // apply the same construction inside each; count exchanged internal nodes.\n\
    inline std::optional<std::size_t> minimum_scramble_swaps(std::string_view p, std::string_view\
    \ q,\n                                                         std::size_t max_n\
    \ = 55) {\n    const auto n = p.size();\n    if (n != q.size())\n        return\
    \ std::nullopt;\n    if (p == q)\n        return 0;\n    if (n > max_n || n ==\
    \ std::numeric_limits<std::size_t>::max() ||\n        n + 1 > std::numeric_limits<std::size_t>::max()\
    \ / n / n)\n        throw std::length_error(\"scramble table limit\");\n    const\
    \ auto inf = n + 1;\n    std::vector<std::size_t> d((n + 1) * n * n, inf);\n \
    \   auto at = [&](std::size_t len, std::size_t i, std::size_t j) -> std::size_t\
    \ & {\n        return d[(len * n + i) * n + j];\n    };\n    for (std::size_t\
    \ i = 0; i < n; i++)\n        for (std::size_t j = 0; j < n; j++)\n          \
    \  if (p[i] == q[j])\n                at(1, i, j) = 0;\n    for (std::size_t len\
    \ = 2; len <= n; len++)\n        for (std::size_t i = 0; i <= n - len; i++)\n\
    \            for (std::size_t j = 0; j <= n - len; j++) {\n                auto\
    \ &best = at(len, i, j);\n                for (std::size_t k = 1; k < len && best;\
    \ k++) {\n                    best = std::min({best, at(k, i, j) + at(len - k,\
    \ i + k, j + k),\n                                     1 + at(k, i, j + len -\
    \ k) + at(len - k, i + k, j)});\n                }\n            }\n    if (at(n,\
    \ 0, 0) >= inf)\n        return std::nullopt;\n    return at(n, 0, 0);\n}\nstruct\
    \ GoodWordEdits {\n    std::size_t substitutions;\n    std::string word;\n};\n\
    // Level d: singleton is levels[d]; otherwise one half is all levels[d] and the\
    \ other is good at d+1.\ninline GoodWordEdits good_halves_substitutions(std::string_view\
    \ p,\n                                               std::string_view levels =\
    \ \"abcdefghijklmnopqrstuvwxyz\") {\n    auto n = p.size();\n    if (!std::has_single_bit(n)\
    \ || levels.size() < std::size_t(std::bit_width(n)))\n        throw std::invalid_argument(\"\
    power-of-two length and enough levels required\");\n    std::vector<bool> solid_left(n);\n\
    \    std::string word(p);\n    auto solve = [&](auto &&self, std::size_t u, std::size_t\
    \ l, std::size_t r, unsigned h) -> std::size_t {\n        if (r - l == 1)\n  \
    \          return p[l] != levels[h];\n        auto mid = l + (r - l) / 2;\n  \
    \      auto a = self(self, 2 * u, l, mid, h + 1), b = self(self, 2 * u + 1, mid,\
    \ r, h + 1);\n        auto mismatch = [&](std::size_t l0, std::size_t r0) {\n\
    \            return std::size_t(\n                std::count_if(p.begin() + l0,\
    \ p.begin() + r0, [&](char c) { return c != levels[h]; }));\n        };\n    \
    \    auto left = mismatch(l, mid) + b, right = mismatch(mid, r) + a;\n       \
    \ solid_left[u] = left <= right;\n        return std::min(left, right);\n    };\n\
    \    auto write = [&](auto &&self, std::size_t u, std::size_t l, std::size_t r,\
    \ unsigned h) -> void {\n        if (r - l == 1) {\n            word[l] = levels[h];\n\
    \            return;\n        }\n        auto mid = l + (r - l) / 2;\n       \
    \ if (solid_left[u]) {\n            std::fill(word.begin() + l, word.begin() +\
    \ mid, levels[h]);\n            self(self, 2 * u + 1, mid, r, h + 1);\n      \
    \  } else {\n            self(self, 2 * u, l, mid, h + 1);\n            std::fill(word.begin()\
    \ + mid, word.begin() + r, levels[h]);\n        }\n    };\n    auto cost = solve(solve,\
    \ 1, 0, n, 0);\n    write(write, 1, 0, n, 0);\n    return {cost, std::move(word)};\n\
    }\n// Shortest subsequence of P that is NOT a subsequence of Q. Return original\
    \ P positions.\ninline std::optional<std::vector<std::size_t>>\nshortest_uncommon_selection(std::string_view\
    \ p, std::string_view q, std::size_t cap = 20'000'000) {\n    const auto n = p.size(),\
    \ m = q.size(), lim = std::numeric_limits<std::size_t>::max();\n    if (!n)\n\
    \        return std::nullopt;\n    if (n == lim || m == lim || (n + 1) > cap /\
    \ (m + 1))\n        throw std::length_error(\"uncommon DP limit\");\n    const\
    \ auto w = m + 1, inf = n + 1;\n    std::vector<std::size_t> d((n + 1) * w, inf);\n\
    \    for (auto i = n; i--;) {\n        auto next = m;\n        for (auto j = m\
    \ + 1; j--;) {\n            if (j < m && q[j] == p[i])\n                next =\
    \ j;\n            auto take = next == m ? 1 : std::min(inf, 1 + d[(i + 1) * w\
    \ + next + 1]);\n            d[i * w + j] = std::min(take, d[(i + 1) * w + j]);\n\
    \        }\n    }\n    if (d[0] == inf)\n        return std::nullopt;\n    std::vector<std::size_t>\
    \ out;\n    std::size_t j = 0;\n    for (std::size_t i = 0; i < n; i++)\n    \
    \    if (d[i * w + j] != d[(i + 1) * w + j]) {\n            out.push_back(i);\n\
    \            auto k = q.find(p[i], j);\n            if (k == q.npos)\n       \
    \         break;\n            j = k + 1;\n        }\n    return out;\n}\n// Each\
    \ position may be changed into a new distinct symbol outside the original byte\
    \ alphabet.\n// Minimize changes so equal labels are always farther apart than\
    \ k.\ninline std::vector<std::size_t> fresh_label_spacing(std::string_view p,\
    \ std::size_t k) {\n    std::array<std::size_t, 256> last;\n    last.fill(p.size());\n\
    \    std::vector<std::size_t> changed;\n    for (std::size_t i = 0; i < p.size();\
    \ i++) {\n        auto c = static_cast<unsigned char>(p[i]);\n        if (last[c]\
    \ != p.size() && i - last[c] <= k)\n            changed.push_back(i);\n      \
    \  else\n            last[c] = i;\n    }\n    return changed;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/RecursiveWordEdits.hpp
  requiredBy:
  - tests/fixed_string_operations_08.cpp
  timestamp: '2026-12-25 02:25:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/RecursiveWordEdits.hpp
layout: document
title: "\u518D\u5E30\u4E8C\u5206\u30FB\u6841\u5217\u5909\u63DB\u30FB\u90E8\u5206\u5217\
  \u30FB\u6DFB\u5B57\u9593\u9694"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="append-a-or-append-b-and-reverse"></a>

## A追記またはB追記後の全文反転で変換する

A/B 列 P から、A を追記するか、B を追記してその直後に全文を逆順にする。Q を得る手順を求める。

- **API:** `append_ab_and_reverse_plan(P,Q,cells=12000000)`。返り値中の B は追記と反転を合わせた1手。不能は nullopt、アルファベット不正は invalid_argument、DP上限超過は length_error。
- **根拠:** 逆向きに見ると、末尾の A を取り除くか、先頭の B を除いて向きを変える。残りは常に Q の1区間の正順か逆順なので全ての選択を列挙できる。
- **計算量:** 時間・領域 $O(M^2)$。

<a id="recursive-scramble-minimum-swapped-nodes"></a>

## 再帰二分割の左右交換による最小交換節数

文字列を好きな位置で非空な二つに再帰分割し、各分割節で左右を交換してもよい。P を Q にする最少の交換節数を求める。

- **API:** `minimum_scramble_swaps(P,Q,max_n=55)`。重複文字に対応。長さ不一致や不能は nullopt。一般探索の長さ上限超過は length_error。
- **根拠:** P と Q の同じ長さの区間対を状態にし、最初の切れ目ごとに左右を維持する場合と交換する場合を試す。子の最適値を足し、交換する節でのみ1を足す。
- **計算量:** 共通長 N で時間 $O(N^4)$、領域 $O(N^3)$。

<a id="good-halves-recursive-substitutions"></a>

## 半区間が同一文字で他半区間が次の文字の再帰条件を満たす最小置換数

長さ2の冪の P を、片半分が指定文字だけ、もう片半分が次レベルの同じ条件を満たす語にする。1文字置換数を最小化する。

- **API:** `good_halves_substitutions(P,levels)`。levels の既定値は小文字アルファベット。末端1文字もそのレベルの指定文字にする。不正な長さ・不足レベルは invalid_argument。
- **根拠:** 各節で左右どちらを全て同じ文字にするかを比較。片側の不一致数と他側の再帰最適値の和を使い、選択を記録して復元する。
- **計算量:** 時間 $O(N\log(N+2))$、領域 $O(N)$。

<a id="shortest-uncommon-source-subsequence"></a>

## P の部分列かつ Q の部分列でない最短文字列

P の部分列であって Q の部分列ではない最短の語を作る。任意のアルファベットから新しい文字を選ぶのではない。

- **API:** `shortest_uncommon_selection(P,Q,cap=20000000)`。存在しなければ nullopt。表上限超過は length_error。
- **根拠:** P の次の文字を飛ばすか選ぶ。選んだ場合、Q の現在位置以降の最初の一致に進めば最も照合しやすい。それでも失敗する最短長を求めると、どの埋め込みも失敗する証人になる。
- **計算量:** 非空 Q で時間・領域 $O(NM)$、空 Q では $O(N)$。

<a id="substitute-fresh-labels-for-spacing"></a>

## 等値な添字間距離を K より大きくする最小新値置換数

各位置を未使用の別々の新ラベルへ置き換えられる。同値な位置間の距離が必ず K を超えるようにする最少置換を求める。

- **API:** `fresh_label_spacing(P,K)`。各変更位置に相異なる新ラベルを割り当てる（有限の元バイト集合に制限しない）。K=0 なら変更なし。並べ替えは不可。
- **根拠:** 元の各文字ごとに距離 K より離してなるべく多く残せばよい。最も早い候補から採用すれば、それ以降の候補を最も多く残せる。異なる元文字は互いに独立。
- **計算量:** 固定バイト種で時間 $O(N)$、出力以外 $O(1)$。

## 使用例

~~~cpp
#include "daily/string/RecursiveWordEdits.hpp"
#include <cassert>
int main() {
    { auto w=eez::daily::append_ab_and_reverse_plan("A","BA"); assert(w && *w=="B"); }
    { assert(eez::daily::minimum_scramble_swaps("great","rgeat")==1); }
    { auto w=eez::daily::good_halves_substitutions("abba"); assert(w.substitutions==2); }
    { auto w=eez::daily::shortest_uncommon_selection("abb","ab"); assert(w && w->size()==2); }
    { assert(eez::daily::fresh_label_spacing("aaaba",2).size()==2); }
}
~~~
