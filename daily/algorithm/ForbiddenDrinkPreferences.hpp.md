---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_23.cpp
    title: tests/multiset_expansion_23.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_23_samples.cpp
    title: tests/multiset_expansion_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenDrinkPreferences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenDrinkPreferences.hpp
  bundledCode: "#line 2 \"daily/algorithm/ForbiddenDrinkPreferences.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenDrinkPreferences.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <string>\n#include <vector>\n\nnamespace eez::daily {\nstruct DrinkPreferencePlan\
    \ {\n    std::uint64_t complaints;\n    std::string recipe;\n};\ninline std::optional<DrinkPreferencePlan>\n\
    forbidden_drink_preferences(std::size_t p, std::span<const std::string> w, std::span<const\
    \ std::string> f) {\n    using U = std::uint64_t;\n    if (p > 1000 || w.size()\
    \ > 1000000 || (p && f.size() > 2000000 / p))\n        throw std::length_error(\"\
    recipe limits\");\n    auto check = [&](const auto &s) {\n        if (s.size()\
    \ != p || s.find_first_not_of(\"01\") != std::string::npos)\n            throw\
    \ std::invalid_argument(\"binary recipe width\");\n    };\n    std::vector<std::array<U,\
    \ 2>> cost(p);\n    for (auto &s : w) {\n        check(s);\n        for (std::size_t\
    \ i = 0; i < p; ++i)\n            ++cost[i][s[i] == '0' ? 1 : 0];\n    }\n   \
    \ std::vector<U> free(p + 1);\n    for (std::size_t i = p; i--;)\n        free[i]\
    \ = free[i + 1] + std::min(cost[i][0], cost[i][1]);\n    constexpr U inf = std::numeric_limits<U>::max()\
    \ / 4;\n    struct N {\n        std::array<int, 2> go{-1, -1};\n        std::size_t\
    \ depth = 0;\n        U val = 0;\n        bool blocked = false;\n        unsigned\
    \ choice = 0;\n    };\n    std::vector<N> tr(1);\n    for (auto &s : f) {\n  \
    \      check(s);\n        int v = 0;\n        for (char ch : s) {\n          \
    \  unsigned c = ch - '0';\n            if (tr[v].go[c] == -1) {\n            \
    \    auto d = tr[v].depth + 1;\n                tr[v].go[c] = static_cast<int>(tr.size());\n\
    \                tr.emplace_back();\n                tr.back().depth = d;\n  \
    \          }\n            v = tr[v].go[c];\n        }\n        tr[v].blocked =\
    \ true;\n    }\n    for (std::size_t i = tr.size(); i--;) {\n        auto &v =\
    \ tr[i];\n        auto d = v.depth;\n        if (d == p) {\n            v.val\
    \ = v.blocked ? inf : 0;\n            continue;\n        }\n        v.val = inf;\n\
    \        for (unsigned c = 0; c < 2; ++c) {\n            int j = v.go[c];\n  \
    \          U z = j < 0 ? free[d + 1] : tr[j].val;\n            if (z != inf &&\
    \ cost[d][c] + z < v.val) {\n                v.choice = c;\n                v.val\
    \ = z + cost[d][c];\n            }\n        }\n    }\n    if (tr[0].val == inf)\n\
    \        return std::nullopt;\n    DrinkPreferencePlan z{tr[0].val, {}};\n   \
    \ int v = 0;\n    for (std::size_t i = 0; i < p; ++i) {\n        unsigned c =\
    \ v < 0 ? static_cast<unsigned>(cost[i][1] < cost[i][0]) : tr[v].choice;\n   \
    \     z.recipe.push_back(static_cast<char>('0' + c));\n        if (v >= 0)\n \
    \           v = tr[v].go[c];\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenDrinkPreferences.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenDrinkPreferences.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <string>\n#include <vector>\n\nnamespace eez::daily {\nstruct DrinkPreferencePlan\
    \ {\n    std::uint64_t complaints;\n    std::string recipe;\n};\ninline std::optional<DrinkPreferencePlan>\n\
    forbidden_drink_preferences(std::size_t p, std::span<const std::string> w, std::span<const\
    \ std::string> f) {\n    using U = std::uint64_t;\n    if (p > 1000 || w.size()\
    \ > 1000000 || (p && f.size() > 2000000 / p))\n        throw std::length_error(\"\
    recipe limits\");\n    auto check = [&](const auto &s) {\n        if (s.size()\
    \ != p || s.find_first_not_of(\"01\") != std::string::npos)\n            throw\
    \ std::invalid_argument(\"binary recipe width\");\n    };\n    std::vector<std::array<U,\
    \ 2>> cost(p);\n    for (auto &s : w) {\n        check(s);\n        for (std::size_t\
    \ i = 0; i < p; ++i)\n            ++cost[i][s[i] == '0' ? 1 : 0];\n    }\n   \
    \ std::vector<U> free(p + 1);\n    for (std::size_t i = p; i--;)\n        free[i]\
    \ = free[i + 1] + std::min(cost[i][0], cost[i][1]);\n    constexpr U inf = std::numeric_limits<U>::max()\
    \ / 4;\n    struct N {\n        std::array<int, 2> go{-1, -1};\n        std::size_t\
    \ depth = 0;\n        U val = 0;\n        bool blocked = false;\n        unsigned\
    \ choice = 0;\n    };\n    std::vector<N> tr(1);\n    for (auto &s : f) {\n  \
    \      check(s);\n        int v = 0;\n        for (char ch : s) {\n          \
    \  unsigned c = ch - '0';\n            if (tr[v].go[c] == -1) {\n            \
    \    auto d = tr[v].depth + 1;\n                tr[v].go[c] = static_cast<int>(tr.size());\n\
    \                tr.emplace_back();\n                tr.back().depth = d;\n  \
    \          }\n            v = tr[v].go[c];\n        }\n        tr[v].blocked =\
    \ true;\n    }\n    for (std::size_t i = tr.size(); i--;) {\n        auto &v =\
    \ tr[i];\n        auto d = v.depth;\n        if (d == p) {\n            v.val\
    \ = v.blocked ? inf : 0;\n            continue;\n        }\n        v.val = inf;\n\
    \        for (unsigned c = 0; c < 2; ++c) {\n            int j = v.go[c];\n  \
    \          U z = j < 0 ? free[d + 1] : tr[j].val;\n            if (z != inf &&\
    \ cost[d][c] + z < v.val) {\n                v.choice = c;\n                v.val\
    \ = z + cost[d][c];\n            }\n        }\n    }\n    if (tr[0].val == inf)\n\
    \        return std::nullopt;\n    DrinkPreferencePlan z{tr[0].val, {}};\n   \
    \ int v = 0;\n    for (std::size_t i = 0; i < p; ++i) {\n        unsigned c =\
    \ v < 0 ? static_cast<unsigned>(cost[i][1] < cost[i][0]) : tr[v].choice;\n   \
    \     z.recipe.push_back(static_cast<char>('0' + c));\n        if (v >= 0)\n \
    \           v = tr[v].go[c];\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ForbiddenDrinkPreferences.hpp
  requiredBy:
  - tests/multiset_expansion_23.cpp
  - tests/multiset_expansion_23_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForbiddenDrinkPreferences.hpp
layout: document
title: "\u7981\u6B62\u30D3\u30C3\u30C8\u5217\u3092\u9664\u304F\u30CF\u30DF\u30F3\u30B0\
  \u8DDD\u96E2\u7DCF\u548C\u306E\u6700\u5C0F\u5316"
---

長さ $P$ のビット列の多重集合 $W$ と禁止集合 $F$ に対し、$x\notin F$ かつ $\sum_{w\in W}d_H(x,w)$ が最小となる長さ $P$ のビット列 $x$ と最小値を求める。同値なら辞書順最小、全候補が禁止されていれば解なし。

関連する一般版: [禁止ビット列を除くハミング距離総和最小化](../string/WordRepetitionAndSelection.hpp.html#text-unlisted-binary-preference-optimum)。

## API

`forbidden_drink_preferences(width,wishes,forbidden)`。明示したビット語のみ、長さ1000まで・禁止語の総長200万まで。

~~~cpp
#include "daily/algorithm/ForbiddenDrinkPreferences.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::string> w{"00","00","11"}, f{"00"}; auto z=forbidden_drink_preferences(2,w,f); assert(z && z->complaints==3 && z->recipe=="01");
}
~~~

## 正当性と計算量

ハミング距離総和の各座標の寄与は独立。禁止列のトライ木で、存在しない枝に入った後は各座標の多数決で最適化できる。存在する枝だけ逆順 DP で比較し、禁止葉の費用は無限大とする。同値なら 0 の枝を優先すると辞書順最小解になる。

入力列数 $N$、禁止列数 $F$、長さ $P$ で時間 $O((N+F)(P+1)+P)$、空間 $O(FP+P+1)$。
